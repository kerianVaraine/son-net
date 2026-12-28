// App-wide state: source toggles + status map + engine params + mapper
// dispatch + 1 Hz log tick.
// Scanners plug in through [SourceScanner]; engine through [SoundEngine].
// The 1 Hz tick refreshes live counters and writes the tagged proof lines.
// A 10 Hz timer asks the Mapper for due triggers while the engine is running.

import 'dart:async';
import 'dart:convert';
import 'dart:math' as math;

import 'package:flutter/foundation.dart';
import 'package:shared_preferences/shared_preferences.dart';

import 'background/background_service.dart';
import 'core/aggregator.dart';
import 'core/log.dart';
import 'core/mapper.dart';
import 'core/signal_event.dart';
import 'core/sound_engine.dart';
import 'core/sound_settings.dart';
import 'core/source_scanner.dart';
import 'core/source_status.dart';
import 'engine/faust_engine.dart';
import 'permissions/source_permissions.dart';
import 'scanners/ble_scanner.dart';
import 'scanners/ble_synthetic.dart';
import 'scanners/classic_cell_scanner.dart';
import 'scanners/wifi_scanner.dart';
import 'ui/theme.dart';

class AppState extends ChangeNotifier {
  AppState({
    SoundEngine? engine,
    Aggregator? aggregator,
    Mapper? mapper,
    SonNetLog? log,
    Map<SourceId, SourceScanner>? scanners,
    this.prefs,
  })  : _injectedEngine = engine,
        aggregator = aggregator ?? Aggregator(),
        mapper = mapper ?? Mapper(),
        log = log ?? SonNetLog(minInterval: const Duration(milliseconds: 900)),
        scanners = scanners ??
            {
              SourceId.ble: BleScanner(),
              SourceId.wifi: WifiScanner(),
              SourceId.classic: ClassicScanner(),
              SourceId.cell: CellScanner(),
            } {
    _loadPersisted();
    // Owner request: sort permissions at startup (splash time) instead of
    // only when a source toggle is first flipped. Unawaited + never throws;
    // the toggle flow's ensure() remains the fallback for denials.
    unawaited(_requestStartupPermissions());
    // Faust is the only production engine (an injected engine is only for
    // tests). A legacy persisted 'soloud' engine key is migrated to Faust.
    _engine = _injectedEngine ?? _faustEngine;
    unawaited(_applySoundSettingsToEngine());
    for (final entry in this.scanners.entries) {
      entry.value.onState = (state, {String? detail}) =>
          _onScannerState(entry.key, state, detail: detail);
    }
    _syntheticBleScanner.onState = (state, {String? detail}) =>
        _onScannerState(SourceId.ble, state, detail: detail);
    _timer = Timer.periodic(const Duration(seconds: 1), (_) { _tick(); });
    _mapperTimer = Timer.periodic(
      const Duration(milliseconds: 100),
      (_) { _mapperTick(); },
    );
  }

  final SoundEngine? _injectedEngine;
  final SharedPreferences? prefs;
  final FaustEngine _faustEngine = FaustEngine();
  late SoundEngine _engine;

  // Persisted settings keys (version-prefixed; missing/corrupt -> defaults).
  static const String _kKeyPrefix = 'sonnet.v1.';
  static const String _kTheme = '${_kKeyPrefix}theme';
  static const String _kEngine = '${_kKeyPrefix}engine';
  static const String _kVolume = '${_kKeyPrefix}volume';
  static const String _kGainPrefix = '${_kKeyPrefix}gain.';
  static const String _kSound = '${_kKeyPrefix}sound';
  Timer? _saveTimer;

  SoundSettings _soundSettings = const SoundSettings();
  SoundSettings get soundSettings => _soundSettings;

  /// Active engine instance (FaustEngine; injected only in tests).
  SoundEngine get engine => _engine;
  final Aggregator aggregator;
  final Mapper mapper;
  final SonNetLog log;
  final Map<SourceId, SourceScanner> scanners;

  AppThemeChoice _themeChoice = AppThemeChoice.emerald;

  /// Selected UI theme (persisted; fresh launch defaults to Emerald CRT).
  AppThemeChoice get themeChoice => _themeChoice;

  Future<void> setThemeChoice(AppThemeChoice choice) async {
    if (_themeChoice == choice) return;
    _themeChoice = choice;
    _scheduleSave();
    notifyListeners();
  }

