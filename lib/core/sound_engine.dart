// Frozen contract: SoundEngine abstract interface (PLAN.md §2).
// The only implementation is FaustEngine (native libfaust_engine.so via
// FaustPlugin); scanners/aggregator/mapper never touch audio plugins directly.
// Do not add plugin types to this file's public API.

import 'signal_event.dart';

/// A single sound request produced by the Mapper (or the T0 test-tone loop).
class EngineTrigger {
  const EngineTrigger({
    this.source,
    this.idHash,
    required this.pitchHz,
    required this.velocity,
    this.duration = const Duration(milliseconds: 180),
    this.attackMs,
    this.brightness,
    this.decayScale,
  });

  /// Source bus/timbre target; null means the neutral test tone.
  final SourceId? source;

  /// Optional device identity for per-device voices (T2+).
  final int? idHash;

  /// Pitch in Hz.
  final double pitchHz;

  /// Normalized loudness 0..1 (before master volume).
  final double velocity;

  /// Length of the voice in milliseconds.
  final Duration duration;

  /// Optional attack time (ms) overriding the engine's default short attack.
  /// Used by backdrop pads: the Mapper derives a slower or faster attack from
  /// each source's aggregate scan rate. Null = engine default envelope.
  final double? attackMs;

  /// Optional per-trigger brightness 0..1 (SOUND DESIGN per-source parameter).
  /// Read by FaustEngine.
  final double? brightness;

  /// Optional decay-scale multiplier (SOUND DESIGN per-source decay). Folded
  /// into the Faust decay scale.
  final double? decayScale;
}

/// One additive partial target for [SoundEngine.updatePartials] (WiFi
/// spectral route). [slotKey] is a stable per-device id (hashed BSSID).
class PartialSpec {
  const PartialSpec({
    required this.slotKey,
    required this.freqHz,
    required this.gain,
    this.rssiDbm,
    this.harmonic = 1,
  });

  final int slotKey;
  final double freqHz;
  final double gain;

  /// Source AP RSSI EMA (dBm) from the Mapper, for UI readouts only; engines
  /// ignore it.
  final double? rssiDbm;

  /// Harmonic multiplier from the same-MHz collision rule (x1..x4), UI label
  /// only; engines ignore it.
  final int harmonic;
}

/// Engine counters surfaced in `SonNetEngine` logcat lines and the status UI.
class SoundEngineStats {
  const SoundEngineStats({
    required this.running,
    required this.totalTriggers,
    required this.triggersPerSec,
    required this.activeVoices,
    this.busTriggersPerSec = const {},
    this.partialSlots = 0,
  });

  static const SoundEngineStats idle = SoundEngineStats(
    running: false,
    totalTriggers: 0,
    triggersPerSec: 0,
    activeVoices: 0,
  );

  final bool running;
  final int totalTriggers;
  final double triggersPerSec;
  final int activeVoices;

  /// Trailing-1-second trigger counts per source bus key (`ble`, `wifi`,
  /// `classic`, `cell`, `neutral`) for the ~1 Hz aggregate proof line (T2).
  final Map<String, int> busTriggersPerSec;

  /// Number of live additive partial slots (tracked separately from the
  /// trigger-voice cap; still summed into [activeVoices]).
  final int partialSlots;
}

/// Abstract sound engine contract.
abstract class SoundEngine {
  /// Prepare native audio resources. Safe to call multiple times.
  Future<void> init();

  /// True between [start] and [stop].
  bool get isRunning;

  /// Begin audio output (T0: internal test-grid test tone (no user tempo); later: live voices).
  Future<void> start();

  /// Stop audio output and silence all active voices.
  Future<void> stop();

  /// Internal grid pulse in BPM, derived by Aggregator/Mapper from scan rates
  /// (never from a UI control). Drives quantized trigger scheduling (T1+).
  Future<void> setPulseBpm(double bpm);

  /// Master volume 0..1.
  Future<void> setVolume(double volume);

  /// Live-device density 0..1 (from total unique devices across all sources;
  /// see Mapper.densityFromSnapshot). The noise bed was removed by user
  /// direction, so this is currently a documented NO-OP kept as the future
  /// hook for density-driven sound mapping. Density has NO audio effect.
  Future<void> setDensity(double density);

  /// Per-source gain multiplier (UI gain sliders), range 0.0..1.5, default
  /// 1.0. 0 = that source is silent; >1 boosts quiet sources (effective voice
  /// volume may exceed 1.0 up to ~2.0; the master limiter guards peaks).
  /// Applies to mapped triggers AND the debug audition of that bus; the
  /// neutral chirp/test tone stays at 1.0.
  Future<void> setSourceGain(SourceId source, double gain);

  /// Play one Mapper-directed voice (T1+). No-op while stopped.
  Future<void> trigger(EngineTrigger trigger);

  /// Debug/verification audition: plays every timbre bus in turn at the same
  /// reference pitch (440 Hz) and high velocity (0.9), then a neutral pitch
  /// ladder (220 / 440 / 880 Hz) so timbre and pitch changing can be judged by
  /// ear, ~0.9 s apart. Reports each step via [onBus] as it starts and `null`
  /// at the end. No-op when the engine is stopped.
  Future<void> auditionTimbres({
    void Function(String? bus, double? pitchHz)? onBus,
  });

  /// WiFi additive spectral route: target partial specs for [source].
  /// Slots are keyed by stable [PartialSpec.slotKey]; the engine smooths
  /// toward them. Default no-op for other engine implementations.
  Future<void> updatePartials(SourceId source, List<PartialSpec> partials) async {}

  /// One-line partial-pool diagnostics (slot/voice counts, wifi gain).
  String get partialsDiagnostics => 'slots=0';

  /// Current counters snapshot.
  SoundEngineStats get stats;

  /// Release native resources.
  Future<void> dispose();
}
