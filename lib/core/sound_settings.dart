// Persisted sound-design settings (SOUND DESIGN UI section) + defaults.
//
// DEFAULTS == the owner's on-device tuned settings, pulled from the phone's
// SharedPreferences and baked in 2026-12-29 (fresh installs now start here;
// stored values still override): BLE brightness 0.07 / decay 1.85 / 2 octaves
// / strikes cap 16/s / strum, WiFi smooth 1.5 s / max 32 partials / LP
// 7200 Hz / gain exponent 2.0, Classic (interim FM bell) LP 2650 Hz / decay
// 1.75 / brightness 0.46 / velocity curve 1.8 / strum, Cell instrument
// pulsar (exciter 0 / q 30.5 / noiseMix 0.03 / pulseWidth 0.28 / outLP
// 6100 Hz), membrane decay 1.7 / brightness 0.78. Octaves 0, marimba,
// WiFi headroom 0.5 / min RSSI -110, BLE velocity curve 1.5 and Classic
// device-class pitch off are unchanged from the original defaults.
//
// Mapper-side params are carried through MapperSettings.sound; Faust-native
// params are pushed with FaustEngine.setSynthParam; per-note brightness /
// decayScale travel on EngineTrigger; mapper-side params are pushed through
// FaustEngine.setSynthParam and the Faust-only DSP params shape the native voices.

import 'signal_event.dart';

/// BLE bar material indexes (match faust/ble_bar2.dsp `material` control).
class BleMaterial {
  static const int marimba = 0;
  static const int vibraphone = 1;
  static const int metal = 2;
}

class SoundSettings {
  const SoundSettings({
    // BLE
    this.bleOctave = 0,
    this.bleMaterial = BleMaterial.marimba,
    this.bleBrightness = 0.07,
    this.bleDecayScale = 1.85,
    this.bleOctaves = 2,
    this.bleVelocityCurve = 1.5,
    this.bleMaxStrikesPerSec = 16.0,
    this.bleVoicing = 'strum',
    // WiFi
    this.wifiOctave = 0,
    this.wifiSmoothSeconds = 1.5,
    this.wifiHeadroom = 0.5,
    this.wifiMaxPartials = 32,
    this.wifiMinRssiDbm = -110.0,
    this.wifiBrightnessHz = 7200.0,
    this.wifiGainCurveExponent = 2.0,
    // Classic
    this.classicOctave = 0,
    this.classicLpHz = 2650.0,
    this.classicDecayScale = 1.75,
    this.classicBrightness = 0.46,
    this.classicDeviceClassPitch = false,
    this.classicVelocityCurve = 1.8,
    this.classicVoicing = 'strum',
    // Cell ('membrane' struck hits or 'pulsar' continuous exc-c drone; both
    // native Faust instruments; switched in the Cell tile below)
    this.cellOctave = 0,
    this.cellDecayScale = 1.7,
    this.cellBrightness = 0.78,
    this.cellInstrument = 'pulsar',
    // Cell pulsar exc-c parameters (owner's on-device tuned values).
    this.cellPulsarExciter = 0,
    this.cellPulsarQ = 30.5,
    this.cellPulsarNoiseMix = 0.03,
    this.cellPulsarPulseWidth = 0.28,
    this.cellPulsarOutLpHz = 6100.0,
  });

  // BLE
  final int bleOctave; // -2..+2
  final int bleMaterial; // 0 marimba, 1 vibraphone, 2 metal
  final double bleBrightness; // 0..1 (Faust)
  final double bleDecayScale; // 0.5..2.0 (Faust)
  final int bleOctaves; // 1..5 pitch-range scale span
  final double bleVelocityCurve; // 0.5..3.0
  final double bleMaxStrikesPerSec; // 1..16
  final String bleVoicing; // 'strum' (default) or 'chord'

  // WiFi
  final int wifiOctave; // -2..+2
  final double wifiSmoothSeconds; // 0.1..10 (Faust)
  final double wifiHeadroom; // 0.1..1.0 (Faust)
  final int wifiMaxPartials; // 8, 16, 24 or 32 (default 32)
  final double wifiMinRssiDbm; // -110..-50 mapper floor
  final double wifiBrightnessHz; // 500..20000 (Faust LP)
  final double wifiGainCurveExponent; // 0.3..3.0

