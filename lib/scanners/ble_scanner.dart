// T1 owns this file: BLE scanner via flutter_blue_plus -> SignalEvent stream.
//
// Continuous BLE scan, batched to at most ~20 Hz of latest-per-device updates.
// Only the hashed remote id leaves this file; raw MACs are never logged here
// (and FlutterBluePlus's own log level is raised to warning for that reason).

import 'dart:async';

import 'package:flutter_blue_plus/flutter_blue_plus.dart';

import '../core/log.dart';
import '../core/signal_event.dart';
import '../core/source_scanner.dart';
import '../core/source_status.dart';

/// Stable 32-bit FNV-1a hash of a BLE remote id (never exposes the raw MAC).
/// The same remote id maps to the same value for the app's lifetime and
/// across runs. Note: modern Android rotates BLE MACs, so an advertiser gets
/// a new hash when its address rotates; that is platform behaviour.
int bleIdHash(String remoteId) {
  var hash = 0x811c9dc5;
  for (final unit in remoteId.codeUnits) {
    hash ^= unit;
    hash = (hash * 0x01000193) & 0xffffffff;
  }
  return hash == 0 ? 1 : hash;
}

/// Real BLE source: flutter_blue_plus continuous scan -> [SignalEvent]s.
class BleScanner extends SourceScanner {
  BleScanner({this.batchWindow = const Duration(milliseconds: 50)});

  /// Spacing between emitted batches (50 ms => at most 20 Hz).
  final Duration batchWindow;

  final StreamController<SignalEvent> _events =
      StreamController<SignalEvent>.broadcast();
  final Map<int, SignalEvent> _pending = {};

  ScannerStateCallback? _onState;

  StreamSubscription<List<ScanResult>>? _scanSub;
  StreamSubscription<BluetoothAdapterState>? _adapterSub;
  Timer? _flushTimer;

  /// Serialises lifecycle/scan-start operations in call order.
  Future<void> _tail = Future<void>.value();

  bool _wantScanning = false;
  bool _acceptResults = false;
  bool _disposed = false;
  bool _logLevelSet = false;
  BluetoothAdapterState? _adapter;
  SourceState? _lastState;
  String? _lastDetail;

  static const String _scanningDetail = 'BLE continuous scan';

  /// Placeholder id Android hands out for unavailable/unresolvable addresses.
  static const String selfPlaceholderId = '02:00:00:00:00:00';

  final SonNetLog _log = SonNetLog();

  /// Phone's own Bluetooth adapter name, fetched once and cached. Empty when
  /// unavailable/empty; the name is never logged.
  String _ownAdapterName = '';
  String _ownNameStatus = 'unfetched';

  /// Count of scan results dropped as our own device / placeholder id.
  int _selfFiltered = 0;
  Timer? _selfLogTimer;
  DateTime? _lastSelfLogAt;

  /// Number of results dropped by the automatic self-filter so far.
  int get selfFilteredCount => _selfFiltered;

  @override
  SourceId get source => SourceId.ble;

  @override
  Stream<SignalEvent> get events => _events.stream;

  @override
  set onState(ScannerStateCallback? callback) => _onState = callback;

  @override
  Future<void> start() {
    return _chain(() async {
      if (_disposed || _wantScanning) return;
      _wantScanning = true;
      _adapter = null;
      _lastState = null;
      _lastDetail = null;
      if (!_logLevelSet) {
        try {
          // FBP's default 'debug' level logs raw remote ids for every scan
          // result; warning keeps MACs out of logcat and cuts plugin spam.
          // Latch only after success so a failed call is retried next start.
          await FlutterBluePlus.setLogLevel(LogLevel.warning);
          _logLevelSet = true;
        } catch (_) {
          // Non-fatal: scanning still works with plugin default logging.
        }
      }
      if (_ownAdapterName.isEmpty) {
        // Tolerate errors/empty; never log the raw name (status word only).
        try {
          final name = (await FlutterBluePlus.adapterName).trim();
          _ownAdapterName = name;
          _ownNameStatus = name.isEmpty ? 'empty' : 'ok';
        } catch (_) {
          _ownAdapterName = '';
          _ownNameStatus = 'error';
        }
        _log.scan(
          'selfFilter=ble ownName=$_ownNameStatus'
          ' placeholder=$selfPlaceholderId',
          key: 'self-filter-config',
          force: true,
        );
      }
      _log.scan(
        'selfFiltered=ble count=$_selfFiltered',
        key: 'self-filter',
        force: true,
      );
      _attachAdapterListener();
    });
  }

