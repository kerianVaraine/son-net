// Frozen contract: Mapper (PLAN.md §2).
// The ONLY place that decides what plays what: aggregated radio state ->
// EngineTrigger list + the internally derived grid pulse. Rules are data, not
// magic numbers scattered around. There is NO user tempo control: all timing
// is derived from scan rates (e.g. aggregate BLE rate EMA) and sound choices.
//
// Phase-1-simple implementation (T2 refines timbres/buses):
//
// Derived pulse (never user-set):
//   r(t)  = Aggregator stats.eventsPerSec for BLE (trailing-1 s event count)
//   ema  <- ema + (1 - exp(-dt / tau)) * (r - ema),  tau = 2.0 s
//   bpm   = clamp(48, 150, 48 + 10 * sqrt(ema)); 0 when no BLE device is live.
//   The grid period is 60000 / bpm ms. Beats fire from [evaluate] whenever the
//   snapshot clock passes the next grid time (no user tempo anywhere).
//
// On each beat: up to [maxBleTriggersPerBeat] live BLE devices (rotating
// through the RSSI-sorted live list) get a trigger:
//   pitch    = A-minor-pentatonic (A3 C4 D4 E4 G4) across [bleOctaves]
//              (3) octaves, quantized from device RSSI EMA mapped over
//              bleRssiMinDbm..bleRssiMaxDbm.
//   velocity = bleVelocityMin + (bleVelocityMax - bleVelocityMin) *
//              strength^bleVelocityCurve, times an activity factor in
//              [bleActivityFloor..1]; wide dynamic range (near vs far).
//
// WiFi / Classic / Cellular backdrop pads (slow, evolving, timbral):
//   - PITCH: base note = strongest live device's RSSI quantized onto a
//     per-source scale (~180-520 Hz, phone-speaker range): WiFi triangle pad,
//     Classic saw pluck, Cell square sub pad. Plus a CONTINUOUS detune from
//     the mean live RSSI (centered +/- padDetuneSemitones) and unique count,
//     so pitch drifts audibly as the environment changes.
//   - ATTACK / LENGTH: derived from the source's aggregate scan rate
//     (max(stats.eventsPerSec, sum of live per-device rateEma), smoothed).
//     Faster scan updates -> quicker attack and shorter note; slower -> slow
//     swell and longer note. Sent as EngineTrigger.attackMs + duration, with
//     per-source attack/duration scales (WiFi long pad, Classic short mid
//     pluck, Cell mid-length sub).
//   - RETRIGGER: the next pad is scheduled at padIntervalFactor * duration
//     (< 1) so pads overlap/flow instead of leaving isolated blips + silence.
//   - VELOCITY: 0.35..0.55, mapped from aggregate RSSI.
//   All tuning constants live in the "TUNABLE PAD PARAMETERS" block below.
//   There are NO UI sliders for them (no user tempo/control; code constants
//   for now, mapping UI is future work).
//
// Density (density bookkeeping only - NO audio effect):
//   totalUnique = sum over sources of snapshot.stats[s].uniqueCount
//                 (live devices only; Aggregator expiry already applied)
//   density     = 1 - exp(-totalUnique / 8.0)   in [0, 1)
//   0 -> 0.00, 4 -> 0.39, 8 -> 0.63, 16 -> 0.86, 30 -> 0.98.
//   The noise bed was removed by user direction; AppState still computes and
//   logs density for future use, and SoundEngine.setDensity is a no-op.
//
// Voice safety: the Mapper enforces a hard trigger-rate cap of
// [maxTriggersPerSecond] (default 8/s) across all sources so a crowded RF room
// cannot flood the engine; the Faust engine additionally enforces voice pools
// (bar 16, membrane 8, classic 4, neutral 2) and an active-voice cap.

import 'dart:math' as math;

import 'aggregator.dart';
import 'signal_event.dart';
import 'sound_engine.dart';
import 'sound_settings.dart';

/// Globals the mapper may consult when mapping.
class MapperSettings {
  const MapperSettings({
    required this.masterVolume,
    this.wifiPartials = true,
    this.sound = const SoundSettings(),
    this.cellPulsarActive = false,
  });

  final double masterVolume;

  /// WiFi backdrop pads are replaced by the additive partial pool by default
  /// (the additive state IS the WiFi sound). Kept as a flag for rollback.
  final bool wifiPartials;

  /// True when the Faust cell pulsar exc-c drone is active: suppress cellular
  /// pad/strike triggers (AppState drives the continuous pulsar instead).
  final bool cellPulsarActive;

  /// Persisted SOURCE DESIGN settings (octaves, pitch range, velocity curves,
  /// WiFi pool/floor/gain curve, device-class pitch toggle...). Defaults ==
  /// pre-UI behaviour.
  final SoundSettings sound;
}

/// The result of one mapper evaluation: a batch of voices to trigger.
class MappedPlan {
  const MappedPlan({this.triggers = const []});

  final List<EngineTrigger> triggers;

  bool get isEmpty => triggers.isEmpty;
}

/// Mapper-held WiFi additive partial slot (survives across scans for
/// hysteresis; keyed by hashed BSSID idHash).
class _PartialSlotState {
  _PartialSlotState({
    required this.slotKey,
    required this.freqHz,
    required this.gain,
    required this.rssiDbm,
    required this.harmonic,
  });

  final int slotKey;
  double freqHz;
  double gain;
  double rssiDbm;
  int harmonic;
  int absentScans = 0;
}

/// One queued strum emission (BLE / Classic): precomputed trigger + due time.
class _PendingNote {
  _PendingNote({required this.dueAt, required this.trigger});
  final DateTime dueAt;
  final EngineTrigger trigger;
}

/// Maps aggregated radio state to sound-engine triggers and the grid pulse.
class Mapper {
  Mapper({
    this.maxTriggersPerSecond = 8,
    this.maxBleTriggersPerBeat = 2,
    this.minPulseBpm = 48,
    this.maxPulseBpm = 150,
  });