  // Classic (interim FM bell, faust/classic_fm.dsp)
  final int classicOctave; // -2..+2
  final double classicLpHz; // 200..5000 -> FM outLP zone (300..12000 in DSP)
  final double classicDecayScale; // 0.5..2.0 (Faust)
  final double classicBrightness; // 0..1 -> FM peak index (lab scale; 0.46 default)
  final bool classicDeviceClassPitch; // mapper
  final double classicVelocityCurve; // 0.5..3.0
  final String classicVoicing; // 'strum' (default) or 'chord'

  // Cell
  final int cellOctave; // -2..+2
  final double cellDecayScale; // 0.5..2.0 (Faust membrane)
  final double cellBrightness; // 0..1 (Faust membrane)
  final String cellInstrument; // 'pulsar' (default, Faust exc-c drone) or 'membrane'
  final int cellPulsarExciter; // 0 wide pulse, 1 granular, 2 near-additive
  final double cellPulsarQ; // 1..40 formant Q
  final double cellPulsarNoiseMix; // 0..1 breath/static noise (0 = off)
  final double cellPulsarPulseWidth; // 0.05..0.60 exciter 0 duty
  final double cellPulsarOutLpHz; // 300..12000 post lowpass Hz

  int octaveFor(SourceId source) => switch (source) {
        SourceId.ble => bleOctave,
        SourceId.wifi => wifiOctave,
        SourceId.classic => classicOctave,
        SourceId.cell => cellOctave,
      };

  static int _clampOctave(int v) => v.clamp(-2, 2).toInt();

  static double _d(double v, double lo, double hi) =>
      v.isFinite ? v.clamp(lo, hi).toDouble() : lo;

  static int _i(int v, int lo, int hi) => v.clamp(lo, hi).toInt();

  static String _cellInstrument(Object? v) =>
      v == 'pulsar' ? 'pulsar' : 'membrane';

  static String _voicing(Object? v, String fallback) =>
      v == 'chord' || v == 'strum' ? v as String : fallback;

