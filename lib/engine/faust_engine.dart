// Faust implementation of SoundEngine (route i: own Oboe stream + generated
// Faust C++ in android/app/src/main/cpp/, MethodChannel "sonnet/faust").
//
// The ONLY synthesis engine (native libfaust_engine.so through FaustPlugin);
// the legacy SoLoud fallback was removed and its persisted key migrates to
// Faust on load.
//
// Per-source routing is the small explicit table [sourceInstrument] below:
//   ble     -> bar       (faust/ble_bar2.dsp, material control; 8-voice pool)
//   classic -> classic   (faust/classic_fm.dsp, INTERIM FM bell from the BLE
//                         lab index-high example, 4-voice pool; was classic_ping)
//   cell    -> membrane  (faust/cell_membrane.dsp, struck membrane; 4-voice pool)
//   wifi    -> additive  (faust/wifi_additive.dsp, continuous 32-partial chord;
//                         Mapper.partialTargets -> updatePartials -> native
//                         smoothed p#f/p#g zones)
//   neutral -> bar       (test tone / startup chirp / audition reference)
// Sound-design iteration = edit the .dsp, regenerate faust_gen/*.h, rebuild.
// Swap a source's instrument by editing [sourceInstrument] (and the native
// pool table in faust_engine.cpp if a new pool is needed). See
// faust/INTEGRATION.md.
//
// trigger(): pitchHz -> freq, velocity -> velocity, duration -> decayScale
// (instrument-specific reference duration, clamped), brightness -> note
// brightness (setSynthParam('brightness', ...)). setVolume -> masterGain;
// setSourceGain -> native per-source gain (0 = silent, >1 boost clamped to 2).
// setPulseBpm is store-only; setDensity is a no-op.

import 'dart:async';

import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';

import '../core/signal_event.dart';
import '../core/sound_engine.dart';

/// Native instrument ids (must match faust_engine.cpp / FaustPlugin.kt).
const int kInstrumentBar = 0;
const int kInstrumentMembrane = 1;
const int kInstrumentClassic = 2;

/// Native source ids: 0..3 = SourceId.index (ble, wifi, classic, cell), 4 = neutral.
const int kSourceNeutralIndex = 4;

class FaustEngine implements SoundEngine {
  static const MethodChannel _channel = MethodChannel('sonnet/faust');

  /// EXPLICIT PER-SOURCE INSTRUMENT ASSIGNMENT TABLE (sound-design iteration).
  /// WiFi is not a pad-trigger instrument under Faust: it is the continuous
  /// 16-partial additive chord driven by [updatePartials] (null here = no
  /// trigger-routed note instrument; WiFi pad triggers are no-ops because the
  /// Mapper replaces WiFi pads with partials whenever wifiPartials is true).
  static const Map<SourceId, int?> sourceInstrument = {
    SourceId.ble: kInstrumentBar,
    SourceId.wifi: null,
    SourceId.classic: kInstrumentClassic,
    SourceId.cell: kInstrumentMembrane,
  };

  /// WiFi additive chord: max partials, in-DSP one-pole smoothing time constant
  /// (tau seconds, faust/wifi_additive.dsp `smooth` control; tunable), and
  /// per-partial freq clamp. Gains arrive already normalised by
  /// Mapper.partialTargets (0.25 / sqrt(n) * RSSI curve), so the DSP `norm`
  /// control stays 1 -> phase-spread partial mix scaled to ~0.3 peak.
  static const int maxPartialSlots = 32;
  static const double wifiPartialSmoothSeconds = 3.0;
  static const double wifiPartialFreqMinHz = 20.0;
  static const double wifiPartialFreqMaxHz = 4000.0;

