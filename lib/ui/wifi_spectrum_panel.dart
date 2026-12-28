// WiFi spectrum panel: nested panel under the WiFi status row.
// Shows the SAME PartialSpec targets AppState pushes to the engines each tick
// (freqHz, gain, rssiDbm, harmonic multiple from Mapper.partialTargets — no
// second mapping is computed here). While this panel is visible it is the
// WiFi detail view (StatusPanel suppresses the WiFi top-N device rows).
// Tapping a row toggles manual ignore for that AP hash (slotKey == idHash);
// ignored APs stay visible here dimmed/struck-through so they can be
// un-ignored. Capped at 32 active rows; the row list is height-capped
// (maxHeight) in its own vertical scroll view so 32 rows never overflow the
// outer ListView; hidden when no partials are present.

import 'package:flutter/material.dart';

import '../core/aggregator.dart';
import '../core/mapper.dart';
import '../core/sound_engine.dart';
import 'theme.dart';

class WifiSpectrumPanel extends StatelessWidget {
  const WifiSpectrumPanel({
    super.key,
    required this.partials,
    this.ignoredDevices = const <DeviceTrack>[],
    this.ignoredIds = const <int>{},
    this.onToggleIgnore,
  });

  final List<PartialSpec> partials;

  /// Ignored WiFi device tracks (hashed id + last RSSI/frequency) kept visible
  /// as dimmed rows so manual ignore can be undone while the panel shows.
  final List<DeviceTrack> ignoredDevices;

  /// Hashed ids currently ignored for WiFi.
  final Set<int> ignoredIds;

  /// Called with the AP's hashed id (`PartialSpec.slotKey`) on row tap.
  final void Function(int idHash)? onToggleIgnore;

  static const int maxRows = 32;
  static const double maxRowsViewportHeight = 300;

