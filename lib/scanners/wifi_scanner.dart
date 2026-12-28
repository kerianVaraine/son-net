// T3: WiFi scanner via `wifi_scan` -> AP snapshot SignalEvents.
//
// Android throttles foreground `startScan()` to 4 per 2 minutes, so scans are
// requested on a running cycle (>=30 s apart, guarded by a local 4/2min rolling
// window) and refused/failed requests back off instead of throwing. The plugin's
// passive result stream is listened to as well, and each requested cycle also
// fetches cached results as a fallback. The scanner never throws out of a timer
// or event callback; every degraded condition is surfaced through `onState`.
//
// Privacy: only counts and capability codes leave this file. Raw BSSID/SSID are
// never logged or put into a SignalEvent (APs are identified by a stable FNV-1a
// hash of the BSSID).

import 'dart:async';

import 'package:flutter/services.dart' show PlatformException;
import 'package:wifi_scan/wifi_scan.dart';

import '../core/signal_event.dart';
import '../core/source_scanner.dart';
import '../core/source_status.dart';

class WifiScanner implements SourceScanner {
  /// Spacing between scan requests. 32 s keeps us under Android's 4/2min cap
  /// even with timer jitter; the rolling-window guard below enforces the cap.
  static const Duration scanInterval = Duration(seconds: 32);

  /// Android foreground scan throttle window and allowance.
  static const Duration throttleWindow = Duration(seconds: 120);
  static const int maxScansPerWindow = 4;

  /// Backoff after a refused/failed scan request: 60 s, 120 s, 120 s, ...
  static const Duration _firstBackoff = Duration(seconds: 60);
  static const Duration _maxBackoff = Duration(seconds: 120);

  /// How often to re-check permissions/location service while blocked.
  static const Duration _blockedRecheck = Duration(seconds: 15);

  /// Grace period after startScan() before the cached-results fallback fetch.
  static const Duration _fetchSettleDelay = Duration(seconds: 6);

  /// Identical snapshots arriving this close together (e.g. the plugin's
  /// broadcast plus our fallback fetch for the same scan) emit events once.
  static const Duration _duplicateWindow = Duration(seconds: 10);

  @override
  SourceId get source => SourceId.wifi;

  final StreamController<SignalEvent> _events =
      StreamController<SignalEvent>.broadcast();

  @override
  Stream<SignalEvent> get events => _events.stream;

  ScannerStateCallback? _onState;

  @override
  set onState(ScannerStateCallback? callback) => _onState = callback;

  bool _running = false;
  StreamSubscription<List<WiFiAccessPoint>>? _resultsSub;
  Timer? _cycleTimer;
  Timer? _fetchTimer;

  /// Start times of accepted scan requests inside [throttleWindow].
  final List<DateTime> _scanStarts = <DateTime>[];
  int _consecutiveFailures = 0;

  SourceState? _lastState;
  String? _lastDetail;

  DateTime? _lastEmitAt;
  int? _lastFingerprint;

  @override
  Future<void> start() async {
    if (_running) return;
    _running = true;
    _consecutiveFailures = 0;
    _scanStarts.clear();
    _lastState = null;
    _lastDetail = null;
    _lastEmitAt = null;
    _lastFingerprint = null;

    // First check may let the plugin ask for its location permission. AppState
    // has already requested the core permissions before calling start().
    final ready = await _checkCapabilities(askPermissions: true);
    if (!_running) return;
    if (!ready) {
      _scheduleCycle(_blockedRecheck);
      return;
    }

    _listenForResults();
    _setState(SourceState.scanning, 'starting WiFi scan');
    await _runCycle();
  }

  @override
  Future<void> stop() async {
    _running = false;
    _cycleTimer?.cancel();
    _cycleTimer = null;
    _fetchTimer?.cancel();
    _fetchTimer = null;

    final sub = _resultsSub;
    _resultsSub = null;
    if (sub != null) {
      try {
        await sub.cancel();
      } catch (_) {
        // Platform teardown failures must not break toggle-off.
      }
    }

    _scanStarts.clear();
    _consecutiveFailures = 0;
    _lastState = null;
    _lastDetail = null;
    _lastEmitAt = null;
    _lastFingerprint = null;
  }

  @override
  Future<void> dispose() async {
    await stop();
    if (!_events.isClosed) await _events.close();
  }

  // ---------------------------------------------------------------------------
  // Capability checks / state mapping
  // ---------------------------------------------------------------------------

