// Frozen contract: per-source event aggregation (PLAN.md §2).
// Pure Dart, no plugin imports. T1/T3/T4 feed SignalEvents in; UI and Mapper
// read stats/snapshots out. Extend carefully; keep existing members stable.

import 'signal_event.dart';

/// Live per-device tracker.
class DeviceTrack {
  DeviceTrack({
    required this.source,
    required this.idHash,
    required this.rssi,
    required this.rssiEma,
    required this.firstSeen,
    required this.lastSeen,
    this.bandOrChannel,
    this.deviceClass,
    this.manufacturer,
  });

  final SourceId source;
  final int idHash;
  int rssi;
  double rssiEma;
  final DateTime firstSeen;
  DateTime lastSeen;
  int eventCount = 0;

  /// Instantaneous events/sec EMA for this device (updated in [Aggregator.add]).
  double rateEma = 0;
  int? bandOrChannel;
  int? deviceClass;
  int? manufacturer;
}

/// Per-source summary for the status panel.
class SourceStats {
  const SourceStats({
    required this.source,
    required this.uniqueCount,
    required this.eventsPerSec,
    required this.lastSeenAge,
  });

  final SourceId source;
  final int uniqueCount;
  final double eventsPerSec;

  /// Null until the first event for this source arrives (or after reset).
  final Duration? lastSeenAge;
}

/// Immutable view handed to the Mapper.
class AggregatorSnapshot {
  const AggregatorSnapshot({
    required this.now,
    required this.stats,
    required this.devices,
  });

  final DateTime now;
  final Map<SourceId, SourceStats> stats;
  final List<DeviceTrack> devices;
}

/// Tracks devices per source: lastSeen, RSSI EMA, rate EMA, expiry, and
/// events/sec within a 1-second window.
class Aggregator {
  Aggregator({
    this.deviceExpiry = const Duration(seconds: 10),
    Map<SourceId, Duration>? expiryBySource,
  }) : _expiry = Map.unmodifiable({
          ...defaultExpiryBySource,
          ...?expiryBySource,
        });

  /// Per-source device expiry (integration fix): BLE ads are fast (~10 s),
  /// WiFi snapshots arrive at Android's throttled cadence (32 s requested, up
  /// to 2 min under platform throttle) so 90 s, Classic discovery cycles are
  /// ~12 s so 30 s, cellular polls every 5 s so 30 s.
  static const Map<SourceId, Duration> defaultExpiryBySource = {
    SourceId.ble: Duration(seconds: 10),
    SourceId.wifi: Duration(seconds: 90),
    SourceId.classic: Duration(seconds: 30),
    SourceId.cell: Duration(seconds: 30),
  };

  /// Fallback expiry for sources not present in [_expiry]; kept for API
  /// compatibility with the T0 single-expiry constructor argument.
  final Duration deviceExpiry;

  final Map<SourceId, Duration> _expiry;

  /// Devices not seen for this long drop out of the unique count.
  Duration expiryFor(SourceId source) => _expiry[source] ?? deviceExpiry;

  final Map<SourceId, Map<int, DeviceTrack>> _devices = {
    for (final s in SourceId.values) s: <int, DeviceTrack>{},
  };
  final Map<SourceId, List<DateTime>> _eventTimes = {
    for (final s in SourceId.values) s: <DateTime>[],
  };

  /// Manual per-device ignores keyed by (source, idHash). Session-only.
  /// Ignored events are dropped in [add]; tracks/stats never include them.
  final Map<SourceId, Set<int>> _ignored = {
    for (final s in SourceId.values) s: <int>{},
  };

  /// Whether events for ([source], [idHash]) are currently ignored.
  bool isIgnored(SourceId source, int idHash) =>
      _ignored[source]?.contains(idHash) ?? false;

  /// Set the ignore flag for one device and return the new state. Ignoring a
  /// live device removes its track immediately (and events are dropped in
  /// [add]), so snapshots/stats never include it. The ignore mark itself
  /// survives [reset] (it is cleared explicitly via [clearIgnored]).
  bool setIgnored(SourceId source, int idHash, bool ignored) {
    final set = _ignored[source]!;
    if (ignored) {
      set.add(idHash);
      _devices[source]!.remove(idHash);
    } else {
      set.remove(idHash);
    }
    return ignored;
  }