  /// Cell pulsar exc-c continuous drone (faust/cell_pulsar_v3.dsp). Tone
  /// params (exciter 0/1/2, q, noiseMix, pulseWidth, outLP) are persisted
  /// SoundSettings fields pushed with setSynthParam('pulsarExciter' |
  /// 'pulsarQ' | 'pulsarNoiseMix' | 'pulsarPulseWidth' | 'pulsarOutLP').
  /// Cell level staging (raised from the
  /// earlier quiet staging): strength = ((rssi+120)/60)^cellPulsarStrengthExponent
  /// (0.6 lifts the weak-signal region), gain = min(1.0, strength *
  /// cellPulsarTrim) with trim 1.4. A -105 dBm strongest tower (raw 0.25)
  /// becomes strength 0.435 -> gain 0.609 (~+13.7 dB vs old 0.125), measured
  /// pulsarPeak target ~0.15-0.30, comparable to WiFi partial peaks.
  /// Host-side native parameter glide tau is 1.5 s (kPulsarSmoothTau).
  static const double cellPulsarTrim = 1.4;
  static const double cellPulsarStrengthExponent = 0.6;
  static const double cellPulsarSmoothSeconds = 1.5;

  /// Neutral (test tone / chirp) routes to the bar instrument.
  static const int neutralInstrument = kInstrumentBar;

  /// Duration -> decayScale reference durations (ms) per instrument.
  static const double barRefDurationMs = 180;
  static const double classicRefDurationMs = 900;
  static const double membraneRefDurationMs = 2500;

  static const double maxSourceGain = 2.0;
  static const double maxEffectiveVolume = 2.0;
  static const int barVoices = 8;
  static const int membraneVoices = 4;
  static const int classicVoices = 4;
  static const int totalVoices = barVoices + membraneVoices + classicVoices;

  // Startup chirp (ear proof on Start): E5 then A5.
  static const List<double> chirpNotesHz = [659.25, 880.0];
  static const double chirpVelocity = 0.9;
  static const int chirpNoteMs = 300;
  static const int chirpGapMs = 200;
  static const double chirpDecayScale = 0.6;

  // Audition sequence: bar 220/440/880 Hz + Classic FM 330 Hz + membrane
  // 98/196 Hz (~0.9 s apart). The classic step uses the default FM index-high
  // brightness 0.9; BLE/cell steps use the engine brightness default 0.6.
  static const double auditionVelocity = 0.9;
  static const int auditionSpacingMs = 900;
  static const List<({String bus, SourceId? source, double pitchHz, int durationMs, double? brightness})>
      _auditionSteps = [
    (bus: 'ble', source: SourceId.ble, pitchHz: 220.0, durationMs: 180, brightness: null),
    (bus: 'ble', source: SourceId.ble, pitchHz: 440.0, durationMs: 180, brightness: null),
    (bus: 'ble', source: SourceId.ble, pitchHz: 880.0, durationMs: 180, brightness: null),
    (bus: 'classic', source: SourceId.classic, pitchHz: 330.0, durationMs: 900, brightness: 0.9),
    (bus: 'cell', source: SourceId.cell, pitchHz: 98.0, durationMs: 2500, brightness: null),
    (bus: 'cell', source: SourceId.cell, pitchHz: 196.0, durationMs: 2500, brightness: null),
  ];

  static const List<String> _busKeys = ['ble', 'wifi', 'classic', 'cell', 'neutral'];

  bool _initialized = false;
  bool _running = false;
  double _pulseBpm = 120;
  double _volume = 0.8;
  final Map<SourceId, double> _sourceGains = {
    for (final s in SourceId.values) s: 1.0,
  };

  /// Sound-design params forwarded to native setParam. Native keys:
  /// brightness, classicLp (Classic FM outLP), decayScale, trim.bar,
  /// trim.membrane, trim.classic, barMaterial (0 marimba / 1 vibraphone /
  /// 2 metal, ble_bar2), wifiHeadroom, wifiBrightness, pulsarExciter (0 wide
  /// pulse / 1 granular / 2 near-additive), pulsarQ, pulsarNoiseMix,
  /// pulsarPulseWidth, pulsarOutLP. `wifiSmooth` is store-only here and sent
  /// with updatePartials(smooth) instead.
  final Map<String, double> _synthParams = {
    'brightness': 0.6,
    'classicLp': 1200.0,
    'decayScale': 1.0,
    'barMaterial': 0.0,
    'wifiHeadroom': 0.5,
    'wifiBrightness': 12000.0,
    'wifiSmooth': wifiPartialSmoothSeconds,
    'pulsarExciter': 2.0,
    'pulsarQ': 5.0,
    'pulsarNoiseMix': 0.0,
    'pulsarPulseWidth': 0.4,
    'pulsarOutLP': 1200.0,
  };

