// T4: Classic Bluetooth + cellular scanners over the Kotlin platform channel.
//
// Native side lives in
// android/app/src/main/kotlin/io/github/kerianvaraine/son_net/classiccell/ClassicCellPlugin.kt
// and is registered from MainActivity.configureFlutterEngine.
//
// Channel protocol
// ----------------
// EventChannel `sonnet/classic_cell_events` (each message is a Map):
//   state message:
//     {source: 'classic'|'cell', kind: 'state', state: <string>, detail: <string?>}
//   classic event:
//     {source: 'classic', kind: 'event', address: <raw MAC>, rssi: <int dBm>,
//      deviceClass: <int?>}
//   cell event:
//     {source: 'cell', kind: 'event', identity: <raw cell identity string>,
//      rssi: <int dBm>, rat: <int TelephonyManager.NETWORK_TYPE_*>, level: <int 0..4>}
//   state strings (match SourceStateLabel.wireName):
//     'ready' | 'scanning' | 'radio-off' | 'no-permission' | 'throttled'
//
// MethodChannel `sonnet/classic_cell_methods`:
//   'startClassic' -> initial state map {state, detail} (same state strings)
//   'stopClassic'  -> null
//   'startCell'    -> initial state map {state, detail}
//   'stopCell'     -> null
//
// Raw MAC addresses / cell identities never leave this file: SignalEvents
// carry only a stable hash (`idHash`); nothing raw is logged.

import 'dart:async';
import 'dart:convert';

import 'package:flutter/services.dart';

import '../core/log.dart';
import '../core/signal_event.dart';
import '../core/source_scanner.dart';
import '../core/source_status.dart';

/// Single shared connection to the native classic/cell plugin. Both scanners
/// listen to the same EventChannel stream and filter by `source`.
class _ClassicCellChannel {
  _ClassicCellChannel._();

  static final _ClassicCellChannel instance = _ClassicCellChannel._();

  static const MethodChannel _methods =
      MethodChannel('sonnet/classic_cell_methods');
  static const EventChannel _channel =
      EventChannel('sonnet/classic_cell_events');

  final StreamController<Map<String, Object?>> _controller =
      StreamController<Map<String, Object?>>.broadcast();
  final SonNetLog _log = SonNetLog();
  StreamSubscription<dynamic>? _nativeSub;

  Stream<Map<String, Object?>> get events => _controller.stream;

  /// Subscribe to the native EventChannel once for the app's lifetime.
  void ensureListening() {
    if (_nativeSub != null) return;
    _nativeSub = _channel.receiveBroadcastStream().listen(
      _onNativeEvent,
      onError: (Object error) {
        _log.scan(
          'channel=classic_cell error=${_oneLine(error)}',
          key: 'channel-error',
        );
      },
    );
  }

  void _onNativeEvent(dynamic event) {
    if (event is! Map) return;
    final map = <String, Object?>{};
    event.forEach((key, value) {
      if (key is String) map[key] = value;
    });
    if (!map.containsKey('source') || !map.containsKey('kind')) return;
    if (!_controller.isClosed) _controller.add(map);
  }

  /// Invoke a control method. Returns the decoded map result, or null when the
  /// call was void or the channel failed (failure is logged, never thrown).
  Future<Map<String, Object?>?> invoke(String method) async {
    try {
      final result = await _methods.invokeMethod<dynamic>(method);
      if (result is! Map) return null;
      final map = <String, Object?>{};
      result.forEach((key, value) {
        if (key is String) map[key] = value;
      });
      return map;
    } on PlatformException catch (e) {
      _log.scan(
        'channel=classic_cell method=$method error=${e.code}: '
        '${_oneLine(e.message ?? '')}',
        key: 'channel-error',
      );
      return null;
    } on MissingPluginException {
      _log.scan(
        'channel=classic_cell method=$method error=missing-plugin',
        key: 'channel-error',
      );
      return null;
    }
  }
}

/// FNV-1a 64-bit over UTF-8, folded to a non-negative 63-bit id. Stable across
/// runs so the Aggregator tracks the same device; not a security hash.
int _hashId(String raw) {
  var hash = -3750763034362895579; // 0xcbf29ce484222325 as signed 64-bit
  const prime = 1099511628211; // 0x100000001b3
  for (final byte in utf8.encode(raw)) {
    hash ^= byte;
    hash *= prime;
  }
  return hash >>> 1;
}

SourceState? _parseState(Object? raw) => switch (raw) {
  'ready' => SourceState.ready,
  'scanning' => SourceState.scanning,
  'radio-off' => SourceState.radioOff,
  'no-permission' => SourceState.noPermission,
  'throttled' => SourceState.throttled,
  'off' => SourceState.off,
  _ => null,
};

int? _asInt(Object? value) {
  if (value is num) return value.toInt();
  if (value is String) return int.tryParse(value);
  return null;
}

String _oneLine(Object e) => e.toString().replaceAll('\n', ' ');