  /// Hard cap on triggers emitted per trailing second (all sources).
  final int maxTriggersPerSecond;

  /// Live BLE devices voiced per grid beat.
  final int maxBleTriggersPerBeat;

  /// Derived pulse bounds (BPM).
  final double minPulseBpm;
  final double maxPulseBpm;

  /// Time constant of the aggregate BLE rate EMA.
  static const double bleRateTauSeconds = 2.0;

  /// Pulse response to the aggregate BLE rate: bpm = 48 + 10 * sqrt(rate).
  static const double pulseRateGain = 10.0;

  /// A-minor pentatonic base notes (A3 C4 D4 E4 G4), repeated over
  /// [bleOctaves] octaves.
  static const List<double> bleScaleHz = [220.0, 261.63, 293.66, 329.63, 392.0];

  // ==========================================================================
  // TUNABLE BLE PLUCK PARAMETERS (per-device RSSI -> pitch / velocity).
  // Code constants only, meant to be tuned by ear later. NO UI controls
  // (user tempo/control is banned by design).
  // ==========================================================================
  /// Per-device RSSI window (dBm) mapped onto the pentatonic scale and
  /// velocity strength: <= min -> lowest/quietest, >= max -> highest/loudest.
  static const double bleRssiMinDbm = -95.0;
  static const double bleRssiMaxDbm = -35.0;

  /// Scale spans [bleScaleHz] repeated over this many octaves:
  /// 3 octaves = A3 (220 Hz) .. G6 (~1568 Hz).
  static const int bleOctaves = 3;

  /// Per-device velocity range and curve: velocity = min + (max - min) *
  /// strength^curve, scaled by an activity factor in [activityFloor..1].
  /// With the engine's 0.05 velocity floor this keeps near vs far plucks
  /// roughly 10-17 dB apart.
  static const double bleVelocityMin = 0.06;
  static const double bleVelocityMax = 0.95;
  static const double bleVelocityCurve = 1.5;
  static const double bleActivityFloor = 0.8;
  // ===================== END TUNABLE BLE PLUCK PARAMETERS ===================

  // ==========================================================================
  // TUNABLE PAD PARAMETERS (backdrop pads for WiFi / Classic / Cell).
  // Everything here is a code constant meant to be tuned by ear once the
  // system is running. There are deliberately NO UI sliders (no user tempo /
  // control); a future mapping-UI task is separate.
  // ==========================================================================

  /// Per-source pad pitch scales (Hz, low -> high). The STRONGEST live
  /// device's RSSI is quantized onto this scale for the base note; a
  /// continuous detune (below) is added on top. All in the phone-speaker
  /// range (~180-520 Hz after detune), each source in its own register
  /// (WiFi highest, Classic mid, Cell lowest).
  static const Map<SourceId, List<double>> padScaleHz = {
    SourceId.wifi: [220.0, 261.63, 293.66, 329.63, 392.0, 440.0], // A3..A4
    SourceId.classic: [196.0, 220.0, 246.94, 261.63, 293.66, 329.63], // G3..E4
    SourceId.cell: [196.0, 220.0, 246.94, 261.63], // G3..C4
  };

  /// RSSI window (dBm) used for both the strongest-device note choice and the
  /// mean aggregate RSSI strengths below.
  static const double padRssiMinDbm = -95.0;
  static const double padRssiMaxDbm = -35.0;

  /// Continuous pitch detune added on top of the quantized note so pads drift
  /// audibly as the environment changes:
  ///   detune = padDetuneSemitones * (2*meanNorm - 1)   [mean RSSI, centered]
  ///          + padCountDetuneSemitones * countNorm      [unique count 1..max]
  /// where meanNorm is the mean live RSSI normalized into 0..1.
  static const double padDetuneSemitones = 3.0;
  static const double padCountDetuneSemitones = 2.0;
  static const int padCountDetuneMaxDevices = 12;

  /// Final safety clamp on the computed pad pitch (Hz).
  static const double padPitchMinHz = 180.0;
  static const double padPitchMaxHz = 520.0;

  /// Aggregate scan-rate window (events/sec) mapped to pad attack/length.
  /// <= slow -> slowest swell + longest pad; >= fast -> fastest + shortest.
  /// The source rate is max(stats.eventsPerSec, sum of live device rateEma),
  /// smoothed with time constant [padRateTauSeconds], then log-scaled.
  static const double padRateSlowEps = 0.1;
  static const double padRateFastEps = 8.0;
  static const double padRateTauSeconds = 2.0;

  /// Attack time (ms) at rate slow -> fast, before per-source scaling.
  static const double padAttackSlowMs = 900.0;
  static const double padAttackFastMs = 120.0;

  /// Minimum pad attack (ms) - keeps every pad swell pop-free.
  static const double padMinAttackMs = 40.0;

  /// Total pad length (ms, attack + sustain + release) at rate slow -> fast.
  static const double padDurationSlowMs = 9000.0;
  static const double padDurationFastMs = 2500.0;

  /// Per-source shaping of attack and length so each bus has its own gesture:
  /// WiFi = long slow triangle pad, Classic = shorter mid saw pluck,
  /// Cell = mid-length low square pad.
  static const Map<SourceId, double> padAttackScale = {
    SourceId.wifi: 1.0,
    SourceId.classic: 0.35,
    SourceId.cell: 0.8,
  };
  static const Map<SourceId, double> padDurationScale = {
    SourceId.wifi: 1.0,
    SourceId.classic: 0.35,
    SourceId.cell: 0.85,
  };

  /// Retrigger: next pad starts after `padIntervalFactor * duration` (factor
  /// < 1 => pads overlap/flow rather than leaving gaps), clamped to min/max.
  static const double padIntervalFactor = 0.75;
  static const double padIntervalMinMs = 1500.0;
  static const double padIntervalMaxMs = 7000.0;

