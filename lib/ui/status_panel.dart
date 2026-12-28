// Status panel: one SourceStatusRow per source, driven by the status map and
// the per-source nearest-device lists (top-N from Aggregator). While the WiFi
// spectrum panel is visible (wifiPartials non-empty) it IS the WiFi detail
// view: the redundant WiFi top-N device subrows are suppressed and the panel
// rows carry the per-AP ignore taps instead.

import 'package:flutter/material.dart';

import '../core/aggregator.dart';
import '../core/signal_event.dart';
import '../core/sound_engine.dart';
import '../core/source_status.dart';
import 'source_status_row.dart';
import 'wifi_spectrum_panel.dart';

class StatusPanel extends StatelessWidget {
  const StatusPanel({
    super.key,
    required this.statuses,
    this.devices = const <SourceId, List<DeviceTrack>>{},
    this.now,
    this.ignored = const <SourceId, Set<int>>{},
    this.onToggleIgnore,
    this.wifiPartials = const <PartialSpec>[],
  });

  final Map<SourceId, SourceStatus> statuses;
  final Map<SourceId, List<DeviceTrack>> devices;
  final DateTime? now;
  final Map<SourceId, Set<int>> ignored;
  final void Function(SourceId source, int idHash)? onToggleIgnore;

  /// Same WiFi additive partial targets AppState pushes to the engine; shown
  /// read-only under the WiFi row while non-empty.
  final List<PartialSpec> wifiPartials;

  @override
  Widget build(BuildContext context) {
    final at = now ?? DateTime.now();
    return Column(
      children: [
        for (final source in SourceId.values) ...[
          _buildRow(source, at),
          if (source != SourceId.values.last) const SizedBox(height: 8),
        ],
      ],
    );
  }

  Widget _buildRow(SourceId source, DateTime at) {
    final sourceDevices = devices[source] ?? const <DeviceTrack>[];
    final sourceIgnored = ignored[source] ?? const <int>{};
    final wifiPanelVisible = source == SourceId.wifi && wifiPartials.isNotEmpty;
    // Ignored WiFi tracks survive in AppState's merged top-device list even
    // though the Aggregator/partials exclude them; keep them visible in the
    // spectrum panel so manual ignore can be undone while the panel shows.
    final wifiIgnoredTracks = source == SourceId.wifi
        ? sourceDevices
            .where((d) => sourceIgnored.contains(d.idHash))
            .toList(growable: false)
        : const <DeviceTrack>[];

    return SourceStatusRow(
      source: source,
      status: statuses[source] ?? SourceStatus.off,
      devices: wifiPanelVisible ? const <DeviceTrack>[] : sourceDevices,
      now: at,
      ignoredIds: sourceIgnored,
      onToggleIgnore: onToggleIgnore,
      footer: wifiPanelVisible
          ? WifiSpectrumPanel(
              partials: wifiPartials,
              ignoredDevices: wifiIgnoredTracks,
              ignoredIds: sourceIgnored,
              onToggleIgnore: onToggleIgnore == null
                  ? null
                  : (idHash) => onToggleIgnore!(SourceId.wifi, idHash),
            )
          : null,
    );
  }
}