  static const Map<String, List<double>> _synthParamRanges = {
    'brightness': [0.0, 1.0],
    'classicLp': [200.0, 5000.0],
    'decayScale': [0.25, 2.0],
    'barMaterial': [0.0, 2.0],
    'wifiHeadroom': [0.1, 1.0],
    'wifiBrightness': [100.0, 20000.0],
    'wifiSmooth': [0.1, 10.0],
    'pulsarExciter': [0.0, 2.0],
    'pulsarQ': [1.0, 40.0],
    'pulsarNoiseMix': [0.0, 1.0],
    'pulsarPulseWidth': [0.05, 0.60],
    'pulsarOutLP': [300.0, 12000.0],
  };

  double get _wifiSmoothSeconds =>
      (_synthParams['wifiSmooth'] ?? wifiPartialSmoothSeconds);

  final List<DateTime> _triggerTimes = [];
  final Map<String, List<DateTime>> _busTimes = {};
  int _totalTriggers = 0;
  bool _auditionBusy = false;

  // Cached native stats (polled through the channel every 500 ms while running;
  // SoundEngine.stats is synchronous so it reads this cache).
  int _nativeActiveVoices = 0;
  int _nativeSampleRate = 0;
  int _nativeNotesPlayed = 0;
  int _nativeNotesBar = 0;
  int _nativeNotesMembrane = 0;
  int _nativeNotesClassic = 0;
  int _nativeStolen = 0;
  int _nativeRingDropped = 0;
  // Cached native WiFi additive readback (active slots, gain sum, smooth tau).
  int _wifiNativeSlots = 0;
  double _wifiNativeSumGain = 0;
  double _wifiNativeSmooth = 0;
  double _wifiNativePeak = 0; // max |wifi contribution| since last 500 ms stats poll
  double _cellPulsarPeak = 0; // max |pulsar contribution| since last stats poll
  double _membranePeak = 0; // max |membrane strike contribution| since last poll
  // Native readback of the applied pulsar tone targets (stats indices 12..16).
  int _pulsarNativeExciter = 2;
  double _pulsarNativeQ = 5;
  double _pulsarNativeNoiseMix = 0;
  double _pulsarNativePulseWidth = 0.4;
  double _pulsarNativeOutLP = 1200;
  bool _cellPulsarActive = false;
  final Set<int> _wifiSlotKeys = {};
  Timer? _statsTimer;
  Future<void>? _statsPollInFlight;

  final Map<String, DateTime> _lastLogAt = {};

  @override
  bool get isRunning => _running;

  /// Diagnostics string for AppState's Faust started/tick lines.
  String get diagnostics =>
      'engine=faust sr=$_nativeSampleRate active=$_nativeActiveVoices'
      ' nativeNotes=$_nativeNotesPlayed'
      ' bar=$_nativeNotesBar membrane=$_nativeNotesMembrane'
      ' classic=$_nativeNotesClassic'
      ' stolen=$_nativeStolen dropped=$_nativeRingDropped'
      ' bpm=${_pulseBpm.toStringAsFixed(1)}'
      ' pulsarPeak=${_cellPulsarPeak.toStringAsFixed(3)}'
      ' pulsarActive=${_cellPulsarActive ? 1 : 0}'
      ' membranePeak=${_membranePeak.toStringAsFixed(3)}'
      ' pulsarCfg=$_pulsarNativeExciter/${_pulsarNativeQ.toStringAsFixed(1)}'
      '/${_pulsarNativeNoiseMix.toStringAsFixed(2)}'
      '/${_pulsarNativePulseWidth.toStringAsFixed(2)}'
      '/${_pulsarNativeOutLP.round()}';

  @override
  Future<void> init() async {
    if (_initialized) return;
    final ok = await _send('init');
    if (ok == true) _initialized = true;
  }