  @override
  Future<void> stop() {
    _wantScanning = false;
    _acceptResults = false;
    return _chain(() async {
      _wantScanning = false;
      _acceptResults = false;
      _adapter = null;
      final adapterSub = _adapterSub;
      _adapterSub = null;
      final scanSub = _scanSub;
      _scanSub = null;
      _flushTimer?.cancel();
      _flushTimer = null;
      _pending.clear();
      await adapterSub?.cancel();
      await scanSub?.cancel();
      await _stopPlatformScan();
      _lastState = null;
      _lastDetail = null;
    });
  }

  @override
  Future<void> dispose() async {
    if (_disposed) return;
    _disposed = true;
    _selfLogTimer?.cancel();
    _selfLogTimer = null;
    await stop();
    await _events.close();
  }

  Future<void> _chain(Future<void> Function() op) {
    final next = _tail.then((_) => op());
    _tail = next.catchError((Object _) {});
    return next;
  }

  void _attachAdapterListener() {
    unawaited(_adapterSub?.cancel());
    _adapterSub = FlutterBluePlus.adapterState.listen(
      _onAdapterState,
      onError: (Object error, StackTrace _) {
        if (!_wantScanning) return;
        _report(
          SourceState.radioOff,
          detail: 'adapter state unavailable: ${_oneLine(_shortError(error))}',
        );
      },
    );
  }

  void _onAdapterState(BluetoothAdapterState state) {
    if (!_wantScanning) return;
    _adapter = state;
    switch (state) {
      case BluetoothAdapterState.on:
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.off:
        _acceptResults = false;
        _report(SourceState.radioOff, detail: 'Bluetooth off');
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.turningOff:
        _acceptResults = false;
        _report(SourceState.radioOff, detail: 'Bluetooth turning off');
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.turningOn:
        _acceptResults = false;
        _report(SourceState.radioOff, detail: 'Bluetooth turning on');
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.unauthorized:
        _acceptResults = false;
        _report(
          SourceState.noPermission,
          detail: 'Bluetooth permission denied',
        );
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.unavailable:
        _acceptResults = false;
        _report(SourceState.radioOff, detail: 'Bluetooth unavailable');
        unawaited(_chain(_applyDesiredScan));
      case BluetoothAdapterState.unknown:
        _acceptResults = false;
        _report(SourceState.ready, detail: 'Bluetooth state unknown');
        unawaited(_chain(_applyDesiredScan));
    }
  }

  /// Drives the platform scan toward the desired state (serialised via _chain).
  Future<void> _applyDesiredScan() async {
    if (!_wantScanning || _adapter != BluetoothAdapterState.on) {
      await _stopPlatformScan();
      return;
    }
    if (FlutterBluePlus.isScanningNow) {
      _acceptResults = true;
      _report(SourceState.scanning, detail: _scanningDetail);
      return;
    }

    _acceptResults = false;
    _report(SourceState.ready, detail: 'starting BLE scan');
    try {
      _attachScanListener();
      await FlutterBluePlus.startScan(
        // FBP Android filters out advertisements whose payload bytes are
        // identical to the previous one from the same MAC unless
        // continuousUpdates is true, which would reduce a phone/beacon
        // sending a constant payload to a single event per scan.
        continuousUpdates: true,
        oneByOne: true,
        androidScanMode: AndroidScanMode.lowLatency,
      );
    } catch (error) {
      _acceptResults = false;
      if (_wantScanning && _adapter == BluetoothAdapterState.on) {
        _reportFailure(error);
      }
      return;
    }

    // Adapter or scanner state may have changed while startScan was in flight.
    if (_wantScanning && _adapter == BluetoothAdapterState.on) {
      _acceptResults = true;
      _report(SourceState.scanning, detail: _scanningDetail);
    } else {
      await _stopPlatformScan();
    }
  }

  Future<void> _stopPlatformScan() async {
    _acceptResults = false;
    try {
      await FlutterBluePlus.stopScan();
    } catch (_) {
      // Platform/radio gone during teardown: nothing left to stop.
    }
  }

