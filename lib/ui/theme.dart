// son-net themes: Emerald CRT (dark, default) and Nord (light-mode
// alternative). All custom widgets read colours/radii from [SonNetPalette]
// (a ThemeExtension) or Theme.of(context).colorScheme, so no palette values
// are hard-coded in screens/rows.
//
// Emerald CRT: square corners (radius <= 4), monospace, thin square-emerald
// sliders, solid #166534 border on the Experiments card (dashed border would
// need a CustomPaint; solid border chosen as the clean simplification).
// Nord: lighter navy palette with rounded radii (8-14), same monospace type.

import 'package:flutter/material.dart';

enum AppThemeChoice { emerald, nord }

extension AppThemeChoiceLabel on AppThemeChoice {
  String get label => switch (this) {
        AppThemeChoice.emerald => 'Emerald (dark)',
        AppThemeChoice.nord => 'Nord (light)',
      };
  String get wireName => switch (this) {
        AppThemeChoice.emerald => 'emerald',
        AppThemeChoice.nord => 'nord',
      };
}

@immutable
class SonNetPalette extends ThemeExtension<SonNetPalette> {
  const SonNetPalette({
    required this.bg,
    required this.panel,
    required this.panelAlt,
    required this.border,
    required this.borderStrong,
    required this.accent,
    required this.accentSecondary,
    required this.heading,
    required this.text,
    required this.muted,
    required this.warn,
    required this.error,
    required this.spectrumBarA,
    required this.spectrumBarB,
    required this.cardRadius,
    required this.controlRadius,
    required this.chipRadius,
    required this.sliderTrackHeight,
    required this.squareSliderThumb,
    required this.headingLetterSpacing,
  });

  final Color bg;
  final Color panel;
  final Color panelAlt;
  final Color border;
  final Color borderStrong;
  final Color accent;
  final Color accentSecondary;
  final Color heading;
  final Color text;
  final Color muted;
  final Color warn;
  final Color error;
  final Color spectrumBarA;
  final Color spectrumBarB;
  final double cardRadius;
  final double controlRadius;
  final double chipRadius;
  final double sliderTrackHeight;
  final bool squareSliderThumb;
  final double headingLetterSpacing;

  static SonNetPalette of(BuildContext context) =>
      Theme.of(context).extension<SonNetPalette>() ?? emeraldPalette;

  @override
  SonNetPalette copyWith({
    Color? bg,
    Color? panel,
    Color? panelAlt,
    Color? border,
    Color? borderStrong,
    Color? accent,
    Color? accentSecondary,
    Color? heading,
    Color? text,
    Color? muted,
    Color? warn,
    Color? error,
    Color? spectrumBarA,
    Color? spectrumBarB,
    double? cardRadius,
    double? controlRadius,
    double? chipRadius,
    double? sliderTrackHeight,
    bool? squareSliderThumb,
    double? headingLetterSpacing,
  }) {
    return SonNetPalette(
      bg: bg ?? this.bg,
      panel: panel ?? this.panel,
      panelAlt: panelAlt ?? this.panelAlt,
      border: border ?? this.border,
      borderStrong: borderStrong ?? this.borderStrong,
      accent: accent ?? this.accent,
      accentSecondary: accentSecondary ?? this.accentSecondary,
      heading: heading ?? this.heading,
      text: text ?? this.text,
      muted: muted ?? this.muted,
      warn: warn ?? this.warn,
      error: error ?? this.error,
      spectrumBarA: spectrumBarA ?? this.spectrumBarA,
      spectrumBarB: spectrumBarB ?? this.spectrumBarB,
      cardRadius: cardRadius ?? this.cardRadius,
      controlRadius: controlRadius ?? this.controlRadius,
      chipRadius: chipRadius ?? this.chipRadius,
      sliderTrackHeight: sliderTrackHeight ?? this.sliderTrackHeight,
      squareSliderThumb: squareSliderThumb ?? this.squareSliderThumb,
      headingLetterSpacing:
          headingLetterSpacing ?? this.headingLetterSpacing,
    );
  }

  @override
  SonNetPalette lerp(covariant ThemeExtension<SonNetPalette>? other, double t) {
    if (other is! SonNetPalette) return this;
    Color c(Color a, Color b) => Color.lerp(a, b, t) ?? a;
    double d(double a, double b) => a + (b - a) * t;
    return SonNetPalette(
      bg: c(bg, other.bg),
      panel: c(panel, other.panel),
      panelAlt: c(panelAlt, other.panelAlt),
      border: c(border, other.border),
      borderStrong: c(borderStrong, other.borderStrong),
      accent: c(accent, other.accent),
      accentSecondary: c(accentSecondary, other.accentSecondary),
      heading: c(heading, other.heading),
      text: c(text, other.text),
      muted: c(muted, other.muted),
      warn: c(warn, other.warn),
      error: c(error, other.error),
      spectrumBarA: c(spectrumBarA, other.spectrumBarA),
      spectrumBarB: c(spectrumBarB, other.spectrumBarB),
      cardRadius: d(cardRadius, other.cardRadius),
      controlRadius: d(controlRadius, other.controlRadius),
      chipRadius: d(chipRadius, other.chipRadius),
      sliderTrackHeight: d(sliderTrackHeight, other.sliderTrackHeight),
      squareSliderThumb:
          t < 0.5 ? squareSliderThumb : other.squareSliderThumb,
      headingLetterSpacing:
          d(headingLetterSpacing, other.headingLetterSpacing),
    );
  }
}