/// Classic Bluetooth discovery → sparse SignalEvents (RSSI + device class).
class ClassicScanner implements SourceScanner {
  ClassicScanner();

  final _ClassicCellChannel _channel = _ClassicCellChannel.instance;
  final StreamController<SignalEvent> _events =
      StreamController<SignalEvent>.broadcast();

  ScannerStateCallback? _onState;
  StreamSubscription<Map<String, Object?>>? _sub;
  bool _running = false;

  @override
  SourceId get source => SourceId.classic;

  @override
  Stream<SignalEvent> get events => _events.stream;

  @override
  set onState(ScannerStateCallback? callback) => _onState = callback;

  @override
  Future<void> start() async {
    if (_running) return;
    _running = true;
    await _sub?.cancel();
    _sub = _channel.events.listen(_onMessage);
    _channel.ensureListening();
    final result = await _channel.invoke('startClassic');
    if (!_running) return;
    if (result == null) {
      _onState?.call(
        SourceState.radioOff,
        detail: 'classic_cell channel unavailable',
      );
      return;
    }
    _applyState(result);
  }

  @override
  Future<void> stop() async {
    if (!_running) return;
    _running = false;
    await _sub?.cancel();
    _sub = null;
    await _channel.invoke('stopClassic');
  }

  @override
  Future<void> dispose() async {
    await stop();
    await _events.close();
  }

  void _onMessage(Map<String, Object?> msg) {
    if (msg['source'] != 'classic') return;
    if (msg['kind'] == 'state') {
      _applyState(msg);
    } else if (msg['kind'] == 'event') {
      _emitEvent(msg);
    }
  }

  void _applyState(Map<String, Object?> msg) {
    if (!_running) return;
    final state = _parseState(msg['state']);
    if (state == null || state == SourceState.off) return;
    final detail = msg['detail'];
    _onState?.call(state, detail: detail is String ? detail : null);
  }

  void _emitEvent(Map<String, Object?> msg) {
    if (!_running || _events.isClosed) return;
    final address = msg['address'];
    if (address is! String || address.isEmpty) return;
    final rssi = _asInt(msg['rssi']) ?? 0;
    final deviceClass = _asInt(msg['deviceClass']);
    _events.add(
      SignalEvent(
        source: SourceId.classic,
        idHash: _hashId('classic:${address.toUpperCase()}'),
        rssi: rssi,
        deviceClass: deviceClass,
        timestamp: DateTime.now(),
      ),
    );
  }
}

/// Cellular info polling → slow backdrop SignalEvents (dBm + RAT as class).
class CellScanner implements SourceScanner {
  CellScanner();

  final _ClassicCellChannel _channel = _ClassicCellChannel.instance;
  final StreamController<SignalEvent> _events =
      StreamController<SignalEvent>.broadcast();

  ScannerStateCallback? _onState;
  StreamSubscription<Map<String, Object?>>? _sub;
  bool _running = false;

  @override
  SourceId get source => SourceId.cell;

  @override
  Stream<SignalEvent> get events => _events.stream;

  @override
  set onState(ScannerStateCallback? callback) => _onState = callback;

  @override
  Future<void> start() async {
    if (_running) return;
    _running = true;
    await _sub?.cancel();
    _sub = _channel.events.listen(_onMessage);
    _channel.ensureListening();
    final result = await _channel.invoke('startCell');
    if (!_running) return;
    if (result == null) {
      _onState?.call(
        SourceState.radioOff,
        detail: 'classic_cell channel unavailable',
      );
      return;
    }
    _applyState(result);
  }

  @override
  Future<void> stop() async {
    if (!_running) return;
    _running = false;
    await _sub?.cancel();
    _sub = null;
    await _channel.invoke('stopCell');
  }

  @override
  Future<void> dispose() async {
    await stop();
    await _events.close();
  }

  void _onMessage(Map<String, Object?> msg) {
    if (msg['source'] != 'cell') return;
    if (msg['kind'] == 'state') {
      _applyState(msg);
    } else if (msg['kind'] == 'event') {
      _emitEvent(msg);
    }
  }

  void _applyState(Map<String, Object?> msg) {
    if (!_running) return;
    final state = _parseState(msg['state']);
    if (state == null || state == SourceState.off) return;
    final detail = msg['detail'];
    _onState?.call(state, detail: detail is String ? detail : null);
  }

  void _emitEvent(Map<String, Object?> msg) {
    if (!_running || _events.isClosed) return;
    final identity = msg['identity'];
    if (identity is! String || identity.isEmpty) return;
    final rssi = _asInt(msg['rssi']) ?? 0;
    final rat = _asInt(msg['rat']);
    _events.add(
      SignalEvent(
        source: SourceId.cell,
        idHash: _hashId('cell:$identity'),
        rssi: rssi,
        deviceClass: rat,
        timestamp: DateTime.now(),
      ),
    );
  }
}