  SoundSettings copyWith({
    int? bleOctave,
    int? bleMaterial,
    double? bleBrightness,
    double? bleDecayScale,
    int? bleOctaves,
    double? bleVelocityCurve,
    double? bleMaxStrikesPerSec,
    String? bleVoicing,
    int? wifiOctave,
    double? wifiSmoothSeconds,
    double? wifiHeadroom,
    int? wifiMaxPartials,
    double? wifiMinRssiDbm,
    double? wifiBrightnessHz,
    double? wifiGainCurveExponent,
    int? classicOctave,
    double? classicLpHz,
    double? classicDecayScale,
    double? classicBrightness,
    bool? classicDeviceClassPitch,
    double? classicVelocityCurve,
    String? classicVoicing,
    int? cellOctave,
    double? cellDecayScale,
    double? cellBrightness,
    String? cellInstrument,
    int? cellPulsarExciter,
    double? cellPulsarQ,
    double? cellPulsarNoiseMix,
    double? cellPulsarPulseWidth,
    double? cellPulsarOutLpHz,
  }) {
    return SoundSettings(
      bleOctave: _clampOctave(bleOctave ?? this.bleOctave),
      bleMaterial: _i(bleMaterial ?? this.bleMaterial, 0, 2),
      bleBrightness: _d(bleBrightness ?? this.bleBrightness, 0.0, 1.0),
      bleDecayScale: _d(bleDecayScale ?? this.bleDecayScale, 0.5, 2.0),
      bleOctaves: _i(bleOctaves ?? this.bleOctaves, 1, 5),
      bleVelocityCurve: _d(bleVelocityCurve ?? this.bleVelocityCurve, 0.5, 3.0),
      bleMaxStrikesPerSec:
          _d(bleMaxStrikesPerSec ?? this.bleMaxStrikesPerSec, 1.0, 16.0),
      bleVoicing: _voicing(bleVoicing ?? this.bleVoicing, this.bleVoicing),
      wifiOctave: _clampOctave(wifiOctave ?? this.wifiOctave),
      wifiSmoothSeconds:
          _d(wifiSmoothSeconds ?? this.wifiSmoothSeconds, 0.1, 10.0),
      wifiHeadroom: _d(wifiHeadroom ?? this.wifiHeadroom, 0.1, 1.0),
      wifiMaxPartials: const [8, 16, 24, 32].contains(wifiMaxPartials)
          ? wifiMaxPartials!
          : this.wifiMaxPartials,
      wifiMinRssiDbm: _d(wifiMinRssiDbm ?? this.wifiMinRssiDbm, -110.0, -50.0),
      wifiBrightnessHz:
          _d(wifiBrightnessHz ?? this.wifiBrightnessHz, 500.0, 20000.0),
      wifiGainCurveExponent: _d(
          wifiGainCurveExponent ?? this.wifiGainCurveExponent, 0.3, 3.0),
      classicOctave: _clampOctave(classicOctave ?? this.classicOctave),
      classicLpHz: _d(classicLpHz ?? this.classicLpHz, 200.0, 5000.0),
      classicDecayScale:
          _d(classicDecayScale ?? this.classicDecayScale, 0.5, 2.0),
      classicBrightness:
          _d(classicBrightness ?? this.classicBrightness, 0.0, 1.0),
      classicDeviceClassPitch:
          classicDeviceClassPitch ?? this.classicDeviceClassPitch,
      classicVelocityCurve:
          _d(classicVelocityCurve ?? this.classicVelocityCurve, 0.5, 3.0),
      classicVoicing:
          _voicing(classicVoicing ?? this.classicVoicing, this.classicVoicing),
      cellOctave: _clampOctave(cellOctave ?? this.cellOctave),
      cellDecayScale: _d(cellDecayScale ?? this.cellDecayScale, 0.5, 2.0),
      cellBrightness: _d(cellBrightness ?? this.cellBrightness, 0.0, 1.0),
      cellInstrument: _cellInstrument(cellInstrument ?? this.cellInstrument),
      cellPulsarExciter:
          _i(cellPulsarExciter ?? this.cellPulsarExciter, 0, 2),
      cellPulsarQ: _d(cellPulsarQ ?? this.cellPulsarQ, 1.0, 40.0),
      cellPulsarNoiseMix:
          _d(cellPulsarNoiseMix ?? this.cellPulsarNoiseMix, 0.0, 1.0),
      cellPulsarPulseWidth: _d(
          cellPulsarPulseWidth ?? this.cellPulsarPulseWidth, 0.05, 0.60),
      cellPulsarOutLpHz:
          _d(cellPulsarOutLpHz ?? this.cellPulsarOutLpHz, 300.0, 12000.0),
    );
  }

  Map<String, Object?> toJson() => {
        'bleOctave': bleOctave,
        'bleMaterial': bleMaterial,
        'bleBrightness': bleBrightness,
        'bleDecayScale': bleDecayScale,
        'bleOctaves': bleOctaves,
        'bleVelocityCurve': bleVelocityCurve,
        'bleMaxStrikesPerSec': bleMaxStrikesPerSec,
        'bleVoicing': bleVoicing,
        'wifiOctave': wifiOctave,
        'wifiSmoothSeconds': wifiSmoothSeconds,
        'wifiHeadroom': wifiHeadroom,
        'wifiMaxPartials': wifiMaxPartials,
        'wifiMinRssiDbm': wifiMinRssiDbm,
        'wifiBrightnessHz': wifiBrightnessHz,
        'wifiGainCurveExponent': wifiGainCurveExponent,
        'classicOctave': classicOctave,
        'classicLpHz': classicLpHz,
        'classicDecayScale': classicDecayScale,
        'classicBrightness': classicBrightness,
        'classicDeviceClassPitch': classicDeviceClassPitch,
        'classicVelocityCurve': classicVelocityCurve,
        'classicVoicing': classicVoicing,
        'cellOctave': cellOctave,
        'cellDecayScale': cellDecayScale,
        'cellBrightness': cellBrightness,
        'cellInstrument': cellInstrument,
        'cellPulsarExciter': cellPulsarExciter,
        'cellPulsarQ': cellPulsarQ,
        'cellPulsarNoiseMix': cellPulsarNoiseMix,
        'cellPulsarPulseWidth': cellPulsarPulseWidth,
        'cellPulsarOutLpHz': cellPulsarOutLpHz,
      };

