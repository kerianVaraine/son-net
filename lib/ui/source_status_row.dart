// Reusable per-source status row (PLAN.md §4 T0/T5 proof surface).
// Driven purely by a SourceId + SourceStatus + nearest live DeviceTracks;
// no per-source copies.

import 'package:flutter/material.dart';

import '../core/aggregator.dart';
import '../core/signal_event.dart';
import '../core/source_status.dart';
import 'theme.dart';

/// Short display id for a device: first 6 hex digits of its idHash. Raw
/// MAC/BSSID/SSID never leave the scanners, so this is all the UI ever shows.
String shortDeviceId(int idHash) {
  final hex = idHash.toRadixString(16).padLeft(8, '0');
  return hex.substring(0, 6);
}

class SourceStatusRow extends StatelessWidget {
  const SourceStatusRow({
    super.key,
    required this.source,
    required this.status,
    this.devices = const <DeviceTrack>[],
    this.now,
    this.ignoredIds = const <int>{},
    this.onToggleIgnore,
    this.footer,
  });

  final SourceId source;
  final SourceStatus status;

  /// Nearest live device tracks (already sorted nearest-first, capped by the
  /// caller to the top-N list).
  final List<DeviceTrack> devices;

  /// Reference time for device ages; defaults to [DateTime.now].
  final DateTime? now;

  /// Hashed ids of manually ignored devices (rendered dimmed/struck-through).
  final Set<int> ignoredIds;

  /// Called when a device row is tapped: toggles manual ignore for that device.
  final void Function(SourceId source, int idHash)? onToggleIgnore;

  /// Optional nested panel under the row content (WiFi spectrum panel).
  final Widget? footer;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final age = status.lastSeenAge;
    final ageText = age == null
        ? '—'
        : age.inSeconds < 1
            ? '${age.inMilliseconds} ms'
            : '${age.inSeconds} s';

    return Container(
      padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 10),
      decoration: BoxDecoration(
        color: palette.panelAlt,
        border: Border.all(color: palette.border, width: 1),
        borderRadius: BorderRadius.circular(palette.cardRadius),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Row(
            children: [
              Expanded(
                child: Text(
                  source.label,
                  style: theme.textTheme.titleSmall,
                ),
              ),
              _StateChip(state: status.state),
            ],
          ),
          const SizedBox(height: 6),
          // `last seen 16 s` is the widest metric; with three equal flex
          // thirds it overflowed by ~5.7dp at 360dp width (monospace bodySmall).
          // Give it a larger share and let the label ellipsize only as a last
          // resort (the value itself never shrinks).
          Row(
            children: [
              Expanded(
                flex: 2,
                child: _Metric(
                  label: 'ev/s',
                  value: status.eventsPerSec.toStringAsFixed(2),
                ),
              ),
              Expanded(
                flex: 2,
                child: _Metric(label: 'unique', value: '${status.uniqueCount}'),
              ),
              Expanded(
                flex: 3,
                child: _Metric(label: 'last seen', value: ageText),
              ),
            ],
          ),
          if (status.detail != null) ...[
            const SizedBox(height: 4),
            Text(
              status.detail!,
              style: theme.textTheme.bodySmall?.copyWith(
                color: palette.muted,
              ),
            ),
          ],
          if (devices.isNotEmpty) ...[
            const SizedBox(height: 6),
            for (final device in devices)
              _DeviceRow(
                source: source,
                device: device,
                now: now ?? DateTime.now(),
                ignored: ignoredIds.contains(device.idHash),
                onTap: onToggleIgnore == null
                    ? null
                    : () => onToggleIgnore!(source, device.idHash),
              ),
            if (status.uniqueCount > devices.length)
              Padding(
                padding: const EdgeInsets.only(top: 2),
                child: Text(
                  '+${status.uniqueCount - devices.length} more',
                  style: theme.textTheme.bodySmall?.copyWith(
                    color: palette.muted,
                  ),
                ),
              ),
          ],
          ?footer,
        ],
      ),
    );
  }
}