  @override
  Future<void> start() async {
    await init();
    if (_running) return;
    final ok = await _send('start');
    if (ok != true) {
      debugPrint('SonNetFaust error=start failed');
      return;
    }
    _running = true;
    _totalTriggers = 0;
    _triggerTimes.clear();
    _busTimes.clear();
    _nativeActiveVoices = 0;
    _nativeNotesPlayed = 0;
    _nativeNotesBar = 0;
    _nativeNotesMembrane = 0;
    _nativeNotesClassic = 0;
    _nativeStolen = 0;
    _nativeRingDropped = 0;
    _wifiNativeSlots = 0;
    _wifiNativeSumGain = 0;
    _wifiNativeSmooth = 0;
    _wifiNativePeak = 0;
    _cellPulsarPeak = 0;
    _membranePeak = 0;
    _pulsarNativeExciter = 2;
    _pulsarNativeQ = 5;
    _pulsarNativeNoiseMix = 0;
    _pulsarNativePulseWidth = 0.4;
    _pulsarNativeOutLP = 1200;
    _cellPulsarActive = false;
    _wifiSlotKeys.clear();
    _statsTimer?.cancel();
    _statsTimer = Timer.periodic(
      const Duration(milliseconds: 500),
      (_) => unawaited(_pollStats()),
    );
    // Push current gains/params (ring events apply on the first audio callback).
    await _send('setParam', {'name': 'masterGain', 'value': _volume});
    for (final entry in _synthParams.entries) {
      if (entry.key == 'wifiSmooth') continue; // sent via updatePartials
      await _send('setParam', {'name': entry.key, 'value': entry.value});
    }
    for (final source in SourceId.values) {
      await _send('setSourceGain', {
        'source': source.index,
        'gain': _sourceGains[source] ?? 1.0,
      });
    }
    await _pollStats();
    debugPrint(
      'SonNetEngine faustStarted engine=faust voices=$totalVoices'
      ' pools=bar$barVoices/membrane$membraneVoices/classic$classicVoices'
      ' routes=ble->bar,classic->fm,cell->membrane,wifi->additive32'
      ' volume=${_volume.toStringAsFixed(2)}',
    );
    _playStartupChirp();
  }

  void _playStartupChirp() {
    unawaited(_sendNoteOn(
      kInstrumentBar,
      kSourceNeutralIndex,
      chirpNotesHz[0],
      chirpVelocity,
      chirpDecayScale,
      _brightness,
    ));
    Timer(const Duration(milliseconds: chirpNoteMs + chirpGapMs), () {
      if (!_running || !_initialized) return;
      unawaited(_sendNoteOn(
        kInstrumentBar,
        kSourceNeutralIndex,
        chirpNotesHz[1],
        chirpVelocity,
        chirpDecayScale,
        _brightness,
      ));
    });
  }

  @override
  Future<void> stop() async {
    _statsTimer?.cancel();
    _statsTimer = null;
    if (!_running) return;
    _running = false;
    final ok = await _send('stop');
    _nativeActiveVoices = 0;
    _wifiNativeSlots = 0;
    _wifiNativeSumGain = 0;
    _wifiNativeSmooth = 0;
    _wifiNativePeak = 0;
    _cellPulsarPeak = 0;
    _membranePeak = 0;
    _cellPulsarActive = false;
    _wifiSlotKeys.clear();
    debugPrint('SonNetFaust streamStopped ok=${ok == true} voices=0 partials=0 pulsar=0');
  }

  @override
  Future<void> setPulseBpm(double bpm) async {
    // Store-only for Faust (no internal test-grid blip; the Mapper drives notes).
    _pulseBpm = bpm.clamp(30.0, 300.0);
  }

  @override
  Future<void> setVolume(double volume) async {
    _volume = volume.clamp(0.0, 1.0).toDouble();
    await _send('setParam', {'name': 'masterGain', 'value': _volume});
  }

  @override
  Future<void> setDensity(double density) async {
    // No-op (density has no audio effect; retained for the SoundEngine API).
  }

