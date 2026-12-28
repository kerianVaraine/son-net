// Debug-only synthetic BLE injector (PLAN.md §4 T1).
//
// Emits fake SignalEvents with random-walk RSSI so the
// Aggregator -> Mapper -> SoundEngine pipeline can be exercised with no radios.
// It is NOT a scanner: every event carries the reserved test manufacturer id
// 0xFFFF and the status detail says SYNTHETIC. It proves the pipeline only —
// never claim it proves the BLE radio path. Disabled outside debug builds.

import 'dart:async';
import 'dart:math';

import 'package:flutter/foundation.dart';

import '../core/signal_event.dart';
import '../core/source_scanner.dart';
import '../core/source_status.dart';
import 'ble_scanner.dart' show bleIdHash;

/// Fake BLE source implementing [SourceScanner] so it can stand in for
/// [BleScanner] behind a debug toggle.
class SyntheticBleScanner extends SourceScanner {
  SyntheticBleScanner({
    int deviceCount = 4,
    double ratePerDeviceHz = 5.0,
    int? seed,
  }) : deviceCount = deviceCount < 1 ? 1 : deviceCount,
       ratePerDeviceHz = ratePerDeviceHz <= 0 ? 1.0 : ratePerDeviceHz,
       _random = Random(seed);

  /// Number of fake advertisers.
  final int deviceCount;

  /// Mean advertisements per second per fake device. Capped at 20 Hz by the
  /// 50 ms tick (one event per device per tick).
  final double ratePerDeviceHz;

  final Random _random;
  final StreamController<SignalEvent> _events =
      StreamController<SignalEvent>.broadcast();
  final List<_FakeDevice> _devices = [];

  ScannerStateCallback? _onState;
  Timer? _timer;
  bool _running = false;
  bool _disposed = false;

  /// Reserved/test manufacturer id tagging fake events.
  static const int syntheticManufacturerId = 0xFFFF;

  /// Fixed emission cadence: same ~20 Hz ceiling as the real BLE scanner.
  static const Duration tickInterval = Duration(milliseconds: 50);

  /// Detail string surfaced in the status panel and `SonNetScan` lines.
  static const String syntheticDetail = 'SYNTHETIC fake BLE (not a radio)';

  @override
  SourceId get source => SourceId.ble;

  @override
  Stream<SignalEvent> get events => _events.stream;

  @override
  set onState(ScannerStateCallback? callback) => _onState = callback;

  @override
  Future<void> start() async {
    if (_disposed || _running) return;
    if (!kDebugMode) {
      _onState?.call(
        SourceState.radioOff,
        detail: 'synthetic injector is debug-only',
      );
      return;
    }
    _running = true;
    _ensureDevices();
    _onState?.call(SourceState.scanning, detail: syntheticDetail);
    _timer?.cancel();
    _timer = Timer.periodic(tickInterval, (_) => _tick());
  }

  @override
  Future<void> stop() async {
    _running = false;
    _timer?.cancel();
    _timer = null;
  }

  @override
  Future<void> dispose() async {
    if (_disposed) return;
    _disposed = true;
    await stop();
    await _events.close();
  }

  void _ensureDevices() {
    if (_devices.length == deviceCount) return;
    _devices
      ..clear()
      ..addAll([
        for (var i = 0; i < deviceCount; i++) _FakeDevice.create(i, _random),
      ]);
  }

  void _tick() {
    if (!_running || _disposed || _events.isClosed) return;
    final now = DateTime.now();
    final probability = (ratePerDeviceHz * tickInterval.inMilliseconds / 1000.0)
        .clamp(0.0, 1.0)
        .toDouble();
    for (final device in _devices) {
      if (_random.nextDouble() >= probability) continue;
      device.walk(_random);
      _events.add(
        SignalEvent(
          source: SourceId.ble,
          idHash: device.idHash,
          rssi: device.rssi,
          timestamp: now,
          manufacturer: syntheticManufacturerId,
        ),
      );
    }
  }
}

class _FakeDevice {
  _FakeDevice({
    required this.idHash,
    required this.baseline,
    required this.rssi,
  });

  factory _FakeDevice.create(int index, Random random) {
    final baseline = -55 - random.nextInt(31); // -55..-85 dBm
    return _FakeDevice(
      idHash: bleIdHash('synthetic:$index'),
      baseline: baseline,
      rssi: baseline,
    );
  }

  final int idHash;
  final int baseline;
  int rssi;

  /// Random walk (-2..+2 dBm steps) with a slight pull toward the baseline.
  void walk(Random random) {
    final step = random.nextInt(5) - 2;
    final pull = ((baseline - rssi) * 0.08).round();
    var next = rssi + step + pull;
    if (next < -95) next = -95;
    if (next > -35) next = -35;
    rssi = next;
  }
}
