// SOUND DESIGN section: one collapsed-by-default ExpansionTile per source
// (BLE, WiFi, Classic, Cell) below the Status panel. Purely edits
// AppState.soundSettings via updateSoundSettings (persisted, debounced).
// Octave shifters are mapper-side (pitch/freq targets); the remaining
// per-source parameters are Faust native params.

import 'package:flutter/material.dart';

import '../app_state.dart';
import '../core/signal_event.dart';
import '../core/sound_settings.dart';
import 'theme.dart';

class SoundDesignSection extends StatelessWidget {
  const SoundDesignSection({super.key, required this.state});

  final AppState state;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final s = state.soundSettings;
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text('Sound design', style: theme.textTheme.titleMedium),
        const SizedBox(height: 8),
        Card(
          clipBehavior: Clip.antiAlias,
          child: Column(
            children: [
              _SourceTile(
                key: const PageStorageKey('sound-design-ble'),
                title: 'BLE',
                subtitle: 'oct ${_oct(s.bleOctave)} · '
                    '${_materialName(s.bleMaterial)} · '
                    'bri ${s.bleBrightness.toStringAsFixed(2)} · '
                    'dec ${s.bleDecayScale.toStringAsFixed(2)}× · '
                    '${s.bleOctaves} oct · '
                    'vel ${s.bleVelocityCurve.toStringAsFixed(1)} · '
                    '${s.bleMaxStrikesPerSec.round()}/s ${s.bleVoicing}',
                children: [
                  _OctaveControl(
                    source: SourceId.ble,
                    value: s.bleOctave,
                    onChanged: (v) => _update(
                      s.copyWith(bleOctave: v),
                      source: 'ble',
                      name: 'octave',
                      value: v,
                    ),
                  ),
                  _SectionLabel('VOICING'),
                  SegmentedButton<String>(
                    showSelectedIcon: false,
                    segments: const [
                      ButtonSegment(value: 'strum', label: Text('Strum')),
                      ButtonSegment(value: 'chord', label: Text('Chord')),
                    ],
                    selected: {s.bleVoicing},
                    onSelectionChanged: (sel) {
                      final v = sel.first;
                      _update(
                        s.copyWith(bleVoicing: v),
                        source: 'ble',
                        name: 'voicing',
                        value: v,
                      );
                    },
                  ),
                  _SectionLabel('MATERIAL (Faust only)'),
                  SegmentedButton<int>(
                    showSelectedIcon: false,
                    segments: const [
                      ButtonSegment(value: 0, label: Text('Marimba')),
                      ButtonSegment(value: 1, label: Text('Vibraphone')),
                      ButtonSegment(value: 2, label: Text('Metal')),
                    ],
                    selected: {s.bleMaterial},
                    onSelectionChanged: (sel) {
                      final v = sel.first;
                      _update(
                        s.copyWith(bleMaterial: v),
                        source: 'ble',
                        name: 'material',
                        value: _materialName(v),
                      );
                    },
                  ),
                  _ParamSlider(
                    label: 'Brightness',
                    value: s.bleBrightness,
                    min: 0.0,
                    max: 1.0,
                    divisions: 100,
                    valueText: s.bleBrightness.toStringAsFixed(2),
                    onChanged: (v) => _update(
                      s.copyWith(bleBrightness: v),
                      source: 'ble',
                      name: 'brightness',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Decay scale',
                    value: s.bleDecayScale,
                    min: 0.5,
                    max: 2.0,
                    divisions: 30,
                    valueText: '${s.bleDecayScale.toStringAsFixed(2)}×',
                    onChanged: (v) => _update(
                      s.copyWith(bleDecayScale: v),
                      source: 'ble',
                      name: 'decayScale',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Pitch range',
                    value: s.bleOctaves.toDouble(),
                    min: 1,
                    max: 5,
                    divisions: 4,
                    valueText: '${s.bleOctaves} oct',
                    onChanged: (v) => _update(
                      s.copyWith(bleOctaves: v.round()),
                      source: 'ble',
                      name: 'pitchOctaves',
                      value: v.round(),
                    ),
                  ),
                  _ParamSlider(
                    label: 'Velocity curve',
                    value: s.bleVelocityCurve,
                    min: 0.5,
                    max: 3.0,
                    divisions: 25,
                    valueText: s.bleVelocityCurve.toStringAsFixed(1),
                    onChanged: (v) => _update(
                      s.copyWith(bleVelocityCurve: v),
                      source: 'ble',
                      name: 'velocityCurve',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Max strikes/s',
                    value: s.bleMaxStrikesPerSec,
                    min: 1,
                    max: 16,
                    divisions: 15,
                    valueText: '${s.bleMaxStrikesPerSec.round()}/s',
                    onChanged: (v) => _update(
                      s.copyWith(bleMaxStrikesPerSec: v.roundToDouble()),
                      source: 'ble',
                      name: 'maxStrikesPerSec',
                      value: v.round(),
                    ),
                  ),
                  _Note(
                    'Voicing: Strum (default) queues every live BLE device '
                    'across the beat; Chord strikes all together. Caps: '
                    'max strikes/s, 8/s global, bar pool 8 (strongest first, '
                    'rotating subset when exceeded). Material/brightness/decay '
                    'shape the Faust bar; octave, pitch range and velocity '
                    'curve drive the mapper.',
                  ),
                ],
              ),
              const Divider(height: 1),
              _SourceTile(
                key: const PageStorageKey('sound-design-wifi'),
                title: 'WiFi',
                subtitle: 'oct ${_oct(s.wifiOctave)} · '
                    'smooth ${s.wifiSmoothSeconds.toStringAsFixed(1)} s · '
                    'head ${s.wifiHeadroom.toStringAsFixed(2)} · '
                    'max ${s.wifiMaxPartials} · '
                    'floor ${s.wifiMinRssiDbm.round()} dBm · '
                    'LP ${s.wifiBrightnessHz.round()} Hz · '
                    'curve ${s.wifiGainCurveExponent.toStringAsFixed(1)}',
                children: [
                  _OctaveControl(
                    source: SourceId.wifi,
                    value: s.wifiOctave,
                    onChanged: (v) => _update(
                      s.copyWith(wifiOctave: v),
                      source: 'wifi',
                      name: 'octave',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Smooth tau',
                    value: s.wifiSmoothSeconds,
                    min: 0.1,
                    max: 10.0,
                    divisions: 99,
                    valueText: '${s.wifiSmoothSeconds.toStringAsFixed(1)} s',
                    onChanged: (v) => _update(
                      s.copyWith(wifiSmoothSeconds: v),
                      source: 'wifi',
                      name: 'smoothSeconds',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Headroom',
                    value: s.wifiHeadroom,
                    min: 0.1,
                    max: 1.0,
                    divisions: 90,
                    valueText: s.wifiHeadroom.toStringAsFixed(2),
                    onChanged: (v) => _update(
                      s.copyWith(wifiHeadroom: v),
                      source: 'wifi',
                      name: 'headroom',
                      value: v,
                    ),
                  ),
                  _SectionLabel('MAX PARTIALS'),
                  SegmentedButton<int>(
                    showSelectedIcon: false,
                    segments: const [
                      ButtonSegment(value: 8, label: Text('8')),
                      ButtonSegment(value: 16, label: Text('16')),
                      ButtonSegment(value: 24, label: Text('24')),
                      ButtonSegment(value: 32, label: Text('32')),
                    ],
                    selected: {s.wifiMaxPartials},
                    onSelectionChanged: (sel) {
                      final v = sel.first;
                      _update(
                        s.copyWith(wifiMaxPartials: v),
                        source: 'wifi',
                        name: 'maxPartials',
                        value: v,
                      );
                    },
                  ),
                  _ParamSlider(
                    label: 'Min RSSI floor',
                    value: s.wifiMinRssiDbm,
                    min: -110,
                    max: -50,
                    divisions: 60,
                    valueText: '${s.wifiMinRssiDbm.round()} dBm',
                    onChanged: (v) => _update(
                      s.copyWith(wifiMinRssiDbm: v.roundToDouble()),
                      source: 'wifi',
                      name: 'minRssiDbm',
                      value: v.round(),
                    ),
                  ),
                  _ParamSlider(
                    label: 'Brightness LP',
                    value: s.wifiBrightnessHz,
                    min: 500,
                    max: 20000,
                    divisions: 195,
                    valueText: '${s.wifiBrightnessHz.round()} Hz',
                    onChanged: (v) => _update(
                      s.copyWith(wifiBrightnessHz: v),
                      source: 'wifi',
                      name: 'brightnessHz',
                      value: v.round(),
                    ),
                  ),
                  _ParamSlider(
                    label: 'Gain curve exp',
                    value: s.wifiGainCurveExponent,
                    min: 0.3,
                    max: 3.0,
                    divisions: 27,
                    valueText: s.wifiGainCurveExponent.toStringAsFixed(1),
                    onChanged: (v) => _update(
                      s.copyWith(wifiGainCurveExponent: v),
                      source: 'wifi',
                      name: 'gainCurveExponent',
                      value: v,
                    ),
                  ),
                  _Note(
                    'Smooth tau, headroom and brightness LP shape the Faust '
                    'additive chord; octave (sounding freq, shown in the WiFi '
                    'spectrum panel), max partials, min RSSI floor and gain '
                    'curve exponent drive the mapper.',
                  ),
                ],
              ),
              const Divider(height: 1),
              _SourceTile(
                key: const PageStorageKey('sound-design-classic'),
                title: 'Classic BT',
                subtitle: 'oct ${_oct(s.classicOctave)} · '
                    'LP ${s.classicLpHz.round()} Hz · '
                    'dec ${s.classicDecayScale.toStringAsFixed(2)}× · '
                    'bri ${s.classicBrightness.toStringAsFixed(2)} · '
                    'class pitch ${s.classicDeviceClassPitch ? 'on' : 'off'} · '
                    'vel ${s.classicVelocityCurve.toStringAsFixed(1)} ${s.classicVoicing}',
                children: [
                  _OctaveControl(
                    source: SourceId.classic,
                    value: s.classicOctave,
                    onChanged: (v) => _update(
                      s.copyWith(classicOctave: v),
                      source: 'classic',
                      name: 'octave',
                      value: v,
                    ),
                  ),
                  _SectionLabel('VOICING'),
                  SegmentedButton<String>(
                    showSelectedIcon: false,
                    segments: const [
                      ButtonSegment(value: 'chord', label: Text('Chord')),
                      ButtonSegment(value: 'strum', label: Text('Strum')),
                    ],
                    selected: {s.classicVoicing},
                    onSelectionChanged: (sel) {
                      final v = sel.first;
                      _update(
                        s.copyWith(classicVoicing: v),
                        source: 'classic',
                        name: 'voicing',
                        value: v,
                      );
                    },
                  ),
                  _ParamSlider(
                    label: 'LP cutoff',
                    value: s.classicLpHz,
                    min: 200,
                    max: 5000,
                    divisions: 96,
                    valueText: '${s.classicLpHz.round()} Hz',
                    onChanged: (v) => _update(
                      s.copyWith(classicLpHz: v),
                      source: 'classic',
                      name: 'lpHz',
                      value: v.round(),
                    ),
                  ),
                  _ParamSlider(
                    label: 'Decay scale',
                    value: s.classicDecayScale,
                    min: 0.5,
                    max: 2.0,
                    divisions: 30,
                    valueText: '${s.classicDecayScale.toStringAsFixed(2)}×',
                    onChanged: (v) => _update(
                      s.copyWith(classicDecayScale: v),
                      source: 'classic',
                      name: 'decayScale',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Brightness',
                    value: s.classicBrightness,
                    min: 0.0,
                    max: 1.0,
                    divisions: 100,
                    valueText: s.classicBrightness.toStringAsFixed(2),
                    onChanged: (v) => _update(
                      s.copyWith(classicBrightness: v),
                      source: 'classic',
                      name: 'brightness',
                      value: v,
                    ),
                  ),
                  _ParamToggle(
                    label: 'Device-class pitch',
                    hint: 'Classic pitch bucket from Bluetooth device class '
                        '(default off = RSSI)',
                    value: s.classicDeviceClassPitch,
                    semanticLabel: 'Classic device-class pitch',
                    onChanged: (v) => _update(
                      s.copyWith(classicDeviceClassPitch: v),
                      source: 'classic',
                      name: 'deviceClassPitch',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Velocity curve',
                    value: s.classicVelocityCurve,
                    min: 0.5,
                    max: 3.0,
                    divisions: 25,
                    valueText: s.classicVelocityCurve.toStringAsFixed(1),
                    onChanged: (v) => _update(
                      s.copyWith(classicVelocityCurve: v),
                      source: 'classic',
                      name: 'velocityCurve',
                      value: v,
                    ),
                  ),
                  _Note(
                    'Voicing: Chord (default) strikes every live Classic '
                    'device together (pool cap 4, strongest 4 rotated across '
                    'cycles); Strum queues them RSSI-desc one per ~100 ms. '
                    'Each device uses its own RSSI pitch/velocity; the '
                    'aggregate scan rate still sets the cycle interval. '
                    'Interim sound: FM bell from the BLE lab index-high '
                    'example (ratio 3.5, modDecay 0.35 fixed). Brightness = '
                    'FM index 0..1 (default 0.90 = high), LP cutoff = FM post '
                    'lowpass (outLP), decay scale = T60.',
                  ),
                ],
              ),
              const Divider(height: 1),
              _SourceTile(
                key: const PageStorageKey('sound-design-cell'),
                title: 'Cellular',
                subtitle: 'oct ${_oct(s.cellOctave)} · '
                    'instrument ${s.cellInstrument} · '
                    'dec ${s.cellDecayScale.toStringAsFixed(2)}× · '
                    'bri ${s.cellBrightness.toStringAsFixed(2)}'
                    '${s.cellInstrument == 'pulsar' ? ' · exc ${s.cellPulsarExciter} ${_exciterName(s.cellPulsarExciter)}' : ''}',
                children: [
                  _OctaveControl(
                    source: SourceId.cell,
                    value: s.cellOctave,
                    onChanged: (v) => _update(
                      s.copyWith(cellOctave: v),
                      source: 'cell',
                      name: 'octave',
                      value: v,
                    ),
                  ),
                  _SectionLabel('INSTRUMENT'),
                  SegmentedButton<String>(
                    showSelectedIcon: false,
                    segments: const [
                      ButtonSegment(value: 'membrane', label: Text('Membrane')),
                      ButtonSegment(
                        value: 'pulsar',
                        label: Text('Pulsar exc-c'),
                      ),
                    ],
                    selected: {s.cellInstrument},
                    onSelectionChanged: (sel) {
                      if (sel.isNotEmpty) {
                        _update(
                          s.copyWith(cellInstrument: sel.first),
                          source: 'cell',
                          name: 'cellInstrument',
                          value: sel.first,
                        );
                      }
                    },
                  ),
                  _SectionLabel('PULSAR'),
                  Builder(builder: (context) {
                    final pulsarOn = s.cellInstrument == 'pulsar';
                    return Opacity(
                      opacity: pulsarOn ? 1.0 : 0.45,
                      child: IgnorePointer(
                        ignoring: !pulsarOn,
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            _SectionLabel('EXCITER'),
                            SegmentedButton<int>(
                              showSelectedIcon: false,
                              segments: const [
                                ButtonSegment(
                                  value: 0,
                                  label: Text(
                                    'Wide pulse',
                                    style: TextStyle(fontSize: 11),
                                  ),
                                ),
                                ButtonSegment(
                                  value: 1,
                                  label: Text(
                                    'Granular',
                                    style: TextStyle(fontSize: 11),
                                  ),
                                ),
                                ButtonSegment(
                                  value: 2,
                                  label: Text(
                                    'Near-additive',
                                    style: TextStyle(fontSize: 11),
                                  ),
                                ),
                              ],
                              selected: {s.cellPulsarExciter},
                              onSelectionChanged: (sel) {
                                final v = sel.first;
                                _update(
                                  s.copyWith(cellPulsarExciter: v),
                                  source: 'cell',
                                  name: 'pulsarExciter',
                                  value: v,
                                );
                              },
                            ),
                            _ParamSlider(
                              label: 'Q (formant resonance)',
                              value: s.cellPulsarQ,
                              min: 1.0,
                              max: 40.0,
                              divisions: 78,
                              valueText: s.cellPulsarQ.toStringAsFixed(1),
                              onChanged: (v) => _update(
                                s.copyWith(cellPulsarQ: v),
                                source: 'cell',
                                name: 'pulsarQ',
                                value: v,
                              ),
                            ),
                            _ParamSlider(
                              label: 'noiseMix (breath; high = static/hiss)',
                              value: s.cellPulsarNoiseMix,
                              min: 0.0,
                              max: 1.0,
                              divisions: 100,
                              valueText:
                                  s.cellPulsarNoiseMix.toStringAsFixed(2),
                              onChanged: (v) => _update(
                                s.copyWith(cellPulsarNoiseMix: v),
                                source: 'cell',
                                name: 'pulsarNoiseMix',
                                value: v,
                              ),
                            ),
                            _ParamSlider(
                              label: 'Pulse width (exciter 0)',
                              value: s.cellPulsarPulseWidth,
                              min: 0.05,
                              max: 0.60,
                              divisions: 55,
                              valueText:
                                  s.cellPulsarPulseWidth.toStringAsFixed(2),
                              onChanged: (v) => _update(
                                s.copyWith(cellPulsarPulseWidth: v),
                                source: 'cell',
                                name: 'pulsarPulseWidth',
                                value: v,
                              ),
                            ),
                            _ParamSlider(
                              label: 'Out LP',
                              value: s.cellPulsarOutLpHz,
                              min: 300,
                              max: 12000,
                              divisions: 117,
                              valueText:
                                  '${s.cellPulsarOutLpHz.round()} Hz',
                              onChanged: (v) => _update(
                                s.copyWith(cellPulsarOutLpHz: v.roundToDouble()),
                                source: 'cell',
                                name: 'pulsarOutLP',
                                value: v.round(),
                              ),
                            ),
                          ],
                        ),
                      ),
                    );
                  }),
                  if (s.cellInstrument != 'pulsar')
                    _Note(
                      'Pulsar parameters are disabled while Instrument is '
                      'Membrane. Select Pulsar exc-c above to enable them.',
                    ),
                  _ParamSlider(
                    label: 'Decay scale',
                    value: s.cellDecayScale,
                    min: 0.5,
                    max: 2.0,
                    divisions: 30,
                    valueText: '${s.cellDecayScale.toStringAsFixed(2)}×',
                    onChanged: (v) => _update(
                      s.copyWith(cellDecayScale: v),
                      source: 'cell',
                      name: 'decayScale',
                      value: v,
                    ),
                  ),
                  _ParamSlider(
                    label: 'Brightness',
                    value: s.cellBrightness,
                    min: 0.0,
                    max: 1.0,
                    divisions: 100,
                    valueText: s.cellBrightness.toStringAsFixed(2),
                    onChanged: (v) => _update(
                      s.copyWith(cellBrightness: v),
                      source: 'cell',
                      name: 'brightness',
                      value: v,
                    ),
                  ),
                  _Note(
                    'Pulsar exc-c: continuous formant drone from the strongest '
                    'cell (RAT -> vowel, octave shifts f0, level follows RSSI '
                    'and the Cell gain slider). Exciters: 2 Near-additive '
                    '(default, clean sine formants), 0 Wide pulse (pulseWidth '
                    'duty), 1 Granular (windowed-sine grains). Q = formant '
                    'resonance 1..40. noiseMix adds breath noise - high '
                    'values = static/hiss, 0 = clean. Out LP = post lowpass. '
                    'Native glides every pulsar change (~1.5 s). Membrane: '
                    'struck hits (decay scale, brightness). Octave applies to '
                    'both; decay/brightness affect membrane hits only.',
                  ),
                ],
              ),
            ],
          ),
        ),
      ],
    );
  }

  void _update(
    SoundSettings next, {
    required String source,
    required String name,
    required Object value,
  }) {
    state.updateSoundSettings(next, source: source, name: name, value: value);
  }
}

String _oct(int v) => v > 0 ? '+$v' : '$v';

String _materialName(int material) => switch (material) {
      BleMaterial.vibraphone => 'vibraphone',
      BleMaterial.metal => 'metal',
      _ => 'marimba',
    };

String _exciterName(int exciter) => switch (exciter) {
      0 => 'wide pulse',
      1 => 'granular',
      _ => 'near-additive',
    };

class _SourceTile extends StatelessWidget {
  const _SourceTile({
    super.key,
    required this.title,
    required this.subtitle,
    required this.children,
  });

  final String title;
  final String subtitle;
  final List<Widget> children;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    return ExpansionTile(
      initiallyExpanded: false,
      tilePadding: const EdgeInsets.symmetric(horizontal: 16),
      childrenPadding: const EdgeInsets.fromLTRB(16, 0, 16, 16),
      expandedCrossAxisAlignment: CrossAxisAlignment.start,
      title: Text(title, style: theme.textTheme.titleSmall),
      subtitle: Text(subtitle),
      children: children,
    );
  }
}

class _OctaveControl extends StatelessWidget {
  const _OctaveControl({
    required this.source,
    required this.value,
    required this.onChanged,
  });