  /// Pad velocity range, mapped from the mean aggregate RSSI with a curve
  /// (weak -> quiet, strong -> loud; ~10+ dB apart with the engine floor).
  static const double padVelocityMin = 0.18;
  static const double padVelocityMax = 0.85;
  static const double padVelocityCurve = 1.3;

  // ======================= END TUNABLE PAD PARAMETERS =======================

  // ==========================================================================
  // TUNABLE WIFI ADDITIVE PARTIAL PARAMETERS (WiFi spectral route).
  // The WiFi sound is now a persistent additive chord of pure sine partials:
  // each AP's band frequency is mapped literally into the audible range and
  // its RSSI becomes a slow-swelling partial gain. No stereo/panning (all
  // partials mono/centred). No UI controls; tune by ear here.
  // ==========================================================================

  /// Pool size (max strongest APs voiced as partials; native cap 32).
  static const int partialPoolMax = 32;

  /// Literal RF scaling: bandOrChannel is MHz. 1/10 Hz per MHz is the same
  /// as MHz * 1000 (kHz) / 10000 = 2412 MHz -> 241.2 Hz, 5180 -> 518 Hz,
  /// 6100 -> 610 Hz.
  static const double partialMHzToHz = 0.1;

  /// Collision rule: APs sharing the exact same MHz (ranked RSSI desc) cycle
  /// through harmonic multipliers x1, x2, x3, x4 and WRAP back to x1, x2, ...
  /// (rank i -> cycle i ~/ cap, mult (i % cap) + 1), then the existing <=1800
  /// reduction applies. Additional occurrences of the same final sounding
  /// frequency are detuned by k * [partialDupDetuneCents] (k = 0-based
  /// duplicate index) so each extra AP alters the sound.
  static const int partialHarmonicCap = 4;
  static const double partialFreqMaxHz = 1800.0;
  static const double partialDupDetuneCents = 6.0;

  /// Gain curve: gain = 10^((rssiEma + 90) / 40), clamped 0.02..1.0.
  static const double partialRssiRefDbm = -90.0;
  static const double partialRssiSpanDb = 40.0;
  static const double partialGainMin = 0.02;
  static const double partialGainMax = 1.0;

  /// Normalisation so a busy environment does not clip: each gain is divided
  /// by sqrt(partialCount) and scaled by this overall trim (16 strongest APs
  /// at gain 1 -> 0.25 * sqrt-normalised per partial, sum ~1.0 before the
  /// engine limiter and master/global volume).
  static const double partialNormExponent = 0.5;
  static const double partialGainTrim = 0.25;

  /// Engine gain crossfade time (seconds) for partial attack/decay (WiFi
  /// snapshots arrive ~32 s apart; 8 s swells within one scan cadence).
  static const double partialFadeSeconds = 8.0;

  /// Hysteresis: a slot absent from the top-N is kept for this many
  /// consecutive new WiFi snapshots before being freed.
  static const int partialAbsentSnapshots = 2;

  // ==================== END TUNABLE WIFI ADDITIVE PARAMETERS ================

  DateTime? _lastRateSampleAt;
  double _bleRateEma = 0;
  double _pulseBpm = 0;

  DateTime? _nextBeatAt;
  int _beatIndex = 0;
  final Map<SourceId, DateTime> _nextPadAt = {};
  final Map<SourceId, double> _padLastRssi = {};
  final Map<SourceId, double> _padLastStrongestRssi = {};
  final Map<SourceId, double> _padRateEma = {};
  final Map<SourceId, DateTime> _padRateAt = {};
  final List<DateTime> _recentTriggers = [];
  final List<DateTime> _recentBleStrikes = [];

  // Per-device voicing state (SOUND DESIGN 'chord' | 'strum').
  static const int bleVoicePoolCap = 8; // native Faust bar pool
  static const int classicVoicePoolCap = 4; // native Faust classic ping pool
  static const int voicingTickMs = 100; // one emission per evaluate tick max
  final List<_PendingNote> _bleQueue = [];
  final List<_PendingNote> _classicQueue = [];
  int _classicChordIndex = 0;
  double _classicStrumIntervalMs = 2000;
  final List<String> _voicingLogs = [];

  /// Aggregate voicing log lines produced since the last call (AppState logs
  /// them as tagged `SonNetEngine voicing=...` lines, no per-note callback).
  List<String> takeVoicingLogs() {
    final out = List<String>.of(_voicingLogs);
    _voicingLogs.clear();
    return out;
  }

  /// Drop pending strum queues when the engine stops/restarts.
  void resetVoicing() {
    _bleQueue.clear();
    _classicQueue.clear();
    _classicChordIndex = 0;
    _voicingLogs.clear();
  }

  // WiFi additive partial slot state (hysteresis across scans).
  final Map<int, _PartialSlotState> _partialSlots = {};
  String? _partialSnapshotSig;

  /// Last derived pulse (BPM); 0 = none derived yet.
  double get currentPulseBpm => _pulseBpm;

