// UI shell: four source toggles (off initially), volume + per-source gain
// sliders, big Start/Stop engine button, read-only derived-pulse readout, and
// the per-source status panel with top-N device rows (manual ignore taps).
// Below Status: SOUND DESIGN (per-source collapsed dropdowns, persisted).
// All test/experiment controls live in ONE collapsed-by-default
// "Experiments / debug" section at the bottom.
// NO tempo slider/control: rhythm is derived internally from scan rates by
// Aggregator/Mapper, never driven by the user.

import 'package:flutter/foundation.dart' show kDebugMode;
import 'package:flutter/material.dart';

import '../app_state.dart';
import '../core/signal_event.dart';
import 'sound_design_section.dart';
import 'status_panel.dart';
import 'theme.dart';

class HomeScreen extends StatelessWidget {
  const HomeScreen({super.key, required this.state});

  final AppState state;

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('son-net')),
      body: AnimatedBuilder(
        animation: state,
        builder: (context, _) {
          final theme = Theme.of(context);
          final palette = SonNetPalette.of(context);
          final running = state.engineRunning;
          final pulse = state.derivedPulseBpm;
          final pulseText = pulse > 0 ? '${pulse.toStringAsFixed(1)} BPM' : '—';
          // Keep the last cards scrollable above the Android system navigation
          // bar.
          final bottomInset = MediaQuery.viewPaddingOf(context).bottom;
          return ListView(
            padding: EdgeInsets.fromLTRB(16, 8, 16, bottomInset + 24),
            children: [
              Text('Sources', style: theme.textTheme.titleMedium),
              const SizedBox(height: 8),
              Card(
                child: Column(
                  children: [
                    for (final source in SourceId.values)
                      _ToggleRow(
                        title: source == SourceId.ble && state.syntheticBle
                            ? '${source.label} — SYNTHETIC'
                            : source.label,
                        semanticLabel: source.label,
                        value: state.isEnabled(source),
                        onChanged: (on) => state.setSourceEnabled(source, on),
                      ),
                  ],
                ),
              ),
              const SizedBox(height: 16),
              Text('Sound', style: theme.textTheme.titleMedium),
              const SizedBox(height: 8),
              Card(
                child: Padding(
                  padding: const EdgeInsets.fromLTRB(16, 8, 16, 16),
                  child: Column(
                    children: [
                      Row(
                        children: [
                          const Expanded(child: Text('Volume')),
                          Text('${(state.volume * 100).round()}%'),
                        ],
                      ),
                      Slider(
                        value: state.volume.clamp(0, 1),
                        min: 0,
                        max: 1,
                        divisions: 100,
                        label: '${(state.volume * 100).round()}%',
                        onChanged: state.setVolume,
                      ),
                      const Divider(height: 16),
                      for (final source in SourceId.values)
                        Row(
                          children: [
                            SizedBox(width: 86, child: Text(source.label)),
                            Expanded(
                              child: Slider(
                                value: state.sourceGain(source),
                                min: 0,
                                max: AppState.maxSourceGain,
                                divisions: 30,
                                label:
                                    '${(state.sourceGain(source) * 100).round()}%',
                                onChanged: (v) => state.setSourceGain(source, v),
                              ),
                            ),
                            SizedBox(
                              width: 44,
                              child: Text(
                                '${(state.sourceGain(source) * 100).round()}%',
                                textAlign: TextAlign.right,
                              ),
                            ),
                          ],
                        ),
                      const Divider(height: 16),
                      Row(
                        children: [
                          const Expanded(
                            child: Text('Pulse (derived from scan rate)'),
                          ),
                          Text(pulseText),
                        ],
                      ),
                    ],
                  ),
                ),
              ),
              const SizedBox(height: 16),
              SizedBox(
                height: 56,
                child: FilledButton.icon(
                  onPressed: state.engineBusy ? null : state.toggleEngine,
                  icon: Icon(running ? Icons.stop : Icons.play_arrow),
                  label: Text(
                    running ? 'Stop engine' : 'Start engine',
                    style: theme.textTheme.titleMedium,
                  ),
                ),
              ),
              const SizedBox(height: 24),
              Text('Status', style: theme.textTheme.titleMedium),
              const SizedBox(height: 8),
              StatusPanel(
                statuses: state.statuses,
                devices: state.topDevices,
                ignored: state.ignoredDevices,
                onToggleIgnore: state.toggleIgnore,
                wifiPartials: state.wifiPartials,
                now: DateTime.now(),
              ),
              const SizedBox(height: 24),
              // SOUND DESIGN: per-source collapsed dropdowns (persisted; the
              // octave shifters are mapper-side, the rest are Faust native
              // params).
              SoundDesignSection(state: state),
              const SizedBox(height: 24),
              // Test/experiment controls: ONE section, collapsed on every
              // launch (Faust is the only engine).
              // Solid #166534 border (palette.borderStrong) instead of a
              // dashed border: keeps the ExpansionTile ripple/clipping intact
              // without a CustomPaint wrapper.
              Card(
                clipBehavior: Clip.antiAlias,
                color: palette.panelAlt,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(palette.cardRadius),
                  side: BorderSide(color: palette.borderStrong, width: 1.2),
                ),
                child: ExpansionTile(
                  initiallyExpanded: false,
                  tilePadding: const EdgeInsets.symmetric(horizontal: 16),
                  childrenPadding: const EdgeInsets.fromLTRB(16, 0, 16, 16),
                  expandedCrossAxisAlignment: CrossAxisAlignment.start,
                  title: Text(
                    'Experiments / debug',
                    style: theme.textTheme.titleSmall,
                  ),
                  subtitle: const Text(
                    'Theme, synthetic BLE, audition timbres',
                  ),
                  children: [
                    Text('THEME', style: theme.textTheme.titleSmall),
                    const SizedBox(height: 8),
                    SegmentedButton<AppThemeChoice>(
                      segments: const [
                        ButtonSegment(
                          value: AppThemeChoice.emerald,
                          label: Text('Emerald (dark)'),
                        ),
                        ButtonSegment(
                          value: AppThemeChoice.nord,
                          label: Text('Nord (light)'),
                        ),
                      ],
                      selected: {state.themeChoice},
                      onSelectionChanged: (selection) {
                        if (selection.isNotEmpty) {
                          state.setThemeChoice(selection.first);
                        }
                      },
                    ),
                    const SizedBox(height: 6),
                    Text(
                      state.themeChoice == AppThemeChoice.emerald
                          ? 'Selected: Emerald CRT (dark) — default; persisted '
                              'across launches.'
                          : 'Selected: Nord (light) — alternate palette '
                              '(persisted).',
                    ),
                    if (kDebugMode && state.syntheticBleAvailable) ...[
                      const SizedBox(height: 8),
                      const Divider(height: 16),
                      _ToggleRow(
                        title: 'SYNTHETIC BLE (debug only)',
                        subtitle: 'Fake advertiser injector — no radio, no BLE '
                            'permission. Proves the pipeline only, not the BLE '
                            'radio.',
                        semanticLabel: 'SYNTHETIC BLE',
                        horizontalPadding: 0,
                        value: state.syntheticBle,
                        onChanged: state.setSyntheticBle,
                      ),
                    ],
                    if (kDebugMode) ...[
                      const SizedBox(height: 8),
                      const Divider(height: 16),
                      Text(
                        'AUDITION TIMBRES (debug only)',
                        style: theme.textTheme.titleSmall,
                      ),
                      const SizedBox(height: 4),
                      Text(
                        state.auditionBus != null
                            ? 'Playing: ${state.auditionBus} @ '
                                '${state.auditionPitchHz?.toStringAsFixed(0) ?? '?'}'
                                ' Hz, velocity 0.9'
                            : (state.auditioning
                                ? 'Audition sequence running…'
                                : (running
                                    ? 'Faust audition: bar 220 / 440 / 880 Hz, Classic FM 330 Hz, then membrane 98 / 196 Hz.'
                                    : 'Start the engine first. Audition plays '
                                        'the engine instruments ~0.9 s apart.')),
                      ),
                      const SizedBox(height: 8),
                      Align(
                        alignment: Alignment.centerLeft,
                        child: FilledButton.tonal(
                          onPressed: (running && !state.auditioning)
                              ? state.auditionTimbres
                              : null,
                          child: Text(
                            state.auditioning
                                ? 'Auditioning…'
                                : 'Audition timbres',
                          ),
                        ),
                      ),
                    ],
                  ],
                ),
              ),
            ],
          );
        },
      ),
    );
  }
}