  final SourceId source;
  final int value;
  final ValueChanged<int> onChanged;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    final factor = switch (value) {
      -2 => '÷4',
      -1 => '÷2',
      0 => '×1',
      1 => '×2',
      _ => '×4',
    };
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            Expanded(child: Text('OCTAVE ${source.label}', style: theme.textTheme.titleSmall)),
            Text(
              '${_oct(value)} ($factor)',
              style: theme.textTheme.bodySmall?.copyWith(color: palette.accent),
            ),
          ],
        ),
        const SizedBox(height: 6),
        SegmentedButton<int>(
          showSelectedIcon: false,
          segments: const [
            ButtonSegment(value: -2, label: Text('-2')),
            ButtonSegment(value: -1, label: Text('-1')),
            ButtonSegment(value: 0, label: Text('0')),
            ButtonSegment(value: 1, label: Text('+1')),
            ButtonSegment(value: 2, label: Text('+2')),
          ],
          selected: {value},
          onSelectionChanged: (sel) => onChanged(sel.first),
        ),
      ],
    );
  }
}

class _ParamSlider extends StatelessWidget {
  const _ParamSlider({
    required this.label,
    required this.value,
    required this.min,
    required this.max,
    required this.divisions,
    required this.valueText,
    required this.onChanged,
  });