  /// Internal grid pulse in BPM derived from aggregated scan rate (BLE
  /// aggregate rate EMA -> pulse). 0 means "no pulse derived yet".
  double derivePulseBpm(AggregatorSnapshot snapshot) {
    final bleDevices = snapshot.devices
        .where((d) => d.source == SourceId.ble)
        .toList(growable: false);
    final stats = snapshot.stats[SourceId.ble];
    final rate = stats?.eventsPerSec ?? 0;

    // BLE off / nothing live: drop straight to 0 (and clear the EMA), so the
    // readout returns to "—" as soon as the source is toggled off.
    if (bleDevices.isEmpty && rate <= 0) {
      _bleRateEma = 0;
      _lastRateSampleAt = snapshot.now;
      _pulseBpm = 0;
      _nextBeatAt = null;
      return 0;
    }

    final last = _lastRateSampleAt;
    if (last == null) {
      _bleRateEma = rate;
    } else {
      var dt = snapshot.now.difference(last).inMilliseconds / 1000.0;
      if (dt < 0) dt = 0;
      if (dt > 5) dt = 5; // ignore long gaps (backgrounded/stopped)
      final alpha = 1 - math.exp(-dt / bleRateTauSeconds);
      _bleRateEma += alpha * (rate - _bleRateEma);
    }
    _lastRateSampleAt = snapshot.now;

    if (_bleRateEma < 0.02) {
      _pulseBpm = 0;
      _nextBeatAt = null;
      return 0;
    }
    final raw = minPulseBpm + pulseRateGain * math.sqrt(_bleRateEma);
    final bpm = raw.clamp(minPulseBpm, maxPulseBpm).toDouble();
    if ((bpm - _pulseBpm).abs() >= 0.05 || _pulseBpm <= 0) _pulseBpm = bpm;
    return _pulseBpm;
  }

  MappedPlan evaluate(AggregatorSnapshot snapshot, MapperSettings settings) {
    final now = snapshot.now;
    _recentTriggers.removeWhere(
      (t) => now.difference(t) >= const Duration(seconds: 1),
    );
    _recentBleStrikes.removeWhere(
      (t) => now.difference(t) >= const Duration(seconds: 1),
    );

    final triggers = <EngineTrigger>[];
    final bleDevices = snapshot.devices
        .where((d) => d.source == SourceId.ble)
        .toList(growable: false);

    if (_pulseBpm > 0 && bleDevices.isNotEmpty) {
      var next = _nextBeatAt ?? now;
      final period = Duration(
        microseconds: (60000000.0 / _pulseBpm).round().clamp(50000, 60000000),
      );
      var beats = 0;
      // Catch up at most 2 beats per call; skip ahead if far behind.
      while (!now.isBefore(next) && beats < 2) {
        _emitBeat(bleDevices, triggers, now, settings.sound,
            beatAt: next, period: period);
        _beatIndex++;
        beats++;
        next = next.add(period);
      }
      if (now.isBefore(next)) {
        _nextBeatAt = next;
      } else {
        // Way behind (e.g. evaluate paused): resume on the next call.
        _nextBeatAt = now.add(period);
      }
    } else {
      _nextBeatAt = null;
      _bleQueue.clear();
    }
    _drainBleStrum(triggers, now, settings.sound);

    _emitBackdrops(snapshot, settings, triggers, now);
    _drainClassicStrum(triggers, now, settings.sound);

    for (var i = 0; i < triggers.length; i++) {
      _recentTriggers.add(now);
    }
    return MappedPlan(triggers: triggers);
  }

  EngineTrigger _bleTrigger(DeviceTrack device, SoundSettings sound) {
    final octaveMul = math.pow(2.0, sound.bleOctave).toDouble();
    final strength = _normRssi(device.rssiEma, bleRssiMinDbm, bleRssiMaxDbm);
    final pitch = _blePitch(device.rssiEma, sound.bleOctaves) * octaveMul;
    final activity = (device.rateEma / 4.0).clamp(0.0, 1.0);
    final activityFactor = bleActivityFloor + (1 - bleActivityFloor) * activity;
    final velocity = ((bleVelocityMin +
                (bleVelocityMax - bleVelocityMin) *
                    math.pow(strength, sound.bleVelocityCurve)) *
            activityFactor)
        .clamp(0.03, 1.0)
        .toDouble();
    // Master volume is applied by the engine (global gain); velocity stays
    // relative to the note.
    return EngineTrigger(
      source: SourceId.ble,
      idHash: device.idHash,
      pitchHz: pitch,
      velocity: velocity,
      duration: const Duration(milliseconds: 180),
      brightness: sound.bleBrightness,
      decayScale: sound.bleDecayScale,
    );
  }

  static String _hash6(int? id) =>
      ((id ?? 0) & 0xffffff).toRadixString(16).padLeft(6, '0');

  void _emitBeat(
    List<DeviceTrack> devices,
    List<EngineTrigger> out,
    DateTime now,
    SoundSettings sound, {
    required DateTime beatAt,
    required Duration period,
  }) {
    // Per-device voicing: every live BLE device gets its own strike from its
    // own RSSI (pitch/velocity via the existing formulas, octave applies).
    // Sorted RSSI EMA desc (captured at beat time).
    final sorted = [...devices]..sort((a, b) => b.rssiEma.compareTo(a.rssiEma));
    final strikeCap = sound.bleMaxStrikesPerSec.floor().clamp(1, 16);
    final mode = sound.bleVoicing == 'chord' ? 'chord' : 'strum';
    if (mode == 'chord') {
      // Emit one strike for EVERY live device on this beat, capped by the
      // global trigger cap, bleMaxStrikesPerSec, and native bar pool 8.
      // If live devices exceed the available slots, take a subset from a
      // rotating start offset (_beatIndex * take) so all devices sound over
      // successive beats (strongest first inside the rotated window).
      final n = sorted.length;
      final remainingGlobal = maxTriggersPerSecond - _recentTriggers.length;
      final remainingBle = strikeCap - _recentBleStrikes.length;
      final available =
          math.min(bleVoicePoolCap, math.min(remainingGlobal, remainingBle));
      if (available <= 0 || n == 0) {
        _voicingLogs.add('voicing=ble:chord emitted=0 queued=0'
            ' beat=$_beatIndex cap=hit live=$n');
        return;
      }
      final take = math.min(available, n);
      final start = n > take ? (_beatIndex * take) % n : 0;
      final pitches = <double>[];
      for (var i = 0; i < take; i++) {
        final d = sorted[(start + i) % n];
        final t = _bleTrigger(d, sound);
        out.add(t);
        pitches.add(t.pitchHz);
        _recentTriggers.add(now);
        _recentBleStrikes.add(now);
      }
      _voicingLogs.add('voicing=ble:chord emitted=$take queued=0'
          ' beat=$_beatIndex live=$n'
          ' pitches=[${pitches.map((p) => p.toStringAsFixed(1)).join(',')}]');
      return;
    }

    // STRUM: enqueue all live devices in RSSI-desc order at beat time; each
    // is emitted from the queue at evenly spaced times across the beat
    // (spacing = max(beatPeriod / count, 100 ms evaluate tick)). On a new beat
    // the stale remainder is REPLACED by the freshly captured live list, so
    // queues never grow unbounded when count * spacing exceeds the period.
    _bleQueue.clear();
    final n = sorted.length;
    if (n == 0) return;
    final spacingUs =
        math.max(period.inMicroseconds ~/ n, voicingTickMs * 1000);
    for (var i = 0; i < n; i++) {
      _bleQueue.add(_PendingNote(
        dueAt: beatAt.add(Duration(microseconds: spacingUs * i)),
        trigger: _bleTrigger(sorted[i], sound),
      ));
    }
    _voicingLogs.add('voicing=ble:strum queued=$n spacingMs='
        '${(spacingUs / 1000).round()} beat=$_beatIndex');
  }