  @override
  Future<void> setSourceGain(SourceId source, double gain) async {
    final g = gain.clamp(0.0, maxSourceGain).toDouble();
    _sourceGains[source] = g;
    await _send('setSourceGain', {'source': source.index, 'gain': g});
  }

  double sourceGainFor(SourceId source) => _sourceGains[source] ?? 1.0;

  double get _brightness => (_synthParams['brightness'] ?? 0.6).clamp(0.0, 1.0);

  /// Sound-design hook: change a DSP param at runtime (brightness, classicLp,
  /// decayScale, trims, barMaterial, wifiHeadroom, wifiBrightness,
  /// wifiSmooth, pulsarExciter, pulsarQ, pulsarNoiseMix, pulsarPulseWidth,
  /// pulsarOutLP). Values are clamped to the parameter's valid range; native
  /// clamps too.
  Future<void> setSynthParam(String name, double value) async {
    final range = _synthParamRanges[name];
    final v = range == null ? value : value.clamp(range[0], range[1]).toDouble();
    _synthParams[name] = v;
    if (name == 'wifiSmooth') return; // pushed with the next updatePartials
    await _send('setParam', {'name': name, 'value': v});
  }

  double _decayScaleFor(int instrument, int durationMs) {
    switch (instrument) {
      case kInstrumentBar:
        return (durationMs / barRefDurationMs).clamp(0.5, 2.0).toDouble();
      case kInstrumentClassic:
        return (durationMs / classicRefDurationMs).clamp(0.5, 1.8).toDouble();
      case kInstrumentMembrane:
        return (durationMs / membraneRefDurationMs).clamp(0.4, 1.8).toDouble();
      default:
        return 1.0;
    }
  }

  @override
  Future<void> trigger(EngineTrigger trigger) async {
    if (!_running || !_initialized) return;
    final source = trigger.source;
    if (source == SourceId.wifi) {
      _logUnsupportedThrottled(
        'wifi-trigger',
        'SonNetEngine unsupported=wifi-trigger engine=faust action=no-op'
        ' (WiFi is voiced by additive partials, not pad triggers)',
      );
      return;
    }
    final instrument = source == null ? neutralInstrument : sourceInstrument[source];
    if (instrument == null) {
      _logUnsupportedThrottled(
        'source-${source?.wireName ?? 'neutral'}',
        'SonNetEngine unsupported=source-${source?.wireName ?? 'neutral'}'
        ' engine=faust action=no-op',
      );
      return;
    }
    final durationMs = trigger.duration.inMilliseconds;
    final decayScale =
        _decayScaleFor(instrument, durationMs) * (trigger.decayScale ?? 1.0);
    final ok = await _sendNoteOn(
      instrument,
      source?.index ?? kSourceNeutralIndex,
      trigger.pitchHz,
      trigger.velocity,
      decayScale.clamp(0.25, 8.0).toDouble(),
      (trigger.brightness ?? _brightness).clamp(0.0, 1.0).toDouble(),
    );
    if (ok) _recordTrigger(source?.wireName ?? 'neutral');
  }

  Future<bool> _sendNoteOn(
    int instrument,
    int sourceIndex,
    double pitchHz,
    double velocity,
    double decayScale,
    double brightness,
  ) async {
    if (!pitchHz.isFinite || !velocity.isFinite) return false;
    final result = await _send('noteOn', {
      'instrument': instrument,
      'source': sourceIndex,
      'freq': pitchHz.clamp(20.0, 8000.0),
      'velocity': velocity.clamp(0.0, 1.0),
      'decayScale': decayScale,
      'brightness': brightness,
    });
    return result == true;
  }

  void _recordTrigger(String busKey) {
    final now = DateTime.now();
    _triggerTimes.add(now);
    _triggerTimes.removeWhere((t) => now.difference(t) > const Duration(seconds: 2));
    _busTimes.putIfAbsent(busKey, () => <DateTime>[]).add(now);
    for (final list in _busTimes.values) {
      list.removeWhere((t) => now.difference(t) > const Duration(seconds: 2));
    }
    _totalTriggers++;
  }