  /// Tolerant loader: any missing/corrupt/out-of-range value falls back to the
  /// default (never throws).
  factory SoundSettings.fromJson(Object? raw) {
    const def = SoundSettings();
    if (raw is! Map) return def;
    double d(String k, double fallback) {
      final v = raw[k];
      if (v is num && v.isFinite) return v.toDouble();
      return fallback;
    }

    int i(String k, int fallback) {
      final v = raw[k];
      if (v is num) return v.round();
      return fallback;
    }

    bool b(String k, bool fallback) {
      final v = raw[k];
      if (v is bool) return v;
      return fallback;
    }

    try {
      return SoundSettings(
        bleOctave: _clampOctave(i('bleOctave', def.bleOctave)),
        bleMaterial: _i(i('bleMaterial', def.bleMaterial), 0, 2),
        bleBrightness: _d(d('bleBrightness', def.bleBrightness), 0.0, 1.0),
        bleDecayScale: _d(d('bleDecayScale', def.bleDecayScale), 0.5, 2.0),
        bleOctaves: _i(i('bleOctaves', def.bleOctaves), 1, 5),
        bleVelocityCurve:
            _d(d('bleVelocityCurve', def.bleVelocityCurve), 0.5, 3.0),
        bleMaxStrikesPerSec:
            _d(d('bleMaxStrikesPerSec', def.bleMaxStrikesPerSec), 1.0, 16.0),
        bleVoicing: _voicing(raw['bleVoicing'], def.bleVoicing),
        wifiOctave: _clampOctave(i('wifiOctave', def.wifiOctave)),
        wifiSmoothSeconds:
            _d(d('wifiSmoothSeconds', def.wifiSmoothSeconds), 0.1, 10.0),
        wifiHeadroom: _d(d('wifiHeadroom', def.wifiHeadroom), 0.1, 1.0),
        wifiMaxPartials: const [8, 16, 24, 32]
                .contains(i('wifiMaxPartials', def.wifiMaxPartials))
            ? i('wifiMaxPartials', def.wifiMaxPartials)
            : def.wifiMaxPartials,
        wifiMinRssiDbm:
            _d(d('wifiMinRssiDbm', def.wifiMinRssiDbm), -110.0, -50.0),
        wifiBrightnessHz:
            _d(d('wifiBrightnessHz', def.wifiBrightnessHz), 500.0, 20000.0),
        wifiGainCurveExponent: _d(
            d('wifiGainCurveExponent', def.wifiGainCurveExponent), 0.3, 3.0),
        classicOctave: _clampOctave(i('classicOctave', def.classicOctave)),
        classicLpHz: _d(d('classicLpHz', def.classicLpHz), 200.0, 5000.0),
        classicDecayScale:
            _d(d('classicDecayScale', def.classicDecayScale), 0.5, 2.0),
        classicBrightness:
            _d(d('classicBrightness', def.classicBrightness), 0.0, 1.0),
        classicDeviceClassPitch: b(
            'classicDeviceClassPitch', def.classicDeviceClassPitch),
        classicVelocityCurve:
            _d(d('classicVelocityCurve', def.classicVelocityCurve), 0.5, 3.0),
        classicVoicing: _voicing(raw['classicVoicing'], def.classicVoicing),
        cellOctave: _clampOctave(i('cellOctave', def.cellOctave)),
        cellDecayScale: _d(d('cellDecayScale', def.cellDecayScale), 0.5, 2.0),
        cellBrightness: _d(d('cellBrightness', def.cellBrightness), 0.0, 1.0),
        cellInstrument: _cellInstrument(raw['cellInstrument']),
        cellPulsarExciter: _i(i('cellPulsarExciter', def.cellPulsarExciter), 0, 2),
        cellPulsarQ: _d(d('cellPulsarQ', def.cellPulsarQ), 1.0, 40.0),
        cellPulsarNoiseMix:
            _d(d('cellPulsarNoiseMix', def.cellPulsarNoiseMix), 0.0, 1.0),
        cellPulsarPulseWidth: _d(
            d('cellPulsarPulseWidth', def.cellPulsarPulseWidth), 0.05, 0.60),
        cellPulsarOutLpHz: _d(
            d('cellPulsarOutLpHz', def.cellPulsarOutLpHz), 300.0, 12000.0),
      );
    } catch (_) {
      return def;
    }
  }
}