  void _drainBleStrum(
      List<EngineTrigger> out, DateTime now, SoundSettings sound) {
    if (sound.bleVoicing != 'strum' || _bleQueue.isEmpty) return;
    if (now.isBefore(_bleQueue.first.dueAt)) return;
    final strikeCap = sound.bleMaxStrikesPerSec.floor().clamp(1, 16);
    if (_recentTriggers.length >= maxTriggersPerSecond ||
        _recentBleStrikes.length >= strikeCap) {
      // Cap hit: drop the lowest-priority (tail) queued note and retry the
      // highest-priority due note next evaluate tick.
      _bleQueue.removeLast();
      _voicingLogs.add('voicing=ble:strum emitted=0 queued=${_bleQueue.length}'
          ' drop=lowest cap=hit');
      return;
    }
    final note = _bleQueue.removeAt(0);
    out.add(note.trigger);
    _recentTriggers.add(now);
    _recentBleStrikes.add(now);
    _voicingLogs.add('voicing=ble:strum emitted=1 queued=${_bleQueue.length}'
        ' pitchHz=${note.trigger.pitchHz.toStringAsFixed(1)}'
        ' id=#${_hash6(note.trigger.idHash)}');
  }

  void _drainClassicStrum(
      List<EngineTrigger> out, DateTime now, SoundSettings sound) {
    if (sound.classicVoicing != 'strum' || _classicQueue.isEmpty) return;
    if (now.isBefore(_classicQueue.first.dueAt)) return;
    if (_recentTriggers.length >= maxTriggersPerSecond) {
      _classicQueue.removeLast();
      _voicingLogs.add('voicing=classic:strum emitted=0'
          ' queued=${_classicQueue.length} drop=lowest cap=hit');
      return;
    }
    final note = _classicQueue.removeAt(0);
    out.add(note.trigger);
    _recentTriggers.add(now);
    final remaining = _classicQueue.length;
    if (remaining == 0) {
      // Next cycle interval is scheduled from the LAST emission + intervalMs.
      _nextPadAt[SourceId.classic] = now.add(
        Duration(milliseconds: _classicStrumIntervalMs.round()),
      );
    }
    _voicingLogs.add('voicing=classic:strum emitted=1 queued=$remaining'
        ' pitchHz=${note.trigger.pitchHz.toStringAsFixed(1)}'
        ' id=#${_hash6(note.trigger.idHash)}');
  }