  @override
  Widget build(BuildContext context) {
    if (partials.isEmpty) return const SizedBox.shrink();
    final palette = SonNetPalette.of(context);
    final theme = Theme.of(context);
    final rows = partials
        .where((s) => !ignoredIds.contains(s.slotKey))
        .toList()
      ..sort((a, b) => a.freqHz.compareTo(b.freqHz));
    final capped = rows.length > maxRows ? rows.sublist(0, maxRows) : rows;
    final maxGain = capped.fold<double>(
      0,
      (m, s) => s.gain > m ? s.gain : m,
    );
    final ignored = ignoredDevices
        .where((d) => d.bandOrChannel != null && d.bandOrChannel! > 0)
        .toList()
      ..sort((a, b) => a.bandOrChannel!.compareTo(b.bandOrChannel!));

    return Container(
      margin: const EdgeInsets.only(top: 8),
      padding: const EdgeInsets.fromLTRB(10, 8, 10, 8),
      decoration: BoxDecoration(
        color: palette.panel,
        border: Border.all(color: palette.borderStrong, width: 1),
        borderRadius: BorderRadius.circular(palette.controlRadius),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Row(
            children: [
              Flexible(
                child: Text(
                  'WIFI SPECTRUM',
                  maxLines: 1,
                  softWrap: false,
                  overflow: TextOverflow.ellipsis,
                  style: theme.textTheme.labelSmall?.copyWith(
                    color: palette.accentSecondary,
                    fontWeight: FontWeight.w700,
                    letterSpacing: 1.2,
                  ),
                ),
              ),
              const Spacer(),
              Text(
                '${capped.length} partials',
                style: theme.textTheme.labelSmall?.copyWith(
                  color: palette.muted,
                ),
              ),
            ],
          ),
          const SizedBox(height: 6),
          ConstrainedBox(
            constraints: const BoxConstraints(maxHeight: maxRowsViewportHeight),
            child: SingleChildScrollView(
              primary: false,
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.stretch,
                children: [
                  for (var i = 0; i < capped.length; i++)
                    _SpectrumRow(
                      key: ValueKey('wifi-partial-${capped[i].slotKey}'),
                      label: _freqLabel(capped[i]),
                      dbmText: capped[i].rssiDbm != null
                          ? '${capped[i].rssiDbm!.round()} dBm'
                          : '- dBm',
                      bar: _GainBar(
                        fraction:
                            maxGain > 0 ? capped[i].gain / maxGain : 0,
                        color: i.isEven
                            ? palette.spectrumBarA
                            : palette.spectrumBarB,
                        track: palette.panelAlt,
                        outline: palette.border,
                      ),
                      onTap: onToggleIgnore == null
                          ? null
                          : () => onToggleIgnore!(capped[i].slotKey),
                    ),
                  for (final d in ignored)
                    _SpectrumRow(
                      key: ValueKey('wifi-ignored-${d.idHash}'),
                      label: _ignoredFreqLabel(d),
                      dbmText: '${d.rssiEma.round()} dBm',
                      ignored: true,
                      onTap: onToggleIgnore == null
                          ? null
                          : () => onToggleIgnore!(d.idHash),
                    ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }

  static String _freqLabel(PartialSpec s) =>
      '${s.freqHz.toStringAsFixed(1)} Hz ×${s.harmonic}';

  /// Ignored APs have no active PartialSpec (the Aggregator drops them); show
  /// the literal band mapping (MHz × [Mapper.partialMHzToHz]) from the last
  /// tracked device instead.
  static String _ignoredFreqLabel(DeviceTrack d) =>
      '${(d.bandOrChannel! * Mapper.partialMHzToHz).toStringAsFixed(1)} Hz';
}

/// One spectrum line: the frequency label is the shrinkable cell (ellipsis
/// only at very narrow widths), the level bar / ignored tag takes the
/// remaining space, and the dBm column is fixed on the right. Tapping toggles
/// manual ignore for the AP hash.
class _SpectrumRow extends StatelessWidget {
  const _SpectrumRow({
    super.key,
    required this.label,
    required this.dbmText,
    this.bar,
    this.ignored = false,
    this.onTap,
  });

  final String label;
  final String dbmText;
  final Widget? bar;
  final bool ignored;
  final VoidCallback? onTap;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final dim = palette.muted.withValues(alpha: 0.6);
    final labelStyle = theme.textTheme.bodySmall?.copyWith(
      color: ignored ? dim : palette.text,
      fontWeight: ignored ? FontWeight.w400 : FontWeight.w600,
      fontFeatures: const [FontFeature.tabularFigures()],
      decoration: ignored ? TextDecoration.lineThrough : null,
    );
    final dbmStyle = theme.textTheme.bodySmall?.copyWith(
      color: ignored ? dim : palette.muted,
      fontFeatures: const [FontFeature.tabularFigures()],
      decoration: ignored ? TextDecoration.lineThrough : null,
    );
    final middle = bar ??
        Padding(
          padding: const EdgeInsets.symmetric(horizontal: 8),
          child: Text(
            'ignored',
            maxLines: 1,
            softWrap: false,
            overflow: TextOverflow.ellipsis,
            style: theme.textTheme.bodySmall?.copyWith(
              color: dim,
              fontStyle: FontStyle.italic,
            ),
          ),
        );

    return InkWell(
      onTap: onTap,
      borderRadius: BorderRadius.circular(palette.controlRadius),
      child: Padding(
        padding: const EdgeInsets.symmetric(vertical: 3),
        child: Row(
          children: [
            Expanded(
              child: Text(
                label,
                maxLines: 1,
                softWrap: false,
                overflow: TextOverflow.ellipsis,
                style: labelStyle,
              ),
            ),
            Expanded(child: middle),
            SizedBox(
              width: 62,
              child: Text(
                dbmText,
                maxLines: 1,
                softWrap: false,
                overflow: TextOverflow.ellipsis,
                textAlign: TextAlign.right,
                style: dbmStyle,
              ),
            ),
          ],
        ),
      ),
    );
  }
}

class _GainBar extends StatelessWidget {
  const _GainBar({
    required this.fraction,
    required this.color,
    required this.track,
    required this.outline,
  });

  final double fraction;
  final Color color;
  final Color track;
  final Color outline;

  @override
  Widget build(BuildContext context) {
    final f = fraction.clamp(0.0, 1.0).toDouble();
    return Container(
      height: 7,
      margin: const EdgeInsets.symmetric(horizontal: 8),
      decoration: BoxDecoration(
        color: track,
        border: Border.all(color: outline, width: 0.8),
      ),
      child: Align(
        alignment: Alignment.centerLeft,
        child: FractionallySizedBox(
          widthFactor: f,
          child: Container(color: color),
        ),
      ),
    );
  }
}
