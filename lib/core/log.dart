// Tagged, throttled logcat lines for agents' proof surface (PLAN.md §4/§5).
// Every emitted line starts with a literal tag (`SonNetScan ` or
// `SonNetEngine `) so `adb logcat | grep SonNetScan` works directly.
// Rate limit: at most one line per (tag, key) per [minInterval].

import 'package:flutter/foundation.dart';

class SonNetLog {
  SonNetLog({this.minInterval = const Duration(seconds: 1)});

  final Duration minInterval;
  final Map<String, DateTime> _lastEmitted = {};

  void _emit(String tag, String key, String message, {bool force = false}) {
    // Security review: never emit tagged logs in release builds.
    if (kReleaseMode) return;
    final now = DateTime.now();
    final k = '$tag|$key';
    final last = _lastEmitted[k];
    if (!force && last != null && now.difference(last) < minInterval) {
      return;
    }
    _lastEmitted[k] = now;
    debugPrint('$tag $message');
  }

  /// `SonNetScan <key> ...`
  void scan(String message, {required String key, bool force = false}) =>
      _emit('SonNetScan', key, message, force: force);

  /// `SonNetEngine <key> ...`
  void engine(String message, {required String key, bool force = false}) =>
      _emit('SonNetEngine', key, message, force: force);
}