/// Emerald CRT (default): terminal green on near-black green, square corners.
const SonNetPalette emeraldPalette = SonNetPalette(
  bg: Color(0xFF04120C),
  panel: Color(0xFF071F13),
  panelAlt: Color(0xFF0A1F16),
  border: Color(0xFF14532D),
  borderStrong: Color(0xFF166534),
  accent: Color(0xFF34D399),
  accentSecondary: Color(0xFF10B981),
  heading: Color(0xFFECFDF5),
  text: Color(0xFFB7FFD2),
  muted: Color(0xFF7DB99A),
  warn: Color(0xFFFBBF24),
  error: Color(0xFFF87171),
  spectrumBarA: Color(0xFF34D399),
  spectrumBarB: Color(0xFF10B981),
  cardRadius: 4,
  controlRadius: 4,
  chipRadius: 3,
  sliderTrackHeight: 7,
  squareSliderThumb: true,
  headingLetterSpacing: 0.8,
);

/// Nord ("light mode" alternative): lighter navy palette, rounded radii.
const SonNetPalette nordPalette = SonNetPalette(
  bg: Color(0xFF2E3440),
  panel: Color(0xFF3B4252),
  panelAlt: Color(0xFF434C5E),
  border: Color(0xFF4C566A),
  borderStrong: Color(0xFF5E81AC),
  accent: Color(0xFF88C0D0),
  accentSecondary: Color(0xFFA3BE8C),
  heading: Color(0xFFECEFF4),
  text: Color(0xFFD8DEE9),
  muted: Color(0xFF9AA7BC),
  warn: Color(0xFFEBCB8B),
  error: Color(0xFFBF616A),
  spectrumBarA: Color(0xFF88C0D0),
  spectrumBarB: Color(0xFFA3BE8C),
  cardRadius: 12,
  controlRadius: 10,
  chipRadius: 12,
  sliderTrackHeight: 7,
  squareSliderThumb: false,
  headingLetterSpacing: 0.4,
);

/// Fixed-size terminal-style checkbox: renders `[X]` when checked and `[ ]`
/// when unchecked (monospace bold, theme-aware colours: checked = accent,
/// unchecked = muted). Both the visible glyph box ([boxWidth] x [boxHeight])
/// and the transparent tap area ([hitWidth] x [hitHeight]) are FIXED, so
/// toggling never changes layout width/height or reflows surrounding rows.
/// Accessibility: [Semantics] exposes `checked` + a `<label> on|off` state.
class TerminalCheckbox extends StatelessWidget {
  const TerminalCheckbox({
    super.key,
    required this.value,
    required this.onChanged,
    required this.semanticLabel,
  });

  /// Visible box size (identical checked vs unchecked).
  static const double boxWidth = 36;
  static const double boxHeight = 24;

  /// Transparent tap target around the visible box (comfortable touch size,
  /// same checked vs unchecked; sits inside the fixed-height row).
  static const double hitWidth = 48;
  static const double hitHeight = 48;

  final bool value;
  final void Function(bool) onChanged;

  /// Base label without state; ` on` / ` off` is appended for semantics.
  final String semanticLabel;

  @override
  Widget build(BuildContext context) {
    final palette = SonNetPalette.of(context);
    return Semantics(
      container: true,
      button: true,
      checked: value,
      label: '$semanticLabel ${value ? 'on' : 'off'}',
      child: GestureDetector(
        behavior: HitTestBehavior.opaque,
        onTap: () => onChanged(!value),
        child: SizedBox(
          width: hitWidth,
          height: hitHeight,
          child: Center(
            child: SizedBox(
              width: boxWidth,
              height: boxHeight,
              child: Center(
                child: ExcludeSemantics(
                  child: Text(
                    value ? '[X]' : '[ ]',
                    maxLines: 1,
                    softWrap: false,
                    textScaler: TextScaler.noScaling,
                    style: TextStyle(
                      fontFamily: 'Iosevka',
                      fontFamilyFallback: _monoFallback,
                      fontSize: 14,
                      height: 1.0,
                      fontWeight: FontWeight.w700,
                      color: value ? palette.accent : palette.muted,
                    ),
                  ),
                ),
              ),
            ),
          ),
        ),
      ),
    );
  }
}

