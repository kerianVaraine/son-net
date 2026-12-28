// Runtime permission plumbing shared by all sources (PLAN.md §3 recipe).
// T1/T3/T4 call SourcePermissions.ensure(source) or rely on AppState's toggle.

import 'dart:io' show Platform;

import 'package:device_info_plus/device_info_plus.dart';
import 'package:permission_handler/permission_handler.dart';

import '../core/signal_event.dart';

class SourcePermissions {
  static int? _sdkInt;

  /// Android API level (cached). Returns 0 on non-Android platforms.
  static Future<int> androidSdkInt() async {
    if (!Platform.isAndroid) return 0;
    final cached = _sdkInt;
    if (cached != null) return cached;
    try {
      final info = await DeviceInfoPlugin().androidInfo;
      return _sdkInt = info.version.sdkInt;
    } catch (_) {
      return 0;
    }
  }

  /// Permissions needed for [source] on a device at Android API [sdkInt].
  static List<Permission> requiredFor(SourceId source, int sdkInt) {
    switch (source) {
      case SourceId.ble:
      case SourceId.classic:
        return sdkInt >= 31
            ? [Permission.bluetoothScan, Permission.bluetoothConnect]
            : [Permission.locationWhenInUse];
      case SourceId.wifi:
        // wifi_scan 0.5.0 still requires ACCESS_FINE_LOCATION on API 33+
        // (checked via canStartScan/canGetScannedResults), so request precise
        // location (permission_handler expands locationWhenInUse to FINE +
        // COARSE when both are declared) on every API, plus
        // NEARBY_WIFI_DEVICES on 33+. Single-user dev app; the manifest's
        // neverForLocation flag on NEARBY_WIFI_DEVICES stays as-is.
        return sdkInt >= 33
            ? [Permission.nearbyWifiDevices, Permission.locationWhenInUse]
            : [Permission.locationWhenInUse];
      case SourceId.cell:
        return [Permission.locationWhenInUse];
    }
  }

  /// Ensure all permissions for [source] are granted, prompting the user once
  /// if needed. Returns true only when every required permission is granted.
  static Future<bool> ensure(SourceId source, {bool request = true}) async {
    if (!Platform.isAndroid) return true;
    final sdkInt = await androidSdkInt();
    final perms = requiredFor(source, sdkInt);
    if (perms.isEmpty) return true;

    var allGranted = true;
    final toRequest = <Permission>[];
    for (final p in perms) {
      final status = await p.status;
      if (!status.isGranted) {
        allGranted = false;
        toRequest.add(p);
      }
    }
    if (allGranted) return true;
    if (!request || toRequest.isEmpty) return false;

    final results = await toRequest.request();
    for (final p in perms) {
      final status = results[p] ?? await p.status;
      if (!status.isGranted) return false;
    }
    return true;
  }

  /// Startup pass (owner request 2026-12-29): ask for every source's
  /// permissions up front — during/just after the splash — instead of
  /// waiting until the user flips a source toggle. Sequential per
  /// permission so system dialogs never stack; already-granted and
  /// permanently-denied permissions are skipped (the toggle flow still
  /// surfaces those). Includes POST_NOTIFICATIONS on API 33+ (the
  /// background-service prompt previously only appeared at engine start).
  /// Returns one `name=state` token per distinct permission for logging.
  /// Never throws.
  static Future<List<String>> ensureAllAtStartup() async {
    if (!Platform.isAndroid) return const [];
    try {
      final sdkInt = await androidSdkInt();
      final entries = <(String, Permission)>[];
      final seen = <Permission>{};
      void add(String label, Permission p) {
        if (seen.add(p)) entries.add((label, p));
      }

      for (final source in SourceId.values) {
        for (final p in requiredFor(source, sdkInt)) {
          add(p == Permission.locationWhenInUse
              ? 'location'
              : p == Permission.bluetoothScan
                  ? 'bluetoothScan'
                  : p == Permission.bluetoothConnect
                      ? 'bluetoothConnect'
                      : 'nearbyWifiDevices', p);
        }
      }
      if (sdkInt >= 33) add('notification', Permission.notification);

      final summary = <String>[];
      for (final (label, p) in entries) {
        final before = await p.status;
        if (before.isGranted) {
          summary.add('$label=granted');
          continue;
        }
        if (before.isPermanentlyDenied) {
          summary.add('$label=permanent');
          continue;
        }
        PermissionStatus after;
        try {
          after = await p.request();
        } catch (_) {
          after = await p.status;
        }
        summary.add('$label=${after.isGranted ? 'granted' : 'denied'}');
      }
      return summary;
    } catch (_) {
      return const [];
    }
  }
}