  final String label;
  final double value;
  final double min;
  final double max;
  final int divisions;
  final String valueText;
  final ValueChanged<double> onChanged;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            Expanded(child: Text(label)),
            Text(
              valueText,
              style: theme.textTheme.bodySmall?.copyWith(
                color: palette.accent,
                fontWeight: FontWeight.w600,
              ),
            ),
          ],
        ),
        SliderTheme(
          data: SliderTheme.of(context).copyWith(
            overlayShape: const RoundSliderOverlayShape(overlayRadius: 14),
          ),
          child: Slider(
            value: value.clamp(min, max).toDouble(),
            min: min,
            max: max,
            divisions: divisions,
            label: valueText,
            onChanged: onChanged,
          ),
        ),
      ],
    );
  }
}

class _ParamToggle extends StatelessWidget {
  const _ParamToggle({
    required this.label,
    required this.value,
    required this.semanticLabel,
    required this.onChanged,
    this.hint,
  });

  final String label;
  final String? hint;
  final String semanticLabel;
  final bool value;
  final ValueChanged<bool> onChanged;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    return ConstrainedBox(
      constraints: const BoxConstraints(minHeight: 48),
      child: Row(
        children: [
          Expanded(
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              mainAxisSize: MainAxisSize.min,
              children: [
                Text(label),
                if (hint != null)
                  Text(
                    hint!,
                    style: theme.textTheme.bodySmall?.copyWith(
                      color: palette.muted,
                    ),
                  ),
              ],
            ),
          ),
          TerminalCheckbox(
            value: value,
            onChanged: onChanged,
            semanticLabel: semanticLabel,
          ),
        ],
      ),
    );
  }
}

class _SectionLabel extends StatelessWidget {
  const _SectionLabel(this.text);

  final String text;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    return Padding(
      padding: const EdgeInsets.only(top: 8, bottom: 6),
      child: Text(text, style: theme.textTheme.titleSmall),
    );
  }
}

class _Note extends StatelessWidget {
  const _Note(this.text);

  final String text;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final palette = SonNetPalette.of(context);
    return Padding(
      padding: const EdgeInsets.only(top: 8),
      child: Text(
        text,
        style: theme.textTheme.bodySmall?.copyWith(color: palette.muted),
      ),
    );
  }
}