  void _emitBackdrops(
    AggregatorSnapshot snapshot,
    MapperSettings settings,
    List<EngineTrigger> out,
    DateTime now,
  ) {
    for (final source in const [SourceId.wifi, SourceId.classic, SourceId.cell]) {
      if (source == SourceId.wifi && settings.wifiPartials) {
        // WiFi backdrop pads are REPLACED by the additive partial pool
        // (Mapper.partialTargets -> SoundEngine.updatePartials): the additive
        // state IS the WiFi sound. Reset pad scheduling so no stray pad fires.
        _nextPadAt.remove(source);
        _padRateEma.remove(source);
        _padRateAt.remove(source);
        continue;
      }
      if (source == SourceId.cell && settings.cellPulsarActive) {
        // Cell pulsar exc-c drone is active: suppress membrane strike triggers
        // (AppState tick drives the continuous drone instead). Reset pad
        // scheduling so strikes resume cleanly when membrane is selected again.
        _nextPadAt.remove(source);
        _padRateEma.remove(source);
        _padRateAt.remove(source);
        continue;
      }
      final stats = snapshot.stats[source];
      final unique = stats?.uniqueCount ?? 0;
      if (unique <= 0) {
        // No live devices: reset pad scheduling/rate smoothing, keep the last
        // aggregate RSSI as fallback for the next appearance.
        if (source == SourceId.classic) _classicQueue.clear();
        _nextPadAt.remove(source);
        _padRateEma.remove(source);
        _padRateAt.remove(source);
        continue;
      }

      final devices = snapshot.devices
          .where((d) => d.source == source)
          .toList(growable: false);

      // Aggregate RSSI: mean of live devices' rssiEma (fallback previous)
      // and the strongest live device's RSSI (drives the quantized note).
      double? aggRssi;
      double? strongestRssi;
      if (devices.isNotEmpty) {
        var sum = 0.0;
        var peak = devices.first.rssiEma;
        for (final d in devices) {
          sum += d.rssiEma;
          if (d.rssiEma > peak) {
            peak = d.rssiEma;
          }
        }
        aggRssi = sum / devices.length;
        strongestRssi = peak;
        _padLastRssi[source] = aggRssi;
        _padLastStrongestRssi[source] = strongestRssi;
      } else {
        aggRssi = _padLastRssi[source];
        strongestRssi = _padLastStrongestRssi[source] ?? aggRssi;
      }
      if (aggRssi == null || strongestRssi == null) continue;

      // Aggregate scan rate: trailing events/sec or sum of device rate EMAs,
      // smoothed over [padRateTauSeconds].
      var rawRate = stats?.eventsPerSec ?? 0.0;
      var deviceRate = 0.0;
      for (final d in devices) {
        deviceRate += d.rateEma;
      }
      if (deviceRate > rawRate) rawRate = deviceRate;
      final lastAt = _padRateAt[source];
      final prevRate = _padRateEma[source] ?? rawRate;
      if (lastAt == null) {
        _padRateEma[source] = rawRate;
      } else {
        var dt = now.difference(lastAt).inMilliseconds / 1000.0;
        if (dt < 0) dt = 0;
        if (dt > 5) dt = 5;
        final alpha = 1 - math.exp(-dt / padRateTauSeconds);
        _padRateEma[source] = prevRate + alpha * (rawRate - prevRate);
      }
      _padRateAt[source] = now;
      final rate = _padRateEma[source] ?? rawRate;

      final sound = settings.sound;
      if (source == SourceId.classic &&
          sound.classicVoicing == 'strum' &&
          _classicQueue.isNotEmpty) {
        // Strum cycle still draining; next interval is scheduled after the
        // last emission in _drainClassicStrum.
        continue;
      }
      final next = _nextPadAt[source];
      if (next != null && now.isBefore(next)) continue;
      if (_recentTriggers.length >= maxTriggersPerSecond) continue;

      // Faster scan updates (higher rate) -> quicker attack, shorter pad.
      // (Aggregate rate drives the cycle clock/attack/duration for all pads.)
      final speed = _padRateSpeed(rate);
      final attackScale = padAttackScale[source]!;
      final durationScale = padDurationScale[source]!;
      final attackMs = math.max(
        padMinAttackMs,
        (padAttackSlowMs + (padAttackFastMs - padAttackSlowMs) * speed) *
            attackScale,
      );
      final durationMs =
          (padDurationSlowMs + (padDurationFastMs - padDurationSlowMs) * speed) *
              durationScale;
      final intervalMs = (padIntervalFactor * durationMs)
          .clamp(padIntervalMinMs, padIntervalMaxMs);
      final brightness = switch (source) {
        SourceId.classic => sound.classicBrightness,
        SourceId.cell => sound.cellBrightness,
        _ => sound.bleBrightness,
      };
      final decayScale = switch (source) {
        SourceId.classic => sound.classicDecayScale,
        SourceId.cell => sound.cellDecayScale,
        _ => sound.bleDecayScale,
      };
      final countNorm =
          ((unique.clamp(1, padCountDetuneMaxDevices) - 1) /
                  (padCountDetuneMaxDevices - 1))
              .clamp(0.0, 1.0);
      final octaveMul =
          math.pow(2.0, sound.octaveFor(source)).toDouble();

      if (source == SourceId.classic) {
        // PER-DEVICE Classic voicing: each live Classic device gets its own
        // pitch from ITS OWN RSSI EMA (existing scale/detune/octave math;
        // device-class bucket instead when classicDeviceClassPitch is on) and
        // its own velocity (classicVelocityCurve). Aggregate rate/timing above
        // stays as the cycle clock.
        final scale = padScaleHz[SourceId.classic]!;
        final sorted = [...devices]
          ..sort((a, b) => b.rssiEma.compareTo(a.rssiEma));
        EngineTrigger classicTrigger(DeviceTrack d) {
          final ownNorm = _normRssi(d.rssiEma, padRssiMinDbm, padRssiMaxDbm);
          final classIdx = sound.classicDeviceClassPitch
              ? classicClassScaleIndex(d.deviceClass, scale.length)
              : null;
          final idx = classIdx ??
              (ownNorm * (scale.length - 1))
                  .round()
                  .clamp(0, scale.length - 1);
          final detuneSemis = padDetuneSemitones * (2 * ownNorm - 1) +
              padCountDetuneSemitones * countNorm;
          final pitchHz = ((scale[idx] * math.pow(2.0, detuneSemis / 12.0))
                  .clamp(padPitchMinHz, padPitchMaxHz)
                  .toDouble() *
              octaveMul)
              .clamp(20.0, 8000.0)
              .toDouble();
          final velocity = (padVelocityMin +
                  (padVelocityMax - padVelocityMin) *
                      math.pow(ownNorm, sound.classicVelocityCurve))
              .clamp(0.03, 1.0)
              .toDouble();
          return EngineTrigger(
            source: SourceId.classic,
            idHash: d.idHash,
            pitchHz: pitchHz,
            velocity: velocity,
            duration: Duration(milliseconds: durationMs.round()),
            attackMs: attackMs,
            brightness: brightness,
            decayScale: decayScale,
          );
        }

        if (sound.classicVoicing == 'strum') {
          // Queue all live devices RSSI-desc; one emitted per evaluate tick
          // (~100 ms) from _drainClassicStrum; next interval scheduled from
          // the last emission + intervalMs.
          _classicQueue.clear();
          for (var i = 0; i < sorted.length; i++) {
            _classicQueue.add(_PendingNote(
              dueAt: now.add(Duration(milliseconds: voicingTickMs * i)),
              trigger: classicTrigger(sorted[i]),
            ));
          }
          _classicStrumIntervalMs = intervalMs;
          _nextPadAt.remove(SourceId.classic);
          _voicingLogs.add('voicing=classic:strum queued=${_classicQueue.length}'
              ' spacingMs=$voicingTickMs intervalMs=${intervalMs.round()}');
          continue;
        }

        // CHORD: all live devices emit together. Native classic pool is 4, so
        // >4 devices take the strongest 4 in a window starting at
        // (_classicChordIndex * 4) % n (rotates across cycles so all sound).
        final n = sorted.length;
        final takeCap = math.min(classicVoicePoolCap, n);
        final globalAvail = maxTriggersPerSecond - _recentTriggers.length;
        final avail = math.min(takeCap, globalAvail);
        if (avail <= 0) continue;
        final start = n > takeCap ? (_classicChordIndex * takeCap) % n : 0;
        final pitches = <double>[];
        for (var i = 0; i < avail; i++) {
          final t = classicTrigger(sorted[(start + i) % n]);
          out.add(t);
          _recentTriggers.add(now);
          pitches.add(t.pitchHz);
        }
        _classicChordIndex++;
        _nextPadAt[source] = now.add(
          Duration(milliseconds: intervalMs.round()),
        );
        _voicingLogs.add('voicing=classic:chord emitted=$avail queued=0'
            ' live=$n pitches=[${pitches.map((p) => p.toStringAsFixed(1)).join(',')}]');
        continue;
      }

      // Cell (membrane pad) and any non-classic pad: existing aggregate
      // single-trigger behaviour (strongest note + mean-RSSI detune/velocity).
      final strongNorm =
          _normRssi(strongestRssi, padRssiMinDbm, padRssiMaxDbm);
      final meanNorm = _normRssi(aggRssi, padRssiMinDbm, padRssiMaxDbm);
      final scale = padScaleHz[source]!;
      final idx = (strongNorm * (scale.length - 1))
          .round()
          .clamp(0, scale.length - 1);
      final detuneSemis = padDetuneSemitones * (2 * meanNorm - 1) +
          padCountDetuneSemitones * countNorm;
      final pitchHz = ((scale[idx] * math.pow(2.0, detuneSemis / 12.0))
              .clamp(padPitchMinHz, padPitchMaxHz)
              .toDouble() *
          octaveMul)
          .clamp(20.0, 8000.0)
          .toDouble();
      final velocity = (padVelocityMin +
              (padVelocityMax - padVelocityMin) *
                  math.pow(meanNorm, padVelocityCurve))
          .clamp(0.03, 1.0)
          .toDouble();

      out.add(
        EngineTrigger(
          source: source,
          pitchHz: pitchHz,
          velocity: velocity,
          duration: Duration(milliseconds: durationMs.round()),
          attackMs: attackMs,
          brightness: brightness,
          decayScale: decayScale,
        ),
      );
      _nextPadAt[source] = now.add(
        Duration(milliseconds: intervalMs.round()),
      );
      _recentTriggers.add(now);
    }
  }