  @override
  Future<void> auditionTimbres({
    void Function(String? bus, double? pitchHz)? onBus,
  }) async {
    if (!_running || !_initialized || _auditionBusy) return;
    _auditionBusy = true;
    try {
      for (final step in _auditionSteps) {
        if (!_running || !_initialized) break;
        onBus?.call(step.bus, step.pitchHz);
        await trigger(EngineTrigger(
          source: step.source,
          pitchHz: step.pitchHz,
          velocity: auditionVelocity,
          duration: Duration(milliseconds: step.durationMs),
          brightness: step.brightness,
        ));
        await Future<void>.delayed(
          const Duration(milliseconds: auditionSpacingMs),
        );
      }
    } finally {
      _auditionBusy = false;
      onBus?.call(null, null);
    }
  }

  /// WiFi additive spectral route under Faust: forwards the same Mapper
  /// [PartialSpec] targets from AppState (stable slot order, MHz/10 freqs with
  /// harmonic collisions/wrap/detune, RSSI gains already sqrt-normalised) to
  /// the native continuous 32-partial instrument. Slot order = list order;
  /// arrays padded to 32 with freq 0 / gain 0. Native `smooth` = [wifiPartialSmoothSeconds]
  /// (one-pole tau) glides freq/gain changes click-free; empty targets -> all
  /// gains 0 (smooth fade-out). setSourceGain(wifi) gates the mix live in native.
  @override
  Future<void> updatePartials(SourceId source, List<PartialSpec> partials) async {
    if (source != SourceId.wifi) return;
    if (!_running || !_initialized) return;
    final wanted = <int, PartialSpec>{};
    var dropped = 0;
    for (final spec in partials) {
      if (wanted.containsKey(spec.slotKey)) continue;
      if (wanted.length >= maxPartialSlots) {
        dropped++;
        continue;
      }
      if (!spec.freqHz.isFinite ||
          spec.freqHz <= 0 ||
          !spec.gain.isFinite ||
          spec.gain < 0) {
        continue;
      }
      wanted[spec.slotKey] = PartialSpec(
        slotKey: spec.slotKey,
        freqHz: spec.freqHz
            .clamp(wifiPartialFreqMinHz, wifiPartialFreqMaxHz)
            .toDouble(),
        gain: spec.gain.clamp(0.0, 1.0).toDouble(),
      );
    }
    final list = wanted.values.toList(growable: false);
    final freqs = List<double>.filled(maxPartialSlots, 0.0);
    final gains = List<double>.filled(maxPartialSlots, 0.0);
    for (var i = 0; i < list.length && i < maxPartialSlots; i++) {
      freqs[i] = list[i].freqHz;
      gains[i] = list[i].gain;
    }
    final removed = _wifiSlotKeys.where((k) => !wanted.containsKey(k)).length;
    final smooth = _wifiSmoothSeconds;
    final ok = await _send('updateWifiPartials', {
      'freqs': freqs,
      'gains': gains,
      'smooth': smooth,
    });
    if (ok != true) return;
    _wifiSlotKeys
      ..clear()
      ..addAll(wanted.keys);

    final summary = list
        .map((s) =>
            '#${_shortId(s.slotKey)}:${s.freqHz.toStringAsFixed(1)}Hz:'
            '${s.gain.toStringAsFixed(3)}')
        .join(',');
    debugPrint(
      'SonNetEngine partialsState source=wifi engine=faust slots=${list.length}'
      ' wanted=${list.length} removed=$removed dropped=$dropped'
      ' wifiGain=${sourceGainFor(SourceId.wifi).toStringAsFixed(2)}'
      ' smooth=${smooth.toStringAsFixed(1)}'
      ' targets=[$summary]',
    );
    // Native readback (freqs/gains actually stored in the DSP zones) for proof.
    final st = await _send('wifiState');
    if (st is Map) {
      _wifiNativeSlots = (st['slots'] as num?)?.toInt() ?? 0;
      _wifiNativeSumGain = (st['sumGain'] as num?)?.toDouble() ?? 0.0;
      _wifiNativeSmooth = (st['smooth'] as num?)?.toDouble() ?? 0.0;
      final rf = (st['freqs'] as List? ?? const [])
          .whereType<num>()
          .take(maxPartialSlots)
          .map((v) => v.toDouble())
          .toList(growable: false);
      final rg = (st['gains'] as List? ?? const [])
          .whereType<num>()
          .take(maxPartialSlots)
          .map((v) => v.toDouble())
          .toList(growable: false);
      final fStr = rf
          .where((f) => f > 0)
          .map((f) => f.toStringAsFixed(1))
          .join(',');
      final gStr = rg.map((g) => g.toStringAsFixed(3)).join(',');
      debugPrint(
        'SonNetEngine partialsReadback engine=faust'
        ' slots=$_wifiNativeSlots'
        ' sumEff=${_wifiNativeSumGain.toStringAsFixed(3)}'
        ' smooth=${_wifiNativeSmooth.toStringAsFixed(2)}'
        ' freqs=[$fStr] gains=[$gStr]',
      );
    }
  }