  /// Flip the ignore flag for one device and return the new state.
  bool toggleIgnore(SourceId source, int idHash) =>
      setIgnored(source, idHash, !isIgnored(source, idHash));

  /// Drop all ignore marks for one source (e.g. its toggle was switched off).
  void clearIgnored(SourceId source) => _ignored[source]!.clear();

  /// Live track for one device (null when untracked or ignored).
  DeviceTrack? deviceFor(SourceId source, int idHash) =>
      _devices[source]![idHash];

  /// Feed one scanner observation.
  void add(SignalEvent event) {
    if (_ignored[event.source]!.contains(event.idHash)) return;
    final now = event.timestamp;
    final tracks = _devices[event.source]!;
    final times = _eventTimes[event.source]!;

    final existing = tracks[event.idHash];
    if (existing == null) {
      tracks[event.idHash] = DeviceTrack(
        source: event.source,
        idHash: event.idHash,
        rssi: event.rssi,
        rssiEma: event.rssi.toDouble(),
        firstSeen: now,
        lastSeen: now,
        bandOrChannel: event.bandOrChannel,
        deviceClass: event.deviceClass,
        manufacturer: event.manufacturer,
      )..eventCount = 1;
    } else {
      final dtMs = now.difference(existing.lastSeen).inMilliseconds;
      if (dtMs > 0) {
        final instantRate = 1000.0 / dtMs;
        existing.rateEma = existing.rateEma == 0
            ? instantRate
            : existing.rateEma * 0.7 + instantRate * 0.3;
      }
      existing.rssi = event.rssi;
      existing.rssiEma = existing.rssiEma * 0.7 + event.rssi * 0.3;
      if (now.isAfter(existing.lastSeen)) existing.lastSeen = now;
      existing.eventCount++;
      existing.bandOrChannel = event.bandOrChannel ?? existing.bandOrChannel;
      existing.deviceClass = event.deviceClass ?? existing.deviceClass;
      existing.manufacturer = event.manufacturer ?? existing.manufacturer;
    }

    times.add(now);
  }

  /// Expire stale devices and prune old event timestamps. Call ~1/sec.
  void tick(DateTime now) {
    for (final source in SourceId.values) {
      final tracks = _devices[source]!;
      final expiry = expiryFor(source);
      tracks.removeWhere(
        (_, t) => now.difference(t.lastSeen) > expiry,
      );
      final cutoff = now.subtract(const Duration(seconds: 5));
      _eventTimes[source]!.removeWhere((t) => t.isBefore(cutoff));
    }
  }

  /// Drop all state for one source (e.g. its toggle was switched off).
  void reset(SourceId source) {
    _devices[source]!.clear();
    _eventTimes[source]!.clear();
  }

  /// Live tracks for a source, nearest (highest RSSI) first.
  List<DeviceTrack> devicesFor(SourceId source) {
    final list = _devices[source]!.values.toList()
      ..sort((a, b) => b.rssi.compareTo(a.rssi));
    return list;
  }

  /// Events/sec over the trailing 1-second window ending at [now].
  double eventsPerSec(SourceId source, DateTime now) {
    final from = now.subtract(const Duration(seconds: 1));
    var count = 0;
    for (final t in _eventTimes[source]!) {
      if (!t.isBefore(from) && !t.isAfter(now)) count++;
    }
    return count.toDouble();
  }

  SourceStats statsFor(SourceId source, DateTime now) {
    final tracks = _devices[source]!.values;
    DateTime? latest;
    for (final t in tracks) {
      if (latest == null || t.lastSeen.isAfter(latest)) latest = t.lastSeen;
    }
    return SourceStats(
      source: source,
      uniqueCount: tracks.length,
      eventsPerSec: eventsPerSec(source, now),
      lastSeenAge: latest == null ? null : now.difference(latest),
    );
  }

  AggregatorSnapshot snapshot(DateTime now) {
    return AggregatorSnapshot(
      now: now,
      stats: {
        for (final s in SourceId.values) s: statsFor(s, now),
      },
      devices: [for (final s in SourceId.values) ..._devices[s]!.values],
    );
  }
}