  /// Clear WiFi additive partial slot state (wifi toggle-off / engine stop).
  void resetPartials() {
    _partialSlots.clear();
    _partialSnapshotSig = null;
  }

  /// Classic device-class pitch mapping (SOUND DESIGN toggle, default off):
  /// maps the Bluetooth Class-of-Device major class (bits 8..12) of the
  /// strongest Classic device to a scale index (clamped to the Classic scale).
  /// Returns null when the class is missing/unknown (falls back to RSSI).
  static int? classicClassScaleIndex(int? deviceClass, int scaleLength) {
    if (deviceClass == null || deviceClass <= 0) return null;
    final major = (deviceClass >> 8) & 0x1f;
    final idx = switch (major) {
      0x05 => 0, // peripheral -> lowest
      0x03 => 1, // LAN / network
      0x06 => 1, // imaging
      0x04 => 2, // audio / video
      0x01 => 3, // computer
      0x02 => 4, // phone
      0x07 => 5, // wearable -> highest
      _ => null,
    };
    if (idx == null) return null;
    return idx.clamp(0, scaleLength - 1);
  }

  /// Computes WiFi additive partial targets from the strongest live APs
  /// by [DeviceTrack.rssiEma] (top [SoundSettings.wifiMaxPartials], APs at or
  /// below [SoundSettings.wifiMinRssiDbm] excluded).
  ///
  /// Frequency: bandOrChannel (MHz) scaled literally by [partialMHzToHz]
  /// (2412 -> 241.2 Hz, 5180 -> 518 Hz, 6100 -> 610 Hz); same-MHz APs cycle
  /// harmonic multipliers x1..x4 and wrap (rank i -> (i % 4) + 1, reduced
  /// below 1800 Hz), then shift by the WiFi octave (x 2^n); duplicate final
  /// frequencies get +k * [partialDupDetuneCents] so each AP is audible.
  /// Gain: (10^((rssiEma + 90)/40))^gainCurveExponent clamped 0.02..1, divided
  /// by sqrt(partialCount) and * [partialGainTrim] so busy sums do not clip.
  /// Slot stability: keyed by device idHash; an AP missing from a new snapshot
  /// keeps its last target for [partialAbsentSnapshots] consecutive snapshots
  /// before the slot is dropped (engine fades it out).
  List<PartialSpec> partialTargets(
    AggregatorSnapshot snapshot, {
    SoundSettings settings = const SoundSettings(),
  }) {
    final devices = snapshot.devices
        .where((d) =>
            d.source == SourceId.wifi &&
            d.bandOrChannel != null &&
            d.bandOrChannel! > 0 &&
            d.rssiEma >= settings.wifiMinRssiDbm)
        .toList(growable: false);
    final poolMax = math.min(settings.wifiMaxPartials, partialPoolMax);
    final sigParts = devices
        .map((d) =>
            '${d.idHash}:${d.bandOrChannel}:${d.rssiEma.round()}')
        .toList()
      ..sort();
    final sig = '${sigParts.join('|')}|o${settings.wifiOctave}'
        '|p$poolMax|f${settings.wifiMinRssiDbm}'
        '|g${settings.wifiGainCurveExponent}';
    if (sig == _partialSnapshotSig) return _currentPartialSpecs();
    _partialSnapshotSig = sig;

    final sorted = [...devices]
      ..sort((a, b) => b.rssiEma.compareTo(a.rssiEma));
    final top = sorted.take(poolMax).toList(growable: false);
    final octaveMul = math.pow(2.0, settings.wifiOctave).toDouble();
    final byMhz = <int, List<DeviceTrack>>{};
    for (final d in top) {
      byMhz.putIfAbsent(d.bandOrChannel!, () => <DeviceTrack>[]).add(d);
    }
    final rawGain = <int, double>{};
    final freq = <int, double>{};
    final rssiFor = <int, double>{};
    final harmonicFor = <int, int>{};
    // Occurrence count per final sounding frequency (pre-detune), so wrapped
    // duplicates in different slots get +k * partialDupDetuneCents.
    final dupCounts = <double, int>{};
    for (final entry in byMhz.entries) {
      final baseHz = entry.key * partialMHzToHz;
      final list = entry.value; // already RSSI desc (top is sorted)
      for (var i = 0; i < list.length; i++) {
        final d = list[i];
        // Rank i -> cycle = i ~/ cap, mult = (i % cap) + 1 (wrap back to x1..).
        var mult = (i % partialHarmonicCap) + 1;
        while (mult > 1 && baseHz * mult > partialFreqMaxHz) {
          mult--;
        }
        var f = baseHz * mult;
        if (f > partialFreqMaxHz) f = partialFreqMaxHz;
        // Sounding frequency (octave-shifted); engines cap at 4000 Hz.
        f = (f * octaveMul).clamp(20.0, 4000.0).toDouble();
        // Detune every extra occurrence of the same sounding frequency.
        final k = dupCounts[f] ?? 0;
        dupCounts[f] = k + 1;
        if (k > 0) {
          f = (f * math.pow(2.0, (k * partialDupDetuneCents) / 1200.0))
              .clamp(20.0, 4000.0)
              .toDouble();
        }
        freq[d.idHash] = f;
        rssiFor[d.idHash] = d.rssiEma;
        harmonicFor[d.idHash] = mult;
        final g = math
            .pow(
              math.pow(
                10.0,
                (d.rssiEma - partialRssiRefDbm) / partialRssiSpanDb,
              ),
              settings.wifiGainCurveExponent,
            )
            .toDouble()
            .clamp(partialGainMin, partialGainMax)
            .toDouble();
        rawGain[d.idHash] = g;
      }
    }
    final n = freq.length;
    final norm = n > 0
        ? partialGainTrim / math.pow(n.toDouble(), partialNormExponent)
        : 0.0;
    final present = <int>{};
    for (final key in freq.keys) {
      present.add(key);
      final gain = ((rawGain[key]! * norm) * 1000).round() / 1000.0;
      final existing = _partialSlots[key];
      if (existing != null) {
        existing.freqHz = freq[key]!;
        existing.gain = gain.toDouble();
        existing.rssiDbm = rssiFor[key]!;
        existing.harmonic = harmonicFor[key]!;
        existing.absentScans = 0;
      } else {
        _partialSlots[key] = _PartialSlotState(
          slotKey: key,
          freqHz: freq[key]!,
          gain: gain.toDouble(),
          rssiDbm: rssiFor[key]!,
          harmonic: harmonicFor[key]!,
        );
      }
    }
    final drop = <int>[];
    for (final slot in _partialSlots.values) {
      if (present.contains(slot.slotKey)) continue;
      slot.absentScans++;
      if (slot.absentScans >= partialAbsentSnapshots) drop.add(slot.slotKey);
    }
    for (final key in drop) {
      _partialSlots.remove(key);
    }
    return _currentPartialSpecs();
  }