  /// Cell pulsar exc-c continuous drone target (Faust only). Native glides all
  /// params toward these targets with tau 1.5 s (kPulsarSmoothTau); `active`
  /// false (level 0) fades the drone out smoothly. Formant lists are
  /// [F1,F2,F3] / [g1,g2,g3]; level = strength01 * cellPulsarTrim. The
  /// pulsar tone controls (exciter/q/noiseMix/pulseWidth/outLP) travel
  /// separately through setSynthParam('pulsar*') and glide with the same tau.
  Future<void> setCellPulsar({
    required bool active,
    required double f0,
    required List<double> formantFreqs,
    required List<double> formantGains,
    required double level,
  }) async {
    if (!_running || !_initialized) return;
    double at(List<double> l, int i, double fallback) =>
        i < l.length && l[i].isFinite ? l[i] : fallback;
    final f = f0.isFinite ? f0.clamp(30.0, 220.0).toDouble() : 65.0;
    final lvl = active ? level.clamp(0.0, 1.0).toDouble() : 0.0;
    final ok = await _send('setCellPulsar', {
      'active': active,
      'f0': f,
      'f1': at(formantFreqs, 0, 650.0).clamp(100.0, 3000.0).toDouble(),
      'f2': at(formantFreqs, 1, 970.5).clamp(300.0, 8000.0).toDouble(),
      'f3': at(formantFreqs, 2, 2172.6).clamp(800.0, 12000.0).toDouble(),
      'g1': at(formantGains, 0, 1.0).clamp(0.0, 1.0).toDouble(),
      'g2': at(formantGains, 1, 0.55).clamp(0.0, 1.0).toDouble(),
      'g3': at(formantGains, 2, 0.25).clamp(0.0, 1.0).toDouble(),
      'level': lvl,
    });
    if (ok == true) _cellPulsarActive = active && lvl > 0.0;
  }

  @override
  String get partialsDiagnostics =>
      'slots=$_wifiNativeSlots voices=$_wifiNativeSlots'
      ' sumEff=${_wifiNativeSumGain.toStringAsFixed(3)}'
      ' wifiGain=${sourceGainFor(SourceId.wifi).toStringAsFixed(2)}'
      ' cap=$maxPartialSlots peak=${_wifiNativePeak.toStringAsFixed(3)}'
      ' engine=faust';

  static String _shortId(int id) =>
      (id & 0xffffffff).toRadixString(16).padLeft(8, '0').substring(0, 6);

  @override
  SoundEngineStats get stats {
    final now = DateTime.now();
    final from = now.subtract(const Duration(seconds: 1));
    final recent = _triggerTimes.where((t) => !t.isBefore(from)).length;
    final busCounts = <String, int>{for (final k in _busKeys) k: 0};
    for (final k in _busKeys) {
      final list = _busTimes[k];
      if (list != null) {
        busCounts[k] = list.where((t) => !t.isBefore(from)).length;
      }
    }
    return SoundEngineStats(
      running: _running,
      totalTriggers: _totalTriggers,
      triggersPerSec: recent.toDouble(),
      activeVoices: _running ? _nativeActiveVoices : 0,
      busTriggersPerSec: busCounts,
      partialSlots: _running ? _wifiNativeSlots : 0,
    );
  }