/// Custom toggle row replacing Material SwitchListTile: title (+ optional
/// subtitle) left, fixed-size [TerminalCheckbox] right. Whole row is tappable.
/// Row min height is fixed at 56dp, so toggling never reflows the list.
class _ToggleRow extends StatelessWidget {
  const _ToggleRow({
    required this.title,
    required this.semanticLabel,
    required this.value,
    required this.onChanged,
    this.subtitle,
    this.horizontalPadding = 16,
  });

  final String title;
  final String? subtitle;
  final String semanticLabel;
  final bool value;
  final ValueChanged<bool> onChanged;
  final double horizontalPadding;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final titleStyle = theme.textTheme.bodyLarge?.copyWith(
      color: palette.heading,
      fontWeight: FontWeight.w600,
    );
    final subtitleStyle = theme.textTheme.bodySmall?.copyWith(
      color: palette.muted,
    );
    return InkWell(
      onTap: () => onChanged(!value),
      child: ConstrainedBox(
        constraints: const BoxConstraints(minHeight: 56),
        child: Padding(
          padding: EdgeInsets.symmetric(
            horizontal: horizontalPadding,
            vertical: 4,
          ),
          child: Row(
            children: [
              Expanded(
                child: Column(
                  crossAxisAlignment: CrossAxisAlignment.start,
                  mainAxisSize: MainAxisSize.min,
                  children: [
                    Text(title, style: titleStyle),
                    if (subtitle != null) Text(subtitle!, style: subtitleStyle),
                  ],
                ),
              ),
              const SizedBox(width: 12),
              TerminalCheckbox(
                value: value,
                onChanged: onChanged,
                semanticLabel: semanticLabel,
              ),
            ],
          ),
        ),
      ),
    );
  }
}