  void _attachScanListener() {
    _scanSub ??= FlutterBluePlus.scanResults.listen(
      _onScanResults,
      onError: (Object error, StackTrace _) => _onScanStreamError(error),
    );
  }

  void _onScanStreamError(Object error) {
    if (!_wantScanning) return;
    _acceptResults = false;
    _reportFailure(error);
  }

  void _onScanResults(List<ScanResult> results) {
    if (!_wantScanning || !_acceptResults || _disposed) return;
    for (final result in results) {
      if (_isSelfResult(result)) {
        _selfFiltered += 1;
        _logSelfFiltered();
        continue;
      }
      // Never log remoteId directly; only its stable hash travels onward.
      final idHash = bleIdHash(result.device.remoteId.str);
      final manufacturerData = result.advertisementData.manufacturerData;
      _pending[idHash] = SignalEvent(
        source: SourceId.ble,
        idHash: idHash,
        rssi: result.rssi,
        timestamp: result.timeStamp,
        manufacturer: manufacturerData.isEmpty
            ? null
            : manufacturerData.keys.first,
      );
    }
    if (_pending.isNotEmpty) _scheduleFlush();
  }

  /// Automatic self-filter: drop the phone's own advertisement (same non-empty
  /// advertised name as our adapter name) or the platform's placeholder id.
  bool _isSelfResult(ScanResult result) {
    final remoteId = result.device.remoteId.str.trim().toLowerCase();
    if (remoteId == selfPlaceholderId) return true;
    final own = _ownAdapterName;
    if (own.isEmpty) return false;
    final advName = result.advertisementData.advName.trim();
    return advName.isNotEmpty && advName == own;
  }

  /// Throttled (~1 Hz max) aggregate log of dropped self results; no names
  /// or MACs, only the running count.
  void _logSelfFiltered() {
    if (_disposed) return;
    final now = DateTime.now();
    final last = _lastSelfLogAt;
    if (last == null || now.difference(last) >= const Duration(seconds: 1)) {
      _lastSelfLogAt = now;
      _log.scan(
        'selfFiltered=ble count=$_selfFiltered',
        key: 'self-filter',
        force: true,
      );
      return;
    }
    _selfLogTimer ??= Timer(const Duration(seconds: 1), () {
      _selfLogTimer = null;
      if (_disposed) return;
      _lastSelfLogAt = DateTime.now();
      _log.scan(
        'selfFiltered=ble count=$_selfFiltered',
        key: 'self-filter',
        force: true,
      );
    });
  }

  void _scheduleFlush() {
    if (_flushTimer != null) return;
    _flushTimer = Timer(batchWindow, _flushPending);
  }

  void _flushPending() {
    _flushTimer = null;
    if (_disposed || _events.isClosed || _pending.isEmpty) return;
    final batch = _pending.values.toList(growable: false);
    _pending.clear();
    for (final event in batch) {
      _events.add(event);
    }
  }

  void _reportFailure(Object error) {
    final text = _oneLine(_shortError(error));
    final lower = text.toLowerCase();
    if (lower.contains('permission') || lower.contains('securityexception')) {
      _report(SourceState.noPermission, detail: _clip(text));
    } else if (lower.contains('location')) {
      _report(SourceState.radioOff, detail: 'location services off');
    } else if (lower.contains('turned on') ||
        lower.contains('adapter on') ||
        lower.contains('adapter is off') ||
        lower.contains('adapter is null')) {
      _report(SourceState.radioOff, detail: 'Bluetooth off');
    } else {
      _report(SourceState.radioOff, detail: 'BLE scan failed: ${_clip(text)}');
    }
  }

  void _report(SourceState state, {String? detail}) {
    if (_disposed) return;
    if (_lastState == state && _lastDetail == detail) return;
    _lastState = state;
    _lastDetail = detail;
    _onState?.call(state, detail: detail);
  }

  static String _shortError(Object error) {
    if (error is FlutterBluePlusException) {
      return error.description ?? error.toString();
    }
    return error.toString();
  }

  static String _oneLine(String text) =>
      text.replaceAll(RegExp(r'\s+'), ' ').trim();

  static String _clip(String text, [int max = 100]) =>
      text.length <= max ? text : '${text.substring(0, max - 3)}...';
}
