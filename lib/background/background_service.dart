// Phase 1.5: Dart side of the Android foreground service that keeps the
// Flutter process alive while the screen is locked (SonNetService.kt).
// The service only owns the ongoing notification + partial wake lock;
// scanners and the sound engine stay in this process. Every failure is logged
// as `SonNetBackground error=...` and swallowed so the engine keeps running in
// plain foreground mode (never crashes the app).

import 'dart:async';
import 'dart:io' show Platform;

import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';
import 'package:permission_handler/permission_handler.dart';

import '../permissions/source_permissions.dart';

class BackgroundService {
  BackgroundService._();

  static final BackgroundService instance = BackgroundService._();
  static const MethodChannel _channel = MethodChannel('sonnet/background');

  bool _active = false;

  /// True after a successful start request until stop() is called.
  bool get active => _active;

  /// Start the keep-alive service (idempotent). Never throws.
  Future<void> start() async {
    if (!Platform.isAndroid) return;
    if (_active) return;
    unawaited(_requestNotificationPermission());
    try {
      final result = await _channel.invokeMethod<Object?>('start');
      final map = result is Map ? result : const <Object?, Object?>{};
      final requested = map['requested'] == true;
      _active = requested;
      debugPrint(
        'SonNetBackground start requested=$requested'
        ' mode=${map['mode'] ?? 'unknown'}'
        '${map['detail'] != null ? ' detail="${_oneLine(map['detail'])}"' : ''}',
      );
    } on MissingPluginException {
      debugPrint('SonNetBackground error=missing-plugin mode=foreground-only');
      _active = false;
    } catch (e) {
      debugPrint(
        'SonNetBackground error=start ${_oneLine(e)} mode=foreground-only',
      );
      _active = false;
    }
  }

  /// Stop the service (idempotent); releases wake lock + notification.
  Future<void> stop() async {
    if (!Platform.isAndroid) return;
    if (!_active) return;
    _active = false;
    try {
      await _channel.invokeMethod<Object?>('stop');
      debugPrint('SonNetBackground stop mode=stopped');
    } on MissingPluginException {
      debugPrint('SonNetBackground error=missing-plugin stop skipped');
    } catch (e) {
      debugPrint('SonNetBackground error=stop ${_oneLine(e)}');
    }
  }

  /// API 33+: ask for POST_NOTIFICATIONS so the ongoing notification is
  /// visible in the shade. Never blocks the service or the engine; denying it
  /// only hides the notification.
  Future<void> _requestNotificationPermission() async {
    try {
      final sdkInt = await SourcePermissions.androidSdkInt();
      if (sdkInt < 33) return;
      final status = await Permission.notification.status;
      if (status.isGranted) return;
      final result = await Permission.notification.request();
      debugPrint(
        'SonNetBackground notificationPermission='
        '${result.isGranted ? 'granted' : 'denied'} (service still runs)',
      );
    } catch (e) {
      debugPrint('SonNetBackground error=notificationPermission ${_oneLine(e)}');
    }
  }

  static String _oneLine(Object? e) =>
      (e?.toString() ?? '').replaceAll('\n', ' ');
}