  Future<bool> _checkCapabilities({required bool askPermissions}) async {
    try {
      final canStart = await WiFiScan.instance.canStartScan(
        askPermissions: askPermissions,
      );
      if (!_running) return false;
      final startIssue = _startIssue(canStart);
      if (startIssue.isBlocked) {
        _setState(startIssue.state!, startIssue.detail);
        return false;
      }

      final canGet = await WiFiScan.instance.canGetScannedResults(
        askPermissions: askPermissions,
      );
      if (!_running) return false;
      final getIssue = _resultsIssue(canGet);
      if (getIssue.isBlocked) {
        _setState(getIssue.state!, getIssue.detail);
        return false;
      }
      return true;
    } catch (e) {
      if (_running) {
        _setState(
          SourceState.radioOff,
          'WiFi capability check failed: ${_brief(e)}',
        );
      }
      return false;
    }
  }

  static _Issue _startIssue(CanStartScan can) => switch (can) {
        CanStartScan.yes => const _Issue.ok(),
        CanStartScan.notSupported =>
          const _Issue(SourceState.radioOff, 'WiFi scanning not supported'),
        CanStartScan.noLocationPermissionRequired =>
          const _Issue(SourceState.noPermission, 'location permission required for WiFi'),
        CanStartScan.noLocationPermissionDenied =>
          const _Issue(SourceState.noPermission, 'location permission denied'),
        CanStartScan.noLocationPermissionUpgradeAccuracy =>
          const _Issue(SourceState.noPermission, 'precise location permission required'),
        CanStartScan.noLocationServiceDisabled =>
          const _Issue(SourceState.radioOff, 'location services off (needed for WiFi scan)'),
        CanStartScan.failed =>
          const _Issue(SourceState.radioOff, 'WiFi scan unavailable (failed)'),
      };

  static _Issue _resultsIssue(CanGetScannedResults can) => switch (can) {
        CanGetScannedResults.yes => const _Issue.ok(),
        CanGetScannedResults.notSupported =>
          const _Issue(SourceState.radioOff, 'WiFi results not supported'),
        CanGetScannedResults.noLocationPermissionRequired =>
          const _Issue(SourceState.noPermission, 'location permission required for WiFi results'),
        CanGetScannedResults.noLocationPermissionDenied =>
          const _Issue(SourceState.noPermission, 'location permission denied'),
        CanGetScannedResults.noLocationPermissionUpgradeAccuracy =>
          const _Issue(SourceState.noPermission, 'precise location permission required'),
        CanGetScannedResults.noLocationServiceDisabled =>
          const _Issue(SourceState.radioOff, 'location services off (needed for WiFi results)'),
      };

  // ---------------------------------------------------------------------------
  // Scan cycle / throttle / backoff
  // ---------------------------------------------------------------------------

  Future<void> _runCycle() async {
    if (!_running) return;

    // Re-checks never prompt: the user asked for this source already, and the
    // initial check in start() was the one chance to ask via the plugin.
    final canScan = await _checkCapabilities(askPermissions: false);
    if (!_running) return;
    if (!canScan) {
      _scheduleCycle(_blockedRecheck);
      return;
    }

    final now = DateTime.now();
    _pruneScanStarts(now);
    if (_scanStarts.length >= maxScansPerWindow) {
      final oldest = _scanStarts.first;
      final remaining = throttleWindow - now.difference(oldest) +
          const Duration(seconds: 1);
      final delay = remaining.isNegative ? const Duration(seconds: 1) : remaining;
      _setState(
        SourceState.throttled,
        'local throttle guard: $maxScansPerWindow scans/2min;'
        ' next in ${delay.inSeconds}s',
      );
      _scheduleCycle(delay);
      return;
    }

    await _requestScan(now);
  }

  Future<void> _requestScan(DateTime now) async {
    bool accepted;
    Object? error;
    try {
      accepted = await WiFiScan.instance.startScan();
    } catch (e) {
      accepted = false;
      error = e;
    }
    if (!_running) return;

    if (accepted) {
      _consecutiveFailures = 0;
      _scanStarts.add(now);
      _pruneScanStarts(now);
      _setState(SourceState.scanning, 'scan requested');

      // Fallback in case the SCAN_RESULTS_AVAILABLE broadcast does not arrive
      // (e.g. platform throttled a "successful" request silently).
      _fetchTimer?.cancel();
      _fetchTimer = Timer(_fetchSettleDelay, () {
        _fetchTimer = null;
        unawaited(_fetchAndEmit());
      });

      _scheduleCycle(scanInterval);
      return;
    }

    _consecutiveFailures++;
    final backoff = _backoffFor(_consecutiveFailures);
    final why = error == null
        ? 'scan request refused (throttled)'
        : 'scan request failed (${_brief(error)})';
    _setState(
      SourceState.throttled,
      '$why; backing off ${backoff.inSeconds}s',
    );
    _scheduleCycle(backoff);
  }

  void _pruneScanStarts(DateTime now) {
    _scanStarts.removeWhere((t) => now.difference(t) >= throttleWindow);
  }