/// Square slider thumb for the Emerald CRT theme (Nord keeps the round one).
class SquareSliderThumbShape extends SliderComponentShape {
  const SquareSliderThumbShape({this.size = 10});

  final double size;

  @override
  Size getPreferredSize(bool isEnabled, bool isDiscrete) => Size.square(size);

  @override
  void paint(
    PaintingContext context,
    Offset center, {
    required Animation<double> activationAnimation,
    required Animation<double> enableAnimation,
    required bool isDiscrete,
    required TextPainter labelPainter,
    required RenderBox parentBox,
    required SliderThemeData sliderTheme,
    required TextDirection textDirection,
    required double value,
    required double textScaleFactor,
    required Size sizeWithOverflow,
  }) {
    final color = ColorTween(
      begin: sliderTheme.disabledThumbColor,
      end: sliderTheme.thumbColor,
    ).evaluate(enableAnimation);
    final rect = Rect.fromCenter(center: center, width: size, height: size);
    context.canvas.drawRect(
      rect,
      Paint()..color = color ?? sliderTheme.thumbColor ?? const Color(0xFF34D399),
    );
  }
}

const List<String> _monoFallback = ['monospace', 'RobotoMono', 'Courier New'];

ThemeData _buildTheme(AppThemeChoice choice, SonNetPalette p) {
  final base = ThemeData(brightness: Brightness.dark, useMaterial3: true);
  final textTheme = base.textTheme
      .apply(
        fontFamily: 'Iosevka',
        fontFamilyFallback: _monoFallback,
        bodyColor: p.text,
        displayColor: p.heading,
      )
      .copyWith(
        titleMedium: base.textTheme.titleMedium?.copyWith(
          fontFamily: 'Iosevka',
          fontFamilyFallback: _monoFallback,
          color: p.heading,
          fontWeight: FontWeight.w700,
          letterSpacing: p.headingLetterSpacing,
        ),
        titleSmall: base.textTheme.titleSmall?.copyWith(
          fontFamily: 'Iosevka',
          fontFamilyFallback: _monoFallback,
          color: p.accent,
          fontWeight: FontWeight.w700,
          letterSpacing: p.headingLetterSpacing,
        ),
        bodySmall: base.textTheme.bodySmall?.copyWith(
          fontFamily: 'Iosevka',
          fontFamilyFallback: _monoFallback,
          color: p.text,
        ),
        labelSmall: base.textTheme.labelSmall?.copyWith(
          fontFamily: 'Iosevka',
          fontFamilyFallback: _monoFallback,
          color: p.accentSecondary,
        ),
      );

  final scheme = ColorScheme.fromSeed(
    seedColor: p.accent,
    brightness: Brightness.dark,
  ).copyWith(
    primary: p.accent,
    onPrimary: p.bg,
    secondary: p.accentSecondary,
    onSecondary: p.bg,
    surface: p.panel,
    onSurface: p.text,
    onSurfaceVariant: p.muted,
    outline: p.border,
    outlineVariant: p.border,
    error: p.error,
    onError: p.bg,
    surfaceTint: Colors.transparent,
    surfaceContainerLowest: p.bg,
    surfaceContainerLow: p.panel,
    surfaceContainer: p.panel,
    surfaceContainerHigh: p.panelAlt,
    surfaceContainerHighest: p.panelAlt,
    primaryContainer: p.panelAlt,
    onPrimaryContainer: p.heading,
    secondaryContainer: p.panelAlt,
    onSecondaryContainer: p.text,
  );

  final monoLabel = const TextStyle(
    fontFamily: 'Iosevka',
    fontFamilyFallback: _monoFallback,
    fontWeight: FontWeight.w600,
    fontSize: 12,
  );

  return ThemeData(
    useMaterial3: true,
    brightness: Brightness.dark,
    fontFamily: 'Iosevka',
    colorScheme: scheme,
    scaffoldBackgroundColor: p.bg,
    canvasColor: p.bg,
    cardColor: p.panel,
    dividerColor: p.border,
    splashColor: p.accent.withValues(alpha: 0.12),
    highlightColor: p.accent.withValues(alpha: 0.06),
    textTheme: textTheme,
    iconTheme: IconThemeData(color: p.accent),
    appBarTheme: AppBarTheme(
      backgroundColor: p.bg,
      foregroundColor: p.accent,
      surfaceTintColor: Colors.transparent,
      elevation: 0,
      scrolledUnderElevation: 0,
      titleTextStyle: TextStyle(
        fontFamily: 'Iosevka',
        fontFamilyFallback: _monoFallback,
        fontSize: 20,
        fontWeight: FontWeight.w700,
        letterSpacing: 1.2,
        color: p.heading,
      ),
      iconTheme: IconThemeData(color: p.accent),
    ),
    cardTheme: CardThemeData(
      color: p.panel,
      surfaceTintColor: Colors.transparent,
      elevation: 0,
      margin: EdgeInsets.zero,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(p.cardRadius),
        side: BorderSide(color: p.border, width: 1),
      ),
    ),
    dividerTheme: DividerThemeData(color: p.border, thickness: 1, space: 16),
    listTileTheme: ListTileThemeData(
      iconColor: p.accent,
      textColor: p.text,
      titleTextStyle: textTheme.bodyLarge?.copyWith(
        fontFamily: 'Iosevka',
        fontFamilyFallback: _monoFallback,
        color: p.heading,
        fontWeight: FontWeight.w600,
      ),
      subtitleTextStyle: textTheme.bodySmall?.copyWith(
        fontFamily: 'Iosevka',
        fontFamilyFallback: _monoFallback,
        color: p.muted,
      ),
    ),
    sliderTheme: SliderThemeData(
      trackHeight: p.sliderTrackHeight,
      activeTrackColor: p.accent,
      inactiveTrackColor: p.border,
      thumbColor: p.accent,
      overlayColor: p.accent.withValues(alpha: 0.16),
      trackShape: const RectangularSliderTrackShape(),
      thumbShape: p.squareSliderThumb
          ? const SquareSliderThumbShape(size: 10)
          : const RoundSliderThumbShape(enabledThumbRadius: 7),
      disabledActiveTrackColor: p.borderStrong,
      disabledInactiveTrackColor: p.border.withValues(alpha: 0.6),
      disabledThumbColor: p.border,
      valueIndicatorColor: p.panelAlt,
      valueIndicatorTextStyle: monoLabel.copyWith(color: p.heading),
    ),
    switchTheme: SwitchThemeData(
      thumbColor: WidgetStateProperty.resolveWith(
        (states) => states.contains(WidgetState.selected) ? p.bg : p.muted,
      ),
      trackColor: WidgetStateProperty.resolveWith(
        (states) =>
            states.contains(WidgetState.selected) ? p.accent : p.panelAlt,
      ),
      trackOutlineColor: WidgetStateProperty.resolveWith(
        (states) =>
            states.contains(WidgetState.selected) ? p.accent : p.borderStrong,
      ),
      trackOutlineWidth: const WidgetStatePropertyAll(1.2),
    ),
    segmentedButtonTheme: SegmentedButtonThemeData(
      style: ButtonStyle(
        textStyle: WidgetStatePropertyAll(monoLabel),
        backgroundColor: WidgetStateProperty.resolveWith(
          (states) =>
              states.contains(WidgetState.selected) ? p.accent : p.panelAlt,
        ),
        foregroundColor: WidgetStateProperty.resolveWith(
          (states) =>
              states.contains(WidgetState.selected) ? p.bg : p.text,
        ),
        side: WidgetStatePropertyAll(
          BorderSide(color: p.borderStrong, width: 1),
        ),
        shape: WidgetStatePropertyAll(
          RoundedRectangleBorder(
            borderRadius: BorderRadius.circular(p.controlRadius),
          ),
        ),
        padding: const WidgetStatePropertyAll(
          EdgeInsets.symmetric(horizontal: 10, vertical: 8),
        ),
      ),
    ),
    filledButtonTheme: FilledButtonThemeData(
      style: ButtonStyle(
        backgroundColor: WidgetStateProperty.resolveWith(
          (states) => states.contains(WidgetState.disabled)
              ? p.border.withValues(alpha: 0.45)
              : p.accent,
        ),
        foregroundColor: WidgetStateProperty.resolveWith(
          (states) => states.contains(WidgetState.disabled) ? p.muted : p.bg,
        ),
        textStyle: WidgetStatePropertyAll(
          monoLabel.copyWith(fontWeight: FontWeight.w700, fontSize: 14),
        ),
        shape: WidgetStatePropertyAll(
          RoundedRectangleBorder(
            borderRadius: BorderRadius.circular(p.controlRadius),
          ),
        ),
      ),
    ),
    expansionTileTheme: ExpansionTileThemeData(
      iconColor: p.accent,
      collapsedIconColor: p.accentSecondary,
      textColor: p.heading,
      collapsedTextColor: p.heading,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(p.cardRadius),
      ),
      collapsedShape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(p.cardRadius),
      ),
    ),
    extensions: [p],
  );
}

final ThemeData emeraldTheme = _buildTheme(AppThemeChoice.emerald, emeraldPalette);
final ThemeData nordTheme = _buildTheme(AppThemeChoice.nord, nordPalette);

ThemeData sonNetTheme(AppThemeChoice choice) =>
    choice == AppThemeChoice.nord ? nordTheme : emeraldTheme;