  List<PartialSpec> _currentPartialSpecs() => [
        for (final s in _partialSlots.values)
          PartialSpec(
            slotKey: s.slotKey,
            freqHz: s.freqHz,
            gain: s.gain,
            rssiDbm: s.rssiDbm,
            harmonic: s.harmonic,
          ),
      ];

  /// Aggregate scan rate (events/sec) -> 0..1 speed, log-scaled between
  /// [padRateSlowEps] and [padRateFastEps].
  static double _padRateSpeed(double rate) {
    if (rate <= padRateSlowEps) return 0;
    if (rate >= padRateFastEps) return 1;
    return (math.log(rate / padRateSlowEps) /
            math.log(padRateFastEps / padRateSlowEps))
        .clamp(0.0, 1.0);
  }

  /// Half-saturation scale of the density formula (devices).
  static const double densityScaleDevices = 8.0;

  /// Total live unique devices across all sources in [snapshot].
  static int liveDeviceCount(AggregatorSnapshot snapshot) {
    var total = 0;
    for (final stats in snapshot.stats.values) {
      total += stats.uniqueCount;
    }
    return total;
  }

  /// Total live unique devices -> 0..1 density: 1 - exp(-total / 8).
  static double densityFromSnapshot(AggregatorSnapshot snapshot) {
    final total = liveDeviceCount(snapshot);
    if (total <= 0) return 0;
    return 1 - math.exp(-total / densityScaleDevices);
  }

  static double _normRssi(double dbm, double minDbm, double maxDbm) =>
      ((dbm - minDbm) / (maxDbm - minDbm)).clamp(0.0, 1.0).toDouble();

  /// RSSI -> quantized A-minor-pentatonic note over [octaves] octaves
  /// (SOUND DESIGN pitch-range octaves, default 3).
  static double _blePitch(double rssi, int octaves) {
    final norm = _normRssi(rssi, bleRssiMinDbm, bleRssiMaxDbm);
    final steps = bleScaleHz.length * octaves.clamp(1, 5);
    final idx = (norm * (steps - 1)).round().clamp(0, steps - 1);
    final base = bleScaleHz[idx % bleScaleHz.length];
    final octave = idx ~/ bleScaleHz.length;
    return base * math.pow(2.0, octave).toDouble();
  }
}