  static Duration _backoffFor(int failures) {
    final exp = failures <= 1 ? 0 : (failures - 1 > 3 ? 3 : failures - 1);
    final delay = _firstBackoff * (1 << exp);
    return delay > _maxBackoff ? _maxBackoff : delay;
  }

  void _scheduleCycle(Duration delay) {
    _cycleTimer?.cancel();
    _cycleTimer = null;
    if (!_running) return;
    _cycleTimer = Timer(delay, () {
      _cycleTimer = null;
      unawaited(_runCycle());
    });
  }

  // ---------------------------------------------------------------------------
  // Result ingestion -> SignalEvents
  // ---------------------------------------------------------------------------

  void _listenForResults() {
    _resultsSub?.cancel();
    _resultsSub = null;
    try {
      _resultsSub = WiFiScan.instance.onScannedResultsAvailable.listen(
        (aps) {
          if (_running) _emitSnapshot(aps);
        },
        onError: (Object error, StackTrace stackTrace) {
          if (!_running) return;
          _setState(
            SourceState.radioOff,
            'WiFi result stream error: ${_brief(error)}',
          );
          _scheduleCycle(_blockedRecheck);
        },
        cancelOnError: false,
      );
    } catch (e) {
      _setState(
        SourceState.radioOff,
        'WiFi result stream unavailable: ${_brief(e)}',
      );
    }
  }

  Future<void> _fetchAndEmit() async {
    if (!_running) return;
    final canGet = await _checkCapabilities(askPermissions: false);
    if (!_running || !canGet) return;

    try {
      final aps = await WiFiScan.instance.getScannedResults();
      if (!_running) return;
      _emitSnapshot(aps);
    } catch (e) {
      if (!_running) return;
      _setState(
        SourceState.radioOff,
        'WiFi results fetch failed: ${_brief(e)}',
      );
    }
  }

  void _emitSnapshot(List<WiFiAccessPoint> aps) {
    if (!_running) return;

    // Do not let a stray/empty listener push overwrite a blocked state; the
    // next capability check owns recovery.
    if (_lastState == SourceState.noPermission ||
        _lastState == SourceState.radioOff) {
      return;
    }

    final now = DateTime.now();
    final events = <SignalEvent>[];
    for (final ap in aps) {
      final bssid = ap.bssid.trim();
      if (bssid.isEmpty) continue;
      events.add(
        SignalEvent(
          source: source,
          idHash: _stableIdHash(bssid),
          rssi: ap.level,
          bandOrChannel: ap.frequency > 0 ? ap.frequency : null,
          timestamp: now,
        ),
      );
    }

    final fingerprint = _fingerprint(events);
    final lastEmitAt = _lastEmitAt;
    final duplicate = events.isNotEmpty &&
        fingerprint == _lastFingerprint &&
        lastEmitAt != null &&
        now.difference(lastEmitAt) < _duplicateWindow;

    if (events.isNotEmpty && !duplicate) {
      for (final event in events) {
        _events.add(event);
      }
      _lastEmitAt = now;
      _lastFingerprint = fingerprint;
    }

    _setState(SourceState.ready, '${events.length} APs');
  }

  // ---------------------------------------------------------------------------
  // Helpers
  // ---------------------------------------------------------------------------

  void _setState(SourceState state, String? detail) {
    if (_lastState == state && _lastDetail == detail) return;
    _lastState = state;
    _lastDetail = detail;
    _onState?.call(state, detail: detail);
  }

  static String _brief(Object error) {
    final text = error is PlatformException
        ? '${error.code}: ${error.message ?? ''}'
        : error.toString();
    final oneLine = text.replaceAll(RegExp(r'\s+'), ' ').trim();
    return oneLine.length <= 80 ? oneLine : '${oneLine.substring(0, 77)}...';
  }

  /// Deterministic 32-bit FNV-1a; also used for fingerprinting snapshots.
  static int _fnv1a(String value) {
    var hash = 0x811c9dc5;
    for (final unit in value.codeUnits) {
      hash ^= unit;
      hash = (hash * 0x01000193) & 0xFFFFFFFF;
    }
    return hash;
  }

  /// Stable per-AP id derived from the BSSID only (SSID may be hidden/empty).
  static int _stableIdHash(String bssid) =>
      _fnv1a(bssid.toLowerCase()) & 0x7FFFFFFF;

  /// Order-independent fingerprint of a snapshot (identity + level + band).
  static int _fingerprint(List<SignalEvent> events) {
    if (events.isEmpty) return 0;
    final parts = <String>[
      for (final e in events) '${e.idHash}:${e.rssi}:${e.bandOrChannel}',
    ]..sort();
    return _fnv1a(parts.join('|'));
  }
}

class _Issue {
  const _Issue(this.state, this.detail);
  const _Issue.ok()
      : state = null,
        detail = null;

  final SourceState? state;
  final String? detail;

  bool get isBlocked => state != null;
}