  @override
  Future<void> dispose() async {
    await stop();
    _initialized = false;
  }

  /// Poll native counters (active voices, notes played) through the channel.
  Future<void> _pollStats() async {
    if (_statsPollInFlight != null) return;
    final future = _send('stats');
    _statsPollInFlight = future.then((_) {});
    try {
      final result = await future;
      if (result is Map) {
        _nativeSampleRate = (result['sampleRate'] as num?)?.toInt() ?? _nativeSampleRate;
        _nativeActiveVoices = (result['activeVoices'] as num?)?.toInt() ?? 0;
        _nativeNotesPlayed = (result['notesPlayed'] as num?)?.toInt() ?? _nativeNotesPlayed;
        _nativeNotesBar = (result['notesBar'] as num?)?.toInt() ?? _nativeNotesBar;
        _nativeNotesMembrane =
            (result['notesMembrane'] as num?)?.toInt() ?? _nativeNotesMembrane;
        _nativeNotesClassic =
            (result['notesClassic'] as num?)?.toInt() ?? _nativeNotesClassic;
        _nativeStolen = (result['stolen'] as num?)?.toInt() ?? _nativeStolen;
        _nativeRingDropped =
            (result['ringDropped'] as num?)?.toInt() ?? _nativeRingDropped;
        _wifiNativeSlots =
            (result['wifiSlots'] as num?)?.toInt() ?? _wifiNativeSlots;
        _wifiNativeSumGain =
            (result['wifiSumGain'] as num?)?.toDouble() ?? _wifiNativeSumGain;
        _wifiNativeSmooth =
            (result['wifiSmooth'] as num?)?.toDouble() ?? _wifiNativeSmooth;
        _wifiNativePeak =
            (result['wifiPeak'] as num?)?.toDouble() ?? _wifiNativePeak;
        _cellPulsarPeak =
            (result['pulsarPeak'] as num?)?.toDouble() ?? _cellPulsarPeak;
        _membranePeak =
            (result['membranePeak'] as num?)?.toDouble() ?? _membranePeak;
        _pulsarNativeExciter =
            (result['pulsarExciter'] as num?)?.round() ?? _pulsarNativeExciter;
        _pulsarNativeQ =
            (result['pulsarQ'] as num?)?.toDouble() ?? _pulsarNativeQ;
        _pulsarNativeNoiseMix =
            (result['pulsarNoiseMix'] as num?)?.toDouble() ?? _pulsarNativeNoiseMix;
        _pulsarNativePulseWidth =
            (result['pulsarPulseWidth'] as num?)?.toDouble() ?? _pulsarNativePulseWidth;
        _pulsarNativeOutLP =
            (result['pulsarOutLP'] as num?)?.toDouble() ?? _pulsarNativeOutLP;
      }
    } finally {
      _statsPollInFlight = null;
    }
  }

  Future<Object?> _send(String method, [Map<String, Object?>? args]) async {
    try {
      return await _channel.invokeMethod<Object?>(method, args);
    } on MissingPluginException {
      _logErrorThrottled(method, 'SonNetFaust error=$method missing-plugin');
      return null;
    } on PlatformException catch (e) {
      _logErrorThrottled(method, 'SonNetFaust error=$method ${_oneLine(e)}');
      return null;
    } catch (e) {
      _logErrorThrottled(method, 'SonNetFaust error=$method ${_oneLine(e)}');
      return null;
    }
  }

  void _logUnsupportedThrottled(String key, String message) {
    final now = DateTime.now();
    final last = _lastLogAt[key];
    if (last != null && now.difference(last) < const Duration(seconds: 5)) return;
    _lastLogAt[key] = now;
    debugPrint(message);
  }

  void _logErrorThrottled(String key, String message) {
    final now = DateTime.now();
    final last = _lastLogAt['err:$key'];
    if (last != null && now.difference(last) < const Duration(seconds: 5)) return;
    _lastLogAt['err:$key'] = now;
    debugPrint(message);
  }

  static String _oneLine(Object e) => e.toString().replaceAll('\n', ' ');
}
