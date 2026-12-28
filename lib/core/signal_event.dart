// Frozen contract: unified signal event shape (PLAN.md §2).
// Every scanner (BLE, WiFi, Classic, Cellular) emits SignalEvent on its own
// module's stream; nothing downstream knows which radio produced it.
// Do not change field names/types without updating PLAN.md §2.

/// The four physical sources Phase 1 listens to.
enum SourceId { ble, wifi, classic, cell }

extension SourceIdInfo on SourceId {
  /// Short human label for UI / status panel.
  String get label => switch (this) {
    SourceId.ble => 'BLE',
    SourceId.wifi => 'WiFi',
    SourceId.classic => 'Classic BT',
    SourceId.cell => 'Cellular',
  };

  /// Stable lowercase key for logcat (`SonNetScan`) lines.
  String get wireName => name;
}

/// One observation from a scanner.
class SignalEvent {
  const SignalEvent({
    required this.source,
    required this.idHash,
    required this.rssi,
    required this.timestamp,
    this.bandOrChannel,
    this.deviceClass,
    this.manufacturer,
  });

  /// Which radio produced this event.
  final SourceId source;

  /// Stable hashed device identifier (never log raw MAC/SSID in plain text).
  final int idHash;

  /// Signal strength in dBm (0 when the platform does not report one).
  final int rssi;

  /// WiFi: frequency/band bucket; BLE: channel; Classic/Cell: optional.
  final int? bandOrChannel;

  /// Classic Bluetooth device class, or BLE/other platform class hint.
  final int? deviceClass;

  /// BLE manufacturer id (or platform-specific vendor hint).
  final int? manufacturer;

  /// When the observation happened (device clock).
  final DateTime timestamp;
}
