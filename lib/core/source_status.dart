
/// Status-panel state for one source (PLAN.md §2 / T0 acceptance).
enum SourceState { off, noPermission, radioOff, ready, scanning, throttled }

extension SourceStateLabel on SourceState {
  /// Stable lowercase key used in `SonNetScan` logcat lines and status chips.
  String get wireName => switch (this) {
    SourceState.off => 'off',
    SourceState.noPermission => 'no-permission',
    SourceState.radioOff => 'radio-off',
    SourceState.ready => 'ready',
    SourceState.scanning => 'scanning',
    SourceState.throttled => 'throttled',
  };
}

/// Immutable snapshot of one source's status row (the proof surface, PLAN.md §5).
class SourceStatus {
  const SourceStatus({
    required this.state,
    this.eventsPerSec = 0,
    this.uniqueCount = 0,
    this.lastSeenAge,
    this.detail,
  });

  final SourceState state;
  final double eventsPerSec;
  final int uniqueCount;

  /// Age of the most recent event; null when nothing has been seen yet.
  final Duration? lastSeenAge;

  /// Optional short reason/annotation shown beside the state (e.g. "stub",
  /// "WiFi scan throttled", "location services off").
  final String? detail;

  static const SourceStatus off = SourceStatus(state: SourceState.off);

  SourceStatus copyWith({
    SourceState? state,
    double? eventsPerSec,
    int? uniqueCount,
    Duration? lastSeenAge,
    bool clearLastSeenAge = false,
    String? detail,
    bool clearDetail = false,
  }) {
    return SourceStatus(
      state: state ?? this.state,
      eventsPerSec: eventsPerSec ?? this.eventsPerSec,
      uniqueCount: uniqueCount ?? this.uniqueCount,
      lastSeenAge: clearLastSeenAge ? null : (lastSeenAge ?? this.lastSeenAge),
      detail: clearDetail ? null : (detail ?? this.detail),
    );
  }
}