  void _loadPersisted() {
    final p = prefs;
    if (p == null) return;
    try {
      final theme = p.getString(_kTheme);
      if (theme == AppThemeChoice.emerald.wireName) {
        _themeChoice = AppThemeChoice.emerald;
      } else if (theme == AppThemeChoice.nord.wireName) {
        _themeChoice = AppThemeChoice.nord;
      }
    } catch (_) {}
    var engineMigrated = false;
    try {
      final eng = p.getString(_kEngine);
      // Legacy 'soloud' values load gracefully as Faust (tolerant migration;
      // Faust is the only engine now). The key is rewritten as 'faust' on the
      // next debounced save; migration is logged in settingsLoaded below.
      if (eng == 'soloud') engineMigrated = true;
    } catch (_) {}
    if (engineMigrated) _scheduleSave();
    try {
      final vol = p.getDouble(_kVolume);
      if (vol != null && vol.isFinite) _volume = vol.clamp(0.0, 1.0);
    } catch (_) {}
    for (final s in SourceId.values) {
      try {
        final g = p.getDouble('$_kGainPrefix${s.wireName}');
        if (g != null && g.isFinite) {
          _sourceGains[s] = g.clamp(0.0, maxSourceGain).toDouble();
        }
      } catch (_) {}
    }
    try {
      final raw = p.getString(_kSound);
      if (raw != null && raw.isNotEmpty) {
        _soundSettings = SoundSettings.fromJson(jsonDecode(raw));
      }
    } catch (_) {
      _soundSettings = const SoundSettings();
    }
    log.engine(
      'settingsLoaded theme=${_themeChoice.wireName}'
      ' engine=faust'
      '${engineMigrated ? ' engineMigrated=soloud->faust' : ''}'
      ' volume=${_volume.toStringAsFixed(2)}'
      ' gains=${SourceId.values.map((s) => '${s.wireName}:'
          '${sourceGain(s).toStringAsFixed(2)}').join(',')}'
      ' sound=${jsonEncode(_soundSettings.toJson())}',
      key: 'settingsLoaded',
      force: true,
    );
  }

  /// One-shot startup permission pass (see SourcePermissions.ensureAllAtStartup).
  Future<void> _requestStartupPermissions() async {
    try {
      final summary = await SourcePermissions.ensureAllAtStartup();
      if (summary.isEmpty) return;
      log.scan(
        'permissions startup ${summary.join(' ')}',
        key: 'permissionsStartup',
        force: true,
      );
    } catch (_) {
      // Never block or break startup on permission plumbing.
    }
  }

  /// Debounced (~300 ms) persistence of theme, engine, volume, gains and all
  /// sound-design parameters.
  void _scheduleSave() {
    if (prefs == null) return;
    _saveTimer?.cancel();
    _saveTimer = Timer(const Duration(milliseconds: 300), () {
      unawaited(_saveNow());
    });
  }

  Future<void> _saveNow() async {
    final p = prefs;
    if (p == null) return;
    try {
      await p.setString(_kTheme, _themeChoice.wireName);
      await p.setString(_kEngine, 'faust');
      await p.setDouble(_kVolume, _volume);
      for (final s in SourceId.values) {
        await p.setDouble('$_kGainPrefix${s.wireName}', sourceGain(s));
      }
      await p.setString(_kSound, jsonEncode(_soundSettings.toJson()));
    } catch (_) {
      // Persistence failures never break the app (defaults apply next launch).
    }
  }

  /// Push the persisted sound settings to the Faust engine (native params).
  Future<void> _applySoundSettingsToEngine() async {
    final s = _soundSettings;
    await _faustEngine.setSynthParam('barMaterial', s.bleMaterial.toDouble());
    await _faustEngine.setSynthParam('classicLp', s.classicLpHz);
    await _faustEngine.setSynthParam('wifiHeadroom', s.wifiHeadroom);
    await _faustEngine.setSynthParam('wifiBrightness', s.wifiBrightnessHz);
    await _faustEngine.setSynthParam('wifiSmooth', s.wifiSmoothSeconds);
    await _faustEngine.setSynthParam(
        'pulsarExciter', s.cellPulsarExciter.toDouble());
    await _faustEngine.setSynthParam('pulsarQ', s.cellPulsarQ);
    await _faustEngine.setSynthParam('pulsarNoiseMix', s.cellPulsarNoiseMix);
    await _faustEngine.setSynthParam(
        'pulsarPulseWidth', s.cellPulsarPulseWidth);
    await _faustEngine.setSynthParam('pulsarOutLP', s.cellPulsarOutLpHz);
    log.engine(
      'paramsApplied sound=${jsonEncode(s.toJson())}',
      key: 'paramsApplied',
      force: true,
    );
  }

  static String _fmtParamValue(Object value) {
    if (value is double) {
      if (!value.isFinite) return '$value';
      final s = value.toStringAsFixed(3);
      return s.replaceFirst(RegExp(r'\.?0+$'), '');
    }
    return '$value';
  }

  /// Update one sound-design setting: logs compact
  /// `SonNetEngine param source=.. name=.. value=..`, pushes changed native
  /// params to Faust (setSynthParam), refreshes WiFi targets when a
  /// mapper-side WiFi setting changed, schedules persistence and notifies UI.
  Future<void> updateSoundSettings(
    SoundSettings next, {
    required String source,
    required String name,
    required Object value,
  }) async {
    final prev = _soundSettings;
    if (prev.toJson().toString() == next.toJson().toString()) return;
    _soundSettings = next;
    log.engine(
      'param source=$source name=$name value=${_fmtParamValue(value)}',
      key: 'param',
      force: true,
    );
    notifyListeners();
    _scheduleSave();

    if (prev.bleMaterial != next.bleMaterial) {
      await _faustEngine.setSynthParam('barMaterial', next.bleMaterial.toDouble());
    }
    if (prev.classicLpHz != next.classicLpHz) {
      await _faustEngine.setSynthParam('classicLp', next.classicLpHz);
    }
    if (prev.wifiHeadroom != next.wifiHeadroom) {
      await _faustEngine.setSynthParam('wifiHeadroom', next.wifiHeadroom);
    }
    if (prev.wifiBrightnessHz != next.wifiBrightnessHz) {
      await _faustEngine.setSynthParam('wifiBrightness', next.wifiBrightnessHz);
    }
    if (prev.wifiSmoothSeconds != next.wifiSmoothSeconds) {
      await _faustEngine.setSynthParam('wifiSmooth', next.wifiSmoothSeconds);
    }
    if (prev.cellPulsarExciter != next.cellPulsarExciter) {
      await _faustEngine.setSynthParam(
          'pulsarExciter', next.cellPulsarExciter.toDouble());
    }
    if (prev.cellPulsarQ != next.cellPulsarQ) {
      await _faustEngine.setSynthParam('pulsarQ', next.cellPulsarQ);
    }
    if (prev.cellPulsarNoiseMix != next.cellPulsarNoiseMix) {
      await _faustEngine.setSynthParam(
          'pulsarNoiseMix', next.cellPulsarNoiseMix);
    }
    if (prev.cellPulsarPulseWidth != next.cellPulsarPulseWidth) {
      await _faustEngine.setSynthParam(
          'pulsarPulseWidth', next.cellPulsarPulseWidth);
    }
    if (prev.cellPulsarOutLpHz != next.cellPulsarOutLpHz) {
      await _faustEngine.setSynthParam('pulsarOutLP', next.cellPulsarOutLpHz);
    }

    if (prev.cellInstrument != next.cellInstrument) {
      if (next.cellInstrument == 'pulsar') {
        if (engineRunning && isEnabled(SourceId.cell)) {
          await _updateCellPulsar(aggregator.snapshot(DateTime.now()));
        }
      } else {
        await _sendCellPulsarInactive('instrument-membrane');
      }
    } else if (prev.cellOctave != next.cellOctave &&
        engineRunning &&
        isEnabled(SourceId.cell) &&
        next.cellInstrument == 'pulsar') {
      await _updateCellPulsar(aggregator.snapshot(DateTime.now()));
    }

    final wifiTargetsChanged = prev.wifiOctave != next.wifiOctave ||
        prev.wifiMaxPartials != next.wifiMaxPartials ||
        prev.wifiMinRssiDbm != next.wifiMinRssiDbm ||
        prev.wifiGainCurveExponent != next.wifiGainCurveExponent ||
        prev.wifiSmoothSeconds != next.wifiSmoothSeconds;
    if (wifiTargetsChanged && engineRunning && isEnabled(SourceId.wifi)) {
      _lastPartialPushSig = null;
      _partialsPushed = false;
      await _pushWifiPartials(aggregator.snapshot(DateTime.now()));
    }
  }

  /// Latest WiFi additive partial targets pushed to the active engine (same
  /// PartialSpec objects as Mapper.partialTargets, including rssiDbm/harmonic
  /// for the read-only spectrum panel). Empty when WiFi is off/engine stopped.
  List<PartialSpec> _wifiPartials = const [];

  List<PartialSpec> get wifiPartials => _wifiPartials;

  // ---------------- cell pulsar exc-c drone (Faust only) -------------------
  // Strongest live cell drives a continuous pulsar voice; target params are
  // sent every tick (native glides with tau 1.5 s). Mapper cell pad triggers
  // are suppressed while this is active.
  bool _cellPulsarOn = false;
  double _cellPulsarLastF0 = 65.0;
  List<double> _cellPulsarLastF = const [650.0, 970.5, 2172.6];
  List<double> _cellPulsarLastG = const [1.0, 0.55, 0.25];

  bool get _cellPulsarSelected =>
      engine is FaustEngine && _soundSettings.cellInstrument == 'pulsar';

  /// Cell RAT mapping for the pulsar drone: RAT base f0 + vowel preset
  /// (formants defined at f0=73 and scaled by f0/73). RATs are
  /// TelephonyManager.NETWORK_TYPE_* ints (SignalEvent.deviceClass):
  /// LTE 13 -> ah; NR 20 / TDSCDMA 17 -> ee; GSM 16 / UMTS 3 -> oo;
  /// CDMA 4 -> 'uh' (ah-ish, F 600/1000/2300); unknown -> ah. Base f0:
  /// LTE 65, NR 73, GSM 55, UMTS/TDSCDMA 61, CDMA 49, unknown 65.
  static ({
    String label,
    double baseF0,
    List<double> formants,
    List<double> gains,
  }) _cellPulsarPreset(int? rat) {
    switch (rat) {
      case 13: // LTE -> ah
        return (
          label: 'LTE',
          baseF0: 65.0,
          formants: const [730.0, 1090.0, 2440.0],
          gains: const [1.0, 0.55, 0.25],
        );
      case 20: // NR -> ee
        return (
          label: 'NR',
          baseF0: 73.0,
          formants: const [270.0, 2290.0, 3010.0],
          gains: const [1.0, 0.50, 0.35],
        );
      case 17: // TDSCDMA -> ee (grouped with NR/TD)
        return (
          label: 'TDSCDMA',
          baseF0: 61.0,
          formants: const [270.0, 2290.0, 3010.0],
          gains: const [1.0, 0.50, 0.35],
        );
      case 16: // GSM -> oo
        return (
          label: 'GSM',
          baseF0: 55.0,
          formants: const [300.0, 870.0, 2240.0],
          gains: const [1.0, 0.45, 0.22],
        );
      case 3: // UMTS -> oo
        return (
          label: 'UMTS',
          baseF0: 61.0,
          formants: const [300.0, 870.0, 2240.0],
          gains: const [1.0, 0.45, 0.22],
        );
      case 4: // CDMA -> uh (ah-ish documented choice)
        return (
          label: 'CDMA',
          baseF0: 49.0,
          formants: const [600.0, 1000.0, 2300.0],
          gains: const [1.0, 0.50, 0.22],
        );
      default:
        return (
          label: 'UNKNOWN',
          baseF0: 65.0,
          formants: const [730.0, 1090.0, 2440.0],
          gains: const [1.0, 0.55, 0.25],
        );
    }
  }

  Future<void> _sendCellPulsarInactive(String reason) async {
    final e = engine;
    if (e is! FaustEngine) return;
    if (!_cellPulsarOn) return;
    _cellPulsarOn = false;
    await e.setCellPulsar(
      active: false,
      f0: _cellPulsarLastF0,
      formantFreqs: List<double>.of(_cellPulsarLastF),
      formantGains: List<double>.of(_cellPulsarLastG),
      level: 0.0,
    );
    log.engine(
      'cellPulsar=inactive reason=$reason',
      key: 'cellPulsar',
      force: true,
    );
  }

  /// 1 Hz cell pulsar target update (Faust only). Strongest live cell by
  /// rssiEma drives f0 (RAT base x 2^cellOctave, clamp 30..220), vowel formants
  /// scaled by f0/73, strength = (rssi+120)/60 clamp, gain = strength *
  /// FaustEngine.cellPulsarTrim. Tone controls (exciter, q, noiseMix,
  /// pulseWidth, outLP) are pushed separately on change via setSynthParam
  /// ('pulsar*') and glide with the same native tau. No cells / cell off /
  /// membrane selected / engine stopped -> target gain 0 (native 1.5 s fade).
  Future<void> _updateCellPulsar(AggregatorSnapshot snapshot) async {
    final e = engine;
    if (e is! FaustEngine) return;
    final wantActive = engineRunning &&
        isEnabled(SourceId.cell) &&
        _soundSettings.cellInstrument == 'pulsar';
    if (!wantActive) {
      await _sendCellPulsarInactive(
        !isEnabled(SourceId.cell)
            ? 'cell-off'
            : (_soundSettings.cellInstrument != 'pulsar'
                ? 'instrument-membrane'
                : 'engine-stopped'),
      );
      return;
    }
    DeviceTrack? strongest;
    for (final d in snapshot.devices) {
      if (d.source != SourceId.cell) continue;
      if (strongest == null || d.rssiEma > strongest.rssiEma) strongest = d;
    }
    if (strongest == null) {
      await _sendCellPulsarInactive('no-cells');
      return;
    }
    final rat = strongest.deviceClass;
    final preset = _cellPulsarPreset(rat);
    final oct = math.pow(2.0, _soundSettings.cellOctave).toDouble();
    final f0 = (preset.baseF0 * oct).clamp(30.0, 220.0).toDouble();
    final scale = f0 / 73.0;
    final f1 = (preset.formants[0] * scale).clamp(100.0, 3000.0).toDouble();
    final f2 = (preset.formants[1] * scale).clamp(300.0, 8000.0).toDouble();
    final f3 = (preset.formants[2] * scale).clamp(800.0, 12000.0).toDouble();
    final gains = preset.gains;
    final rawStrength =
        ((strongest.rssiEma + 120.0) / 60.0).clamp(0.0, 1.0).toDouble();
    // Cell level: weak-signal-lifted curve (exponent 0.6) x trim 1.4, clamp 1.0.
    final strength = math
        .pow(rawStrength, FaustEngine.cellPulsarStrengthExponent)
        .toDouble();
    final gain = (strength * FaustEngine.cellPulsarTrim).clamp(0.0, 1.0).toDouble();
    _cellPulsarLastF0 = f0;
    _cellPulsarLastF = [f1, f2, f3];
    _cellPulsarLastG = List<double>.of(gains);
    await e.setCellPulsar(
      active: true,
      f0: f0,
      formantFreqs: [f1, f2, f3],
      formantGains: List<double>.of(gains),
      level: gain,
    );
    _cellPulsarOn = true;
    log.engine(
      'cellPulsar=active rat=${preset.label}(${rat ?? -1})'
      ' f0=${f0.toStringAsFixed(1)}'
      ' F=[${f1.toStringAsFixed(1)},${f2.toStringAsFixed(1)},${f3.toStringAsFixed(1)}]'
      ' G=[${gains.map((g) => g.toStringAsFixed(2)).join(',')}]'
      ' rssi=${strongest.rssiEma.toStringAsFixed(0)}'
      ' strength=${strength.toStringAsFixed(2)}'
      ' gain=${gain.toStringAsFixed(3)}'
      ' oct=${_soundSettings.cellOctave}'
      ' exc=${_soundSettings.cellPulsarExciter}'
      ' q=${_soundSettings.cellPulsarQ.toStringAsFixed(1)}'
      ' noise=${_soundSettings.cellPulsarNoiseMix.toStringAsFixed(2)}'
      ' pw=${_soundSettings.cellPulsarPulseWidth.toStringAsFixed(2)}'
      ' lp=${_soundSettings.cellPulsarOutLpHz.round()}',
      key: 'cellPulsar',
    );
  }

  /// Debug-only stand-in for [scanners][SourceId.ble]; see [setSyntheticBle].
  final SyntheticBleScanner _syntheticBleScanner = SyntheticBleScanner();

  final Map<SourceId, bool> _enabled = {for (final s in SourceId.values) s: false};
  final Map<SourceId, SourceStatus> _statuses = {
    for (final s in SourceId.values) s: SourceStatus.off,
  };
  final Map<SourceId, List<DeviceTrack>> _topDevices = {
    for (final s in SourceId.values) s: const <DeviceTrack>[],
  };

  /// Last-known tracks for manually ignored devices per source, kept so the
  /// dimmed "ignored" row stays tappable (to untap) after the Aggregator
  /// drops the live track. Session-only, never persisted.
  final Map<SourceId, Map<int, DeviceTrack>> _ignoredDevices = {
    for (final s in SourceId.values) s: <int, DeviceTrack>{},
  };
  final Map<SourceId, StreamSubscription<SignalEvent>> _subs = {};

  /// How many nearest live devices are listed per source in the status panel.
  static const int topDevicesPerSource = 5;

  double _derivedPulseBpm = 0;
  double _density = 0;
  double _volume = 0.8;
  static const double maxSourceGain = 1.5;
  // Defaults == owner's on-device tuned gains (pulled 2026-12-29).
  final Map<SourceId, double> _sourceGains = {
    SourceId.ble: 0.4,
    SourceId.wifi: 0.65,
    SourceId.classic: 0.3,
    SourceId.cell: 0.95,
  };
  bool _engineBusy = false;
  bool _syntheticBle = false;
  String? _lastPartialPushSig;
  bool _partialsPushed = false;
  bool _auditionBusy = false;
  String? _auditionBus;
  double? _auditionPitchHz;
  int _mappedTriggersTotal = 0;
  Timer? _timer;
  Timer? _mapperTimer;

  /// Internal grid pulse derived by the Mapper from scan rates (read-only;
  /// there is deliberately no user tempo control). 0 = none derived yet.
  double get derivedPulseBpm => _derivedPulseBpm;

  /// Density 0..1 from total live unique devices (see Mapper.densityFromSnapshot).
  double get density => _density;
  double get volume => _volume;
  bool get engineRunning => engine.isRunning;
  bool get engineBusy => _engineBusy;
  Map<SourceId, SourceStatus> get statuses => Map.unmodifiable(_statuses);

  /// Nearest live devices per source (max [topDevicesPerSource], RSSI desc),
  /// shown under each source row in the status panel. Empty when off/blocked.
  Map<SourceId, List<DeviceTrack>> get topDevices =>
      Map.unmodifiable(_topDevices);

  SourceStatus statusOf(SourceId source) => _statuses[source]!;
  bool isEnabled(SourceId source) => _enabled[source] ?? false;

  /// Ignored device idHashes per source (drives the dimmed "ignored" row
  /// rendering in the status panel).
  Map<SourceId, Set<int>> get ignoredDevices => {
        for (final s in SourceId.values) s: Set.unmodifiable(_ignoredDevices[s]!.keys),
      };

  /// Toggle manual ignore for one device row (session-only, keyed by hashed
  /// id). Ignored events are dropped by the Aggregator; the row stays visible
  /// dimmed/labeled from the last snapshot so tapping again restores it.
  Future<void> toggleIgnore(SourceId source, int idHash) async {
    final wasIgnored = aggregator.isIgnored(source, idHash);
    if (!wasIgnored) {
      var track = aggregator.deviceFor(source, idHash);
      if (track == null) {
        for (final d in _topDevices[source] ?? const <DeviceTrack>[]) {
          if (d.idHash == idHash) {
            track = d;
            break;
          }
        }
      }
      if (track != null) _ignoredDevices[source]![idHash] = track;
    } else {
      _ignoredDevices[source]!.remove(idHash);
    }
    final nowIgnored = aggregator.toggleIgnore(source, idHash);
    if (nowIgnored) {
      _rebuildTopDevices(source);
    }
    log.scan(
      'ignore source=${source.wireName} id=#${_shortDeviceId(idHash)} '
      '${nowIgnored ? 'on' : 'off'}',
      key: 'ignore',
      force: true,
    );
    notifyListeners();
  }

  static String _shortDeviceId(int idHash) {
    final hex = idHash.toRadixString(16).padLeft(8, '0');
    return hex.substring(0, 6);
  }

  /// Rebuild a source's top-N list from live Aggregator tracks plus the
  /// last-known tracks of ignored devices (so ignored rows stay visible).
  void _rebuildTopDevices(SourceId source) {
    final live = aggregator.devicesFor(source);
    final topLive = live.length <= topDevicesPerSource
        ? live
        : live.take(topDevicesPerSource).toList();
    final ignored = _ignoredDevices[source]!.values;
    if (ignored.isEmpty) {
      _topDevices[source] = List<DeviceTrack>.unmodifiable(topLive);
      return;
    }
    final merged = <DeviceTrack>[...topLive, ...ignored]
      ..sort((a, b) => b.rssi.compareTo(a.rssi));
    _topDevices[source] = List<DeviceTrack>.unmodifiable(merged);
  }

  /// Synthetic BLE injector is only available in debug builds.
  bool get syntheticBleAvailable => kDebugMode;

  /// True when the BLE source currently uses the fake injector (no radio, no
  /// BLE permission). Clearly surfaced in the UI and status detail.
  bool get syntheticBle => _syntheticBle;

  /// True while the debug audition sequence is running.
  bool get auditioning => _auditionBusy;

  /// Timbre bus currently being auditioned (null when idle). Shown in the
  /// debug audition card while the sequence plays.
  String? get auditionBus => _auditionBus;

  /// Pitch (Hz) of the audition step currently playing.
  double? get auditionPitchHz => _auditionPitchHz;

  /// Total spread of triggers the Mapper has handed to the engine.
  int get mappedTriggersTotal => _mappedTriggersTotal;

  /// Debug-only ear check: plays Neutral, BLE, WiFi, Classic, Cell in turn at
  /// 440 Hz / velocity 0.9, then a Neutral pitch ladder at 220 / 440 / 880 Hz,
  /// ~0.9 s apart, logging `SonNetEngine audition=<bus> pitchHz=...` for each.
  /// Requires the engine to be running.
  Future<void> auditionTimbres() async {
    if (_auditionBusy) return;
    if (!engineRunning) {
      log.engine(
        'audition=skipped reason=engine-stopped',
        key: 'audition',
        force: true,
      );
      return;
    }
    _auditionBusy = true;
    _auditionBus = null;
    _auditionPitchHz = null;
    notifyListeners();
    try {
      await engine.auditionTimbres(
        onBus: (bus, pitchHz) {
          _auditionBus = bus;
          _auditionPitchHz = pitchHz;
          if (bus != null) {
            log.engine(
              'audition=$bus pitchHz=${pitchHz?.toStringAsFixed(1) ?? '-'}'
              ' velocity=0.9',
              key: 'audition',
              force: true,
            );
          }
          notifyListeners();
        },
      );
    } finally {
      _auditionBus = null;
      _auditionPitchHz = null;
      _auditionBusy = false;
      notifyListeners();
    }
  }

  SourceScanner _scannerFor(SourceId source) =>
      source == SourceId.ble && _syntheticBle
          ? _syntheticBleScanner
          : scanners[source]!;

  /// Swap the BLE source between the real radio scanner and the debug-only
  /// synthetic injector. The synthetic path bypasses BLE permissions entirely
  /// (the real scanner is never started). If BLE is currently on it is
  /// restarted on the other scanner.
  Future<void> setSyntheticBle(bool on) async {
    if (!kDebugMode || _syntheticBle == on) return;
    final wasEnabled = isEnabled(SourceId.ble);
    if (wasEnabled) await setSourceEnabled(SourceId.ble, false);
    _syntheticBle = on;
    log.scan(
      'source=ble synthetic=${on ? 'on' : 'off'}'
      ' detail="${on ? SyntheticBleScanner.syntheticDetail : 'real BLE selected'}"',
      key: 'synthetic',
      force: true,
    );
    if (wasEnabled) await setSourceEnabled(SourceId.ble, true);
    notifyListeners();
  }

  Future<void> setSourceEnabled(SourceId source, bool on) async {
    if (_enabled[source] == on) return;
    _enabled[source] = on;

    if (!on) {
      await _subs.remove(source)?.cancel();
      await _scannerFor(source).stop();
      aggregator.reset(source);
      aggregator.clearIgnored(source);
      _ignoredDevices[source]!.clear();
      _topDevices[source] = const <DeviceTrack>[];
      _statuses[source] = SourceStatus.off;
      final offSnap = aggregator.snapshot(DateTime.now());
      if (source == SourceId.ble) {
        _derivedPulseBpm = mapper.derivePulseBpm(offSnap);
      }
      _density = Mapper.densityFromSnapshot(offSnap);
      if (source == SourceId.wifi) {
        mapper.resetPartials();
        _lastPartialPushSig = null;
        _partialsPushed = false;
        _wifiPartials = const [];
        await engine.updatePartials(SourceId.wifi, const []);
        log.engine(
          'partials source=wifi engine=faust slots=0 reason=wifi-off'
          ' fadeOutMs=${(FaustEngine.wifiPartialSmoothSeconds * 1000).round()}',
          key: 'partials',
          force: true,
        );
      }
      if (source == SourceId.cell) {
        await _sendCellPulsarInactive('cell-off');
      }
      log.scan(
        'source=${source.wireName} state=off eps=0.00 unique=0 lastSeenAgeMs=-',
        key: 'state-${source.wireName}',
        force: true,
      );
      notifyListeners();
      return;
    }

    final synthetic = source == SourceId.ble && _syntheticBle;
    _statuses[source] = SourceStatus(
      state: SourceState.off,
      detail: synthetic ? 'starting SYNTHETIC' : 'requesting permission',
    );
    notifyListeners();

    // Synthetic BLE never touches the radio or BLE permissions.
    final granted =
        synthetic ? true : await SourcePermissions.ensure(source);
    if (_enabled[source] != true) return; // toggled off while the prompt was open
    if (!granted) {
      _statuses[source] = const SourceStatus(
        state: SourceState.noPermission,
        detail: 'permission denied',
      );
      log.scan(
        'source=${source.wireName} state=no-permission eps=0.00 unique=0 lastSeenAgeMs=-',
        key: 'state-${source.wireName}',
        force: true,
      );
      notifyListeners();
      return;
    }

    final scanner = _scannerFor(source);
    _subs[source] = scanner.events.listen(aggregator.add);
    _statuses[source] = SourceStatus(
      state: SourceState.ready,
      detail: synthetic ? 'starting SYNTHETIC' : 'starting',
    );
    notifyListeners();
    try {
      await scanner.start();
    } catch (e) {
      if (_enabled[source] != true) return;
      _statuses[source] = SourceStatus(
        state: SourceState.radioOff,
        detail: 'scanner start failed: ${_oneLine(e)}',
      );
      log.scan(
        'source=${source.wireName} state=radio-off detail="start failed"',
        key: 'state-${source.wireName}',
        force: true,
      );
      notifyListeners();
    }
  }

  void _onScannerState(SourceId source, SourceState state, {String? detail}) {
    if (_enabled[source] != true) return;
    if (state == SourceState.off) return; // toggle-off path owns 'off'
    if (state == SourceState.noPermission || state == SourceState.radioOff) {
      // Blocked source: drop stale devices/tracks immediately so the panel and
      // derived density/pulse do not keep counting unreachable devices.
      aggregator.reset(source);
      _topDevices[source] = const <DeviceTrack>[];
    }
    final current = _statuses[source]!;
    _statuses[source] = current.copyWith(
      state: state,
      detail: detail,
      clearDetail: detail == null,
    );
    log.scan(
      'source=${source.wireName} state=${state.wireName}'
      '${detail != null ? ' detail="$detail"' : ''}',
      key: 'state-${source.wireName}',
      force: true,
    );
    notifyListeners();
  }

  Future<void> toggleEngine() async {
    if (_engineBusy) return;
    _engineBusy = true;
    notifyListeners();
    try {
      if (engine.isRunning) {
        await _sendCellPulsarInactive('engine-stopped');
        await engine.stop();
        await BackgroundService.instance.stop();
        mapper.resetPartials();
        mapper.resetVoicing();
        _lastPartialPushSig = null;
        _partialsPushed = false;
        _wifiPartials = const [];
        _cellPulsarOn = false;
        final s = engine.stats;
        log.engine(
          'state=stopped triggersTotal=${s.totalTriggers} activeVoices=${s.activeVoices}',
          key: 'state',
          force: true,
        );
      } else {
        _mappedTriggersTotal = 0;
        mapper.resetPartials();
        mapper.resetVoicing();
        _lastPartialPushSig = null;
        _partialsPushed = false;
        await engine.setVolume(_volume);
        for (final s in SourceId.values) {
          await engine.setSourceGain(s, sourceGain(s));
        }
        await _applySoundSettingsToEngine();
        await engine.start();
        if (!engine.isRunning) {
          log.engine(
            'error=engineStartFailed engine=faust',
            key: 'error',
            force: true,
          );
          return;
        }
        await BackgroundService.instance.start();
        if (isEnabled(SourceId.wifi)) {
          await _pushWifiPartials(aggregator.snapshot(DateTime.now()));
        }
        _cellPulsarOn = false;
        if (isEnabled(SourceId.cell) &&
            _soundSettings.cellInstrument == 'pulsar') {
          await _updateCellPulsar(aggregator.snapshot(DateTime.now()));
        }
        final diag =
            engine is FaustEngine ? (engine as FaustEngine).diagnostics : '';
        log.engine(
          'state=started engine=faust volume=${_volume.toStringAsFixed(2)}'
          ' sourceGain=${SourceId.values.map((s) => '${s.wireName}:'
              '${sourceGain(s).toStringAsFixed(2)}').join(',')}'
          ' startupChirp=played chirpNotes=2x300ms gapMs=200 velocity=${FaustEngine.chirpVelocity}'
          ' timbres=faust:ble->bar,classic->fm,cell->membrane/pulsar,wifi->additive'
          '${FaustEngine.maxPartialSlots}'
          ' pools=bar${FaustEngine.barVoices}/membrane${FaustEngine.membraneVoices}'
          '/classic${FaustEngine.classicVoices}'
          ' $diag'
          ' density=${_density.toStringAsFixed(3)}',
          key: 'state',
          force: true,
        );
      }
    } catch (e) {
      log.engine('error=engineToggle ${_oneLine(e)}', key: 'error', force: true);
    } finally {
      _engineBusy = false;
      notifyListeners();
    }
  }

  Future<void> setVolume(double value) async {
    _volume = value.clamp(0.0, 1.0);
    await engine.setVolume(_volume);
    _scheduleSave();
    notifyListeners();
  }

  /// Per-source gain slider value (0.0..1.5, default 1.0).
  double sourceGain(SourceId source) => _sourceGains[source] ?? 1.0;

  /// Per-source gain (persisted; applies to live triggers and the debug
  /// audition of that bus; neutral chirp unaffected).
  Future<void> setSourceGain(SourceId source, double value) async {
    final g = value.clamp(0.0, maxSourceGain).toDouble();
    if (_sourceGains[source] == g) return;
    _sourceGains[source] = g;
    await engine.setSourceGain(source, g);
    log.engine(
      'sourceGain=${SourceId.values.map((s) => '${s.wireName}:'
          '${sourceGain(s).toStringAsFixed(2)}').join(',')}',
      key: 'sourceGain',
      force: true,
    );
    _scheduleSave();
    notifyListeners();
  }

  /// 10 Hz: let the Mapper emit any due grid triggers while the engine runs.
  void _mapperTick() {
    if (!engineRunning) return;
    final now = DateTime.now();
    final snapshot = aggregator.snapshot(now);
    final plan = mapper.evaluate(
      snapshot,
      MapperSettings(
        masterVolume: _volume,
        sound: _soundSettings,
        cellPulsarActive: _cellPulsarSelected,
      ),
    );
    for (final line in mapper.takeVoicingLogs()) {
      log.engine(line, key: 'voicing', force: true);
    }
    if (plan.isEmpty) return;
    _mappedTriggersTotal += plan.triggers.length;
    final sources = <String>{};
    for (final trigger in plan.triggers) {
      sources.add(trigger.source?.wireName ?? 'neutral');
      unawaited(engine.trigger(trigger));
    }
    final blePitches = plan.triggers
        .where((t) => t.source == SourceId.ble)
        .map((t) => t.pitchHz)
        .toList();
    log.engine(
      'mapped=${plan.triggers.length} sources=${sources.join(',')}'
      ' mappedTotal=$_mappedTriggersTotal'
      ' pulse=${_derivedPulseBpm.toStringAsFixed(1)}'
      ' voicing=ble:${_soundSettings.bleVoicing},classic:${_soundSettings.classicVoicing}'
      '${blePitches.isNotEmpty ? ' blePitches=[${blePitches.map((p) => p.toStringAsFixed(1)).join(',')}]' : ''}',
      key: 'mapper',
    );
  }

  /// Pushes WiFi additive partial targets when they materially change (called
  /// from the 1 Hz tick and on engine start). Logs slots with hashed ids only.
  Future<void> _pushWifiPartials(AggregatorSnapshot snapshot) async {
    if (!engineRunning) return;
    if (!isEnabled(SourceId.wifi)) return;
    final targets = mapper.partialTargets(snapshot, settings: _soundSettings);
    final sigParts = targets
        .map((t) =>
            '${t.slotKey}:${t.freqHz.toStringAsFixed(2)}:'
            '${t.gain.toStringAsFixed(3)}')
        .toList()
      ..sort();
    final sig = sigParts.join('|');
    if (_partialsPushed && sig == _lastPartialPushSig) return;
    _lastPartialPushSig = sig;
    _partialsPushed = true;
    _wifiPartials = List<PartialSpec>.unmodifiable(targets);
    notifyListeners();
    // Same PartialSpec targets feed the Faust native additive chord
    // (FaustEngine.updatePartials, up to 32 slots).
    await engine.updatePartials(SourceId.wifi, targets);
    final summary = targets
        .map((t) =>
            '#${_shortId(t.slotKey)}:${t.freqHz.toStringAsFixed(1)}Hz:'
            '${t.gain.toStringAsFixed(3)}')
        .join(',');
    final engineTag = engine is FaustEngine ? ' engine=faust' : '';
    log.engine(
      'partials source=wifi$engineTag slots=${targets.length} targets=[$summary]',
      key: 'partials',
      force: true,
    );
  }

  static String _shortId(int id) =>
      (id & 0xffffffff).toRadixString(16).padLeft(8, '0').substring(0, 6);

  /// 1 Hz refresh: expire devices, update stats, emit tagged proof lines.
  Future<void> _tick() async {
    final now = DateTime.now();
    aggregator.tick(now);
    var changed = false;
    final snapshot = aggregator.snapshot(now);
    final pulse = mapper.derivePulseBpm(snapshot);
    if (pulse != _derivedPulseBpm) {
      _derivedPulseBpm = pulse;
      if (pulse > 0) await engine.setPulseBpm(pulse);
      changed = true;
    }
    final liveDevices = Mapper.liveDeviceCount(snapshot);
    _density = Mapper.densityFromSnapshot(snapshot);

    if (engineRunning && isEnabled(SourceId.wifi)) {
      await _pushWifiPartials(snapshot);
    }
    await _updateCellPulsar(snapshot);

    for (final source in SourceId.values) {
      final current = _statuses[source]!;
      final live = current.state != SourceState.off &&
          current.state != SourceState.noPermission;
      if (live) {
        final stats = aggregator.statsFor(source, now);
        _rebuildTopDevices(source);
        _statuses[source] = current.copyWith(
          eventsPerSec: stats.eventsPerSec,
          uniqueCount: stats.uniqueCount,
          lastSeenAge: stats.lastSeenAge,
          clearLastSeenAge: stats.lastSeenAge == null,
        );
        changed = true;
      } else {
        _topDevices[source] = const <DeviceTrack>[];
        // Never leave stale counters on a no-permission row; radio-off rows
        // decay through the live branch above (their tracks were reset).
        if (current.state == SourceState.noPermission &&
            (current.eventsPerSec != 0 ||
                current.uniqueCount != 0 ||
                current.lastSeenAge != null)) {
          aggregator.reset(source);
          _statuses[source] = current.copyWith(
            eventsPerSec: 0,
            uniqueCount: 0,
            clearLastSeenAge: true,
          );
          changed = true;
        }
      }
      final s = _statuses[source]!;
      log.scan(
        'source=${source.wireName} state=${s.state.wireName}'
        ' eps=${s.eventsPerSec.toStringAsFixed(2)}'
        ' unique=${s.uniqueCount}'
        ' lastSeenAgeMs=${s.lastSeenAge?.inMilliseconds ?? -1}'
        '${s.detail != null ? ' detail="${s.detail}"' : ''}',
        key: 'source-${source.wireName}',
      );
    }

    final es = engine.stats;
    final bus = es.busTriggersPerSec;
    final diag =
        engine is FaustEngine ? ' ${(engine as FaustEngine).diagnostics}' : '';
    log.engine(
      'running=${es.running} triggersTotal=${es.totalTriggers}'
      ' triggersPerSec=${es.triggersPerSec.toStringAsFixed(2)}'
      ' activeVoices=${es.activeVoices}'
      ' voiceCap=${FaustEngine.totalVoices}'
      ' derivedPulseBpm=${_derivedPulseBpm.toStringAsFixed(1)}'
      ' mappedTotal=$_mappedTriggersTotal'
      ' liveDevices=$liveDevices'
      ' density=${_density.toStringAsFixed(3)}'
      ' busBle=${bus['ble'] ?? 0} busWifi=${bus['wifi'] ?? 0}'
      ' busClassic=${bus['classic'] ?? 0} busCell=${bus['cell'] ?? 0}'
      ' busNeutral=${bus['neutral'] ?? 0}'
      ' volume=${_volume.toStringAsFixed(2)}'
      ' partialSlots=${es.partialSlots}'
      ' partials=${engine.partialsDiagnostics}'
      '$diag',
      key: 'tick',
    );

    if (changed) notifyListeners();
  }

  @override
  void dispose() {
    final hadPendingSave = _saveTimer?.isActive ?? false;
    _saveTimer?.cancel();
    _saveTimer = null;
    if (hadPendingSave) unawaited(_saveNow());
    _timer?.cancel();
    _timer = null;
    _mapperTimer?.cancel();
    _mapperTimer = null;
    for (final sub in _subs.values) {
      unawaited(sub.cancel());
    }
    _subs.clear();
    for (final scanner in scanners.values) {
      unawaited(scanner.stop());
      unawaited(scanner.dispose());
    }
    unawaited(_syntheticBleScanner.stop());
    unawaited(_syntheticBleScanner.dispose());
    unawaited(BackgroundService.instance.stop());
    unawaited(engine.dispose());
    super.dispose();
  }

  static String _oneLine(Object e) => e.toString().replaceAll('\n', ' ');
}