/// One compact live-device line: short hash id, RSSI, per-source extra
/// (rate EMA for event sources, frequency for WiFi), last-seen age. Tapping
/// toggles manual ignore; ignored rows render dimmed/struck-through.
class _DeviceRow extends StatelessWidget {
  const _DeviceRow({
    required this.source,
    required this.device,
    required this.now,
    this.ignored = false,
    this.onTap,
  });

  final SourceId source;
  final DeviceTrack device;
  final DateTime now;
  final bool ignored;
  final VoidCallback? onTap;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final muted = theme.textTheme.bodySmall?.copyWith(
      color: palette.muted,
    );
    final value = theme.textTheme.bodySmall?.copyWith(
      fontFeatures: const [FontFeature.tabularFigures()],
      fontWeight: FontWeight.w600,
    );

    String? extra;
    if (source == SourceId.ble || source == SourceId.classic) {
      if (device.rateEma > 0) extra = '${device.rateEma.toStringAsFixed(1)}/s';
    } else if (source == SourceId.wifi && device.bandOrChannel != null) {
      extra = '${device.bandOrChannel} MHz';
    }

    final dimColor = ignored
        ? palette.muted.withValues(alpha: 0.6)
        : null;
    final valueStyle = ignored
        ? value?.copyWith(
            color: dimColor,
            decoration: TextDecoration.lineThrough,
          )
        : value;
    final mutedStyle = ignored
        ? muted?.copyWith(
            color: dimColor,
            decoration: TextDecoration.lineThrough,
          )
        : muted;

    var age = now.difference(device.lastSeen);
    if (age.isNegative) age = Duration.zero;
    final ageText =
        age.inSeconds < 1 ? '${age.inMilliseconds} ms' : '${age.inSeconds} s';

    return InkWell(
      onTap: onTap,
      borderRadius: BorderRadius.circular(palette.controlRadius),
      child: Padding(
        padding: const EdgeInsets.only(top: 2),
        child: Row(
          children: [
            SizedBox(
              width: 66,
              child: Text('#${shortDeviceId(device.idHash)}', style: valueStyle),
            ),
            Expanded(
              child: Text('${device.rssiEma.round()} dBm', style: valueStyle),
            ),
            if (extra != null)
              Padding(
                padding: const EdgeInsets.only(right: 12),
                child: Text(extra, style: mutedStyle),
              ),
            Text(ageText, style: mutedStyle),
            if (ignored)
              Padding(
                padding: const EdgeInsets.only(left: 8),
                child: Text(
                  'ignored',
                  style: muted?.copyWith(
                    color: dimColor,
                    fontStyle: FontStyle.italic,
                  ),
                ),
              ),
          ],
        ),
      ),
    );
  }
}

class _StateChip extends StatelessWidget {
  const _StateChip({required this.state});

  final SourceState state;

  Color _color(SonNetPalette p, ColorScheme scheme) => switch (state) {
        SourceState.off => scheme.outline,
        SourceState.noPermission => p.error,
        SourceState.radioOff => p.warn,
        SourceState.ready => p.accent,
        SourceState.scanning => p.accentSecondary,
        SourceState.throttled => p.warn,
      };

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final color = _color(palette, theme.colorScheme);
    return Container(
      padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 2),
      decoration: BoxDecoration(
        border: Border.all(color: color),
        borderRadius: BorderRadius.circular(palette.chipRadius),
      ),
      child: Text(
        state.wireName,
        style: theme.textTheme.labelSmall?.copyWith(
          color: color,
          fontWeight: FontWeight.w600,
          letterSpacing: 0.4,
        ),
      ),
    );
  }
}

class _Metric extends StatelessWidget {
  const _Metric({required this.label, required this.value});

  final String label;
  final String value;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    return Row(
      mainAxisSize: MainAxisSize.min,
      children: [
        Flexible(
          child: Text(
            '$label ',
            maxLines: 1,
            softWrap: false,
            overflow: TextOverflow.ellipsis,
            style: theme.textTheme.bodySmall?.copyWith(
              color: palette.muted,
            ),
          ),
        ),
        Text(
          value,
          maxLines: 1,
          softWrap: false,
          style: theme.textTheme.bodySmall?.copyWith(
            fontFeatures: const [FontFeature.tabularFigures()],
            fontWeight: FontWeight.w600,
          ),
        ),
      ],
    );
  }
}
