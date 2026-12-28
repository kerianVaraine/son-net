# Classic refinement lab — desktop-only notes (2026-12-25)

Scope: nail down a replacement timbre for the harsh old square/saw Classic BLE ping. `classic_ping.dsp`
(v3) was read-only reference. **No app files were edited**; only `faust/` artifacts owned by this dispatch
were created (`classic2_soft.dsp`, `classic2_reso.dsp`, additive `harness.cpp` modes, `out/*classic2*`,
this note). `NOTES.md`, `INTEGRATION.md` and `LEARNINGS.md` were NOT edited.

Context driving the work: Classic discoveries are sparse (12 s cycles, few devices), the old square/saw
stood out harshly, and v3 `classic_ping` softened it (metal beam table + 12 ms raised-cosine attack +
`lp` 600 Hz post lowpass + `gain` 0.6) but has no ear approval yet. Goal: decidable A/B candidates, all
rendered on one identical sparse device-class pattern and peak-matched to 0.45.

---

## 1. Designs

### 1.1 `classic2_soft.dsp` — maximally unobtrusive membrane ping

Controls (6/6 JSON labels/ranges/init match intended, 0 in / 1 out):

| label | init | range | step | role |
| :--- | ---: | :--- | ---: | :--- |
| `freq[unit:Hz]` | 262 | 80..1200 | 0.01 | fundamental (196 / 262 / 330 / 392 Hz device classes) |
| `decay[unit:s]` | 0.9 | 0.05..4 | 0.001 | **fundamental T60 directly** (no decayMul) |
| `brightness` | 0.6 | 0..1 | 0.001 | upper-mode gain (`b·brightness^k`) + strike cutoff |
| `lp[unit:Hz]` | **500** | 200..5000 | 1 | 2nd-order post lowpass |
| `gate` | 0 | 0..1 | 1 | rising-edge strike trigger (same protocol as classic_ping) |
| `gain` | 0.6 | 0..1 | 0.001 | conservative velocity headroom |

- **Mode table: clamped circular membrane** (same ratios as `cell_membrane.dsp`), pulled strongly toward
  the fundamental ("sine-mode"): ratios `1, 1.593, 2.136, 2.295, 2.653, 2.917`; base gains
  `1.00 / 0.32 / 0.18 / 0.12 / 0.08 / 0.05` (vs membrane 1.00/0.55/0.38/0.30/0.20/0.13); T60 factors
  `1.00 / 0.80 / 0.65 / 0.55 / 0.45 / 0.38`; brightness exponents `0 / 1.0 / 1.5 / 2.0 / 2.5 / 2.5`;
  `maxF = 0.45·SR` clamp.
- **Exciter:** membrane-style soft mallet burst — 10 ms T60 noise burst (`burstT60 0.010`, same as membrane),
  HP 25 Hz → LP `400 + 4000·brightness²` (1840 Hz at b 0.6), ×0.5, triggered on `gate > gate'`.
- **Attack:** 25 ms raised-cosine output fade-in after every strike
  (`attEnv = 0.5·(1−cos(π·min(since,attN)/attN))`, `attN = int(0.025·SR)`).
- **Output:** `(modes * attEnv) : fi.lowpass(2, min(lp, 0.45·SR)) : *(gain)`.
- `modeScale 0.196` tuned so the loudest strike of the demo pattern peaks ~0.45 at gain 0.6
  (pass-1 peak 0.45008, `gainScale` 0.999830).

### 1.2 `classic2_reso.dsp` — resonant ping (more character, still under BLE)

Controls (7/7 match intended, 0 in / 1 out): same as soft except `lp` default **900** (200..5000) plus
`droop` 0.3 (0..1, step 0.01).

- **Mode table: same free-free beam / metal ratios as `classic_ping` / `ble_bar2` metal**
  (`1 : 2.756 : 5.404 : 8.933 : 13.344`, `decayMul 1.6`, `maxF = 0.45·SR`), with longer-ringing and
  slightly stronger upper partials:

  | mode | ratio | base gain | T60 factor | vs classic_ping |
  | ---: | ---: | ---: | ---: | :--- |
  | 1 | 1.000 | 1.00 | 1.00 | same |
  | 2 | 2.756 | 0.55 (0.50) | 0.95 (0.85) | +0.05 gain, rings longer |
  | 3 | 5.404 | 0.34 (0.30) | 0.90 (0.70) | +0.04, much longer |
  | 4 | 8.933 | 0.20 (0.18) | 0.85 (0.55) | +0.02, much longer |
  | 5 | 13.344 | 0.12 (0.10) | 0.80 (0.45) | +0.02, much longer |

  Brightness exponents `0 / 1.0 / 1.5 / 2.0 / 2.5` (`b·brightness^k`). At `decay 0.9`:
  fundamental T60 = 1.44 s, uppers = 1.368 / 1.296 / 1.224 / 1.152 s (classic_ping: 1.224 / 1.008 /
  0.792 / 0.648 s).
- **Pitch droop control (`droop`, default 0.3):** at the gate rising edge `droopEnv = trigger : + ~ *(coef)`
  with `droopCoef = exp(-6.9078/(0.15·SR))` (T60 0.15 s); `pitchMul = 1 + 0.012·droop·droopEnv`;
  mode frequency `mf(r) = min(freq·r·pitchMul, 0.45·SR)`. So modes start up to 1.2 % sharp
  (≈ 20 cents at `droop 1`, ≈ 6 cents at default 0.3) and relax to nominal during the attack.
  `droop = 0` disables it. `pm.modeFilter` accepts audio-rate `freq` (its `modeFilter_modulated_test`
  example does the same); renders stay finite and non-clipping (see §4.4).
- **Exciter:** same as classic_ping / bar2 metal — 6 ms noise burst (`burstT60 0.006`), HP 40 Hz → LP
  `1000 + 12000·brightness²` (5320 Hz at b 0.6), ×0.5.
- **Attack:** 12 ms raised-cosine (same code as classic_ping, `attN = int(0.012·SR)`).
- **Output:** `(modes * attEnv) : fi.lowpass(2, min(lp, 0.45·SR)) : *(gain)`.
- `modeScale 0.2175` tuned so the demo pattern peaks ~0.45 at gain 0.6 (pass-1 peak 0.45016,
  `gainScale` 0.999636).

### 1.3 Unchanged reference

`classic_ping.dsp` (v3) untouched: metal table, base gains 1/0.5/0.3/0.18/0.1, T60 factors
1/0.85/0.70/0.55/0.45, `decayMul 1.6`, `modeScale 0.32`, 12 ms attack, `lp` 600, `gain` 0.6.
`cell_membrane.dsp`, `ble_bar*.dsp`, `cell_pulsar*.dsp`, `wifi_additive.dsp` and all prior WAVs/exes
untouched. Harness edit is strictly additive: 3 new `#elif` include lines (plus the `#error` text
extended for the new macros) + one appended block of
`GEN_CLASSIC2_SOFT / GEN_CLASSIC2_RESO / GEN_CLASSIC2_REF` modes; existing modes compile (checked
`GEN_CLASSIC`, `GEN_WIFI`) and a fresh `-DGEN_CLASSIC` build rendered all 4 `classic_ping_*.wav`
byte-identical (SHA-256) to the committed v3 renders.

---

## 2. Device-class demo pattern (identical for all three)

Pitch mapping: **audio → 196 Hz, phone → 262 Hz, computer → 330 Hz, wearables → 392 Hz.**

Sparse sequence, 8 strikes every 2.5 s (strike `k` triggers at frame `2205 + k·110250`, i.e. 0.05 s
pre-roll; gate high 882 frames = 20 ms; total 884205 frames = 20.05 s):

| k | class | freq Hz | velocity |
| ---: | :--- | ---: | ---: |
| 0 | audio | 196 | 1.00 |
| 1 | phone | 262 | 0.70 |
| 2 | computer | 330 | 0.85 |
| 3 | wearables | 392 | 0.60 |
| 4 | wearables | 392 | 0.75 |
| 5 | computer | 330 | 0.55 |
| 6 | phone | 262 | 0.90 |
| 7 | audio | 196 | 0.65 |

Velocity mapping (same for all variants / reference):
`gain = 0.6 · v · scale`, `brightness = 0.6 · (0.55 + 0.45·v)`, written 100 frames before the strike's
gate edge (previous tail is below −60 dB there). `decay 0.9`, `lp` = variant default (soft 500, reso 900,
ref 600), `droop 0.3` (reso only). `scale` is chosen per demo by two passes: pass 1 (`scale = 1`)
measures peak, pass 2 uses `scale = 0.45 / peak`; `gain` is a linear output multiplier, so pass 2 is
pass 1 × `scale` sample for sample and every demo peaks at 0.4500.

Harness modes (`c2Render`) cut compute blocks exactly at control-event frames so harness output is
sample-aligned with MCP `--at FRAME NAME=VALUE` (faustwasm cuts blocks at events).

---

## 3. Commands (PowerShell 7, from `faust/`)

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
foreach ($n in "classic2_soft","classic2_reso") {
  & $faust -lang cpp -json -o "gen/$n.cpp" "$n.dsp"                # exit 0; JSON lands beside the .dsp
  if (Test-Path "$n.dsp.json") { Move-Item -Force "$n.dsp.json" gen\ }
}
# additive harness modes (existing out/harness_*.exe untouched)
g++ -O2 -std=c++17 -DGEN_CLASSIC2_SOFT harness.cpp -o out/classic2_harness_soft.exe
g++ -O2 -std=c++17 -DGEN_CLASSIC2_RESO harness.cpp -o out/classic2_harness_reso.exe
g++ -O2 -std=c++17 -DGEN_CLASSIC2_REF  harness.cpp -o out/classic2_harness_ref.exe
./out/classic2_harness_soft.exe out | Tee-Object out/classic2_stats_soft.txt
./out/classic2_harness_reso.exe out | Tee-Object out/classic2_stats_reso.txt
./out/classic2_harness_ref.exe  out | Tee-Object out/classic2_stats_ref.txt
# (out/classic2_stats.txt = the three stats files concatenated)

# MCP second opinion + native-vs-MCP WAV comparison (driver saved in out/):
node out/classic2_mcp_driver.js | Tee-Object out/classic2_mcp.txt
#   runs `node <faust-mcp>/src/cli.js render <dsp> --sr 44100 --frames 884205
#          --describe decay:30,centroid --wav <temp> --param <initial strike 0> ...
#          --at (2205+110250k-100) freq/brightness/gain  --at (2205+110250k) gate=1
#          --at (2205+110250k+882) gate=0` for k=0..7, reading the exact float gains from the stats files.

# JSON control diff against intended spec (prints + writes out/classic2_controls.txt):
node out/classic2_controls_check.js
# Independent WAV re-parse (RIFF/WAVE, PCM=1, mono, 44100, 16-bit, 884205 frames, nonzero, peak<1);
# prints + writes out/classic2_verify_wav.txt itself:
pwsh -NoProfile -File out/classic2_verify_wav.ps1

# MCP compile check:
$cli = "$env:USERPROFILE\.config\opencode\faust-agent-kit\packages\faust-mcp\src\cli.js"
node $cli compile classic2_soft.dsp     # ok=true, 0 in / 1 out / 6 controls
node $cli compile classic2_reso.dsp     # ok=true, 0 in / 1 out / 7 controls
# saved summary: out/classic2_mcp_compile.txt (ok=true both, labels brightness,decay[,droop],freq,gain,gate,lp)

# Regression check (renders into temp, not out/):
g++ -O2 -std=c++17 -DGEN_CLASSIC harness.cpp -o "$env:TEMP\opencode\c2reg\harness_classic.exe"
& "$env:TEMP\opencode\c2reg\harness_classic.exe" "$env:TEMP\opencode\c2reg"
#  -> classic_ping_{196,262,330,demo}.wav SHA-256 identical to out/classic_ping_*.wav
```

---

## 4. Stats and verification

### 4.1 Native harness (44.1 kHz, 16-bit mono WAV; all `nonfinite=0`, `over1.0=0`, `dc=0.00000`)

`centroid` = whole-window power-weighted centroid with the faustprobe `--describe centroid` algorithm
(2048-pt Hann frames, hop 1024, bins 2..1023, `k·bin` weights); `decay:30` = faustprobe `--describe
decay:30` (10 ms mean-square frames from the loudest frame until energy ≤ peak·1e-3).

| render (20.05 s) | peak | RMS | RMS dBFS | centroid Hz | decay:30 s | lastAbove−60 s | tail 0.5 s dBFS | dominant Hz |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `classic2_soft_demo.wav` | 0.4500 | 0.0283 | −30.97 | 270.0 | 0.4600 | 18.403 | −155.13 | 258.4 |
| `classic2_reso_demo.wav` | 0.4500 | 0.0368 | −28.68 | 305.1 | 0.7200 | 18.930 | −103.94 | 193.8 |
| `classic2_ref_demo.wav` | 0.4500 | 0.0385 | −28.29 | 285.9 | 0.7200 | 18.928 | −103.41 | 193.8 |

Two-pass peak match: soft pass-1 peak 0.45008 → `gainScale` 0.999830; reso 0.45016 → 0.999636;
classic_ping ref 0.60733 → 0.740953. Because soft/reso were tuned so pass 1 already lands at ~0.45,
the matched gains are exactly `0.6·v` (≤ 0.54 in the pattern) and `gainScale ≈ 1`.

Decay interpretation: soft `decay:30` 0.46 s = ½ of its 0.9 s fundamental T60 (30 dB energy drop);
reso and classic_ping 0.72 s = ½ of 1.44 s (`0.9 × decayMul 1.6`). Upper partials of reso ring at
0.80–0.95× the fundamental T60 vs classic_ping 0.45–0.85×, so its whole-window centroid (305 Hz) sits
above classic_ping (286 Hz) and soft (270 Hz) while remaining in the same low ping register.

Per-strike peaks at equal gainScale (from the stats files): in all three demos the loudest strike is
**k = 6 (phone 262 Hz, v 0.90)**, e.g. soft 0.4500 vs k = 0 (audio 196, v 1.00) 0.2611; reso 0.4500 vs
0.3241; ref 0.4500 vs 0.3318. This is not a velocity bug: each strike is a single 6–10 ms noise burst
exciting very high-Q modes, so the random noise slice (LCG stream at that frame) changes the modal
amplitude per strike by up to ~1.7×. k = 6 is not the last strike, so `decay:30` is still finite.
The full per-strike table (class, freq, vel, exact float gain, peak) is in `out/classic2_stats_*.txt`.

### 4.2 MCP second opinion (WASM engine, sr 44100, frames 884205, `--describe decay:30,centroid`)

`out/classic2_mcp.txt`; all `clipped=0`, `nonFinite=0`, `dc=0`.

| demo | MCP peak | MCP RMS dBFS | describe centroid Hz | describe decay:30 s | lastAbove−60 s | native-vs-MCP WAV maxAbs / rmsDiff |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| classic2_soft | 0.45 | −30.97 | 269.98 | 0.46 | 18.4028 | 1.527e−5 / 6.540e−6 |
| classic2_reso | 0.45 | −28.68 | 305.13 | 0.72 | 18.9305 | 1.527e−5 / 8.213e−6 |
| classic_ping_ref | 0.45 | −28.29 | 285.87 | 0.72 | 18.9279 | 1.527e−5 / 8.241e−6 |

- Native vs MCP WAVs have identical frame counts; MCP writes 32-bit float (`fmt=3`), native writes
  16-bit PCM, and max |diff| = 1.527e−5 = 0.5/32767 (half a 16-bit LSB) → agreement to quantization.
- `channels[].dominantHz` = 393 Hz for all three demos: MCP's measure.js takes the **middle 16384-sample
  frame** of the render (here it catches strike k = 4, wearables 392 Hz). `channels[].centroidHz`
  (430.3 / 571.1 / 486.4) is the same middle frame, not the demo; compare with `--describe centroid`
  (above) instead.
- `--describe centroid` and `--describe decay:30` match the native analyzer (269.98 vs 270.0,
  305.13 vs 305.1, 285.87 vs 285.9; 0.46/0.72/0.72 exact).

### 4.3 WAV re-parse + JSON control diff

- `out/classic2_verify_wav.txt`: `classic2_soft_demo.wav`, `classic2_reso_demo.wav`,
  `classic2_ref_demo.wav` all `OK` (RIFF/WAVE, PCM fmt=1, mono, 44100 Hz, 16-bit, 884205 frames,
  nonzero samples 413716 / 652636 / 656863, peak 0.4500, rms 0.0283 / 0.0368 / 0.0385);
  `ALL_WAV_OK=True`.
- `out/classic2_controls.txt`: `classic2_soft` 6/6 controls, `classic2_reso` 7/7, init/min/max/step all
  exact matches to the intended tables in §1, 0 inputs / 1 output each; `CONTROLS_ALL_OK=true`.

### 4.4 Control sanity (MCP, 44.1 kHz, single strike aligned at frame 2205 / gate 0 at 3087)

- `droop` effect at 262 Hz (132300 frames): droop 0 / 0.3 / 1.0 → peak 0.307503 / 0.307543 / 0.307715,
  describe centroid 285.90 / 286.24 / 287.03 Hz, decay:30 0.72 s all; clipped 0, nonFinite 0.
- Headroom at `gain = 1.0` (worst case; 110250 frames):
  soft 80 Hz b0.6 peak 0.649, 1200 Hz b0.6 0.044, 196 Hz b1.0 0.521, 392 Hz b1.0 0.395;
  reso 80 Hz b0.6 0.646, 1200 Hz b0.6 0.170, 196 Hz b1.0 0.585, 392 Hz b1.0 0.475;
  clipped 0, nonFinite 0 everywhere. (High fundamentals are quieter through the 500/900 Hz post LP.)

---

## 5. Listening order (max 3 files) and recommendation

Listen in this order (all 20.05 s, same 8-strike pattern, peak-matched 0.45):

1. `out/classic2_soft_demo.wav` — 25 ms attack, membrane sine-mode bank, lp 500, T60 0.9 s.
2. `out/classic2_reso_demo.wav` — 12 ms attack, metal beam bank with long-ringing uppers, lp 900,
   T60 1.44 s, droop 0.3.
3. `out/classic2_ref_demo.wav` — v3 `classic_ping` reference (lp 600, T60 1.44 s, short uppers).

Recommendation for merge (sound unheard by the agent — ear decides between 1 and 2):

- **Primary candidate: `classic2_reso.dsp`** with defaults **`lp 900`, `decay 0.9`, `droop 0.3`,
  `brightness 0.6`, `gain 0.6`**. It keeps a recognisable metallic ping with sustained upper partials
  (T60 factors 0.80–0.95) yet holds centroid at 305 Hz, only +19 Hz over v3 and far below the bar/BLE
  material centroid range; demos are peak-safe (0.45 matched, 0.65 worst at gain 1).
- **If reso still feels at all present: `classic2_soft.dsp`** with **`lp 500`, `decay 0.9`**
  (`brightness 0.6`, `gain 0.6`). Centroid 270 Hz (lowest of the three), −2.7 dB RMS vs v3 / −2.3 dB vs
  reso at equal peak, tail fully dead (−155 dBFS), 25 ms attack — the maximum-restraint option.
- Keep v3 `classic_ping` only if both new candidates read as too dull; do not merge v3 as-is if the ear
  wants the metallic ring to linger (its uppers decay 2–3× faster than reso).
- Preset mapping for the app (when integrated): `freq` = 196 (audio) / 262 (phone) / 330 (computer) /
  392 (wearables); velocity → `gain = 0.6·v` linear and `brightness = 0.6·(0.55+0.45·v)` (v 0..1).

---

## 6. Gotchas / reusable learnings

- **Noise-draw variance per strike is large.** With a very high-Q `pm.modeFilter` driven by a single
  6–10 ms noise burst, the modal amplitude is set by the narrowband noise component at that mode
  frequency; moving a strike by even 100 frames changes the LCG noise slice and can shift its peak by
  ~1.7×. In all three demos the loudest strike is k=6 (phone 262, v 0.9), not the v=1.0 strike.
  Don't calibrate a velocity curve from one strike; peak-match the whole sequence (two passes here),
  and keep the loudest strike away from the end so `--describe decay:30` is finite.
- **MCP `channels[].dominantHz / centroidHz` use the middle 16384-sample Hann frame** of the render
  (measure.js), so on a multi-strike demo they describe whichever strike that frame catches (here k=4,
  wearables 392 Hz → dominant 393 Hz, centroidMidFrame 430/571/486). Use `--describe centroid` for the
  whole-window centroid (2048-pt Hann frames, hop 1024, bins 2..1023); the native C++ analyzer copied
  that exact definition to get 270.0 / 305.1 / 285.9 Hz. `--describe decay:30` is 10 ms mean-square
  frames from the loudest frame until energy ≤ peak·10^(−30/10) (i.e. −30 dB energy = −15 dB amplitude
  = half the T60); it returns NaN if the loudest frame is too close to the end.
- **MCP `--at` is sample-exact** ("faustwasm cuts the block there", engine.js), and the harness must
  cut its `compute` calls at the same control frames for aligned renders. With that, native 16-bit WAV
  vs MCP 32-bit-float WAV differ by ≤ 0.5 LSB (1.527e−5). Also `--frames 884205` and `--sr 44100` must
  both be given explicitly (defaults are 48 kHz / seconds-based).
- **Print float gains at `%.9g` when feeding them back to MCP.** Harness gains are float32
  (`0.6f·v·scale`); `%.5f` changed them by ~1e-6 and broke bit-tight matching; `%.9g` round-trips the
  float and MCP's `setParamValue` receives the exact same float32.
- **`pm.modeFilter` frequency can be audio-rate modulated** (used for `droop`: `pitchMul = 1 + 0.012·droop·droopEnv`
  with a trigger-fed exponential). Renders stay finite, `droop=0` vs `1` changes centroid by ~1.1 Hz at
  262 Hz with no clipping or level jump. The `trigger = gate > gate'` edge also drives the droop envelope,
  the noise burst and the attack counter; sharing it in three recursions compiles fine.
- **Peak-match without touching DSP scale**: `gain` is a post-multiplier, so two-pass gain scaling
  (`scale = 0.45 / pass1peak`) is exact and keeps the gain slider within 0..1. Tune `modeScale` so
  pass 1 already peaks near 0.45 at gain 0.6 → `gainScale ≈ 1` and matched gains equal `0.6·v`.
- **faustprobe's default `--describe` hop** is 0.01 s = 441 samples at 44.1 kHz (44100/100 exact), and
  the envelope's peak frame and decay lookup are reproducible in ~25 lines of C++ (no external FFT lib;
  2048-point radix-2 is enough for the centroid).
- **`no.noise` LCG is block-size independent** (state advances per sample), so splitting compute blocks
  at events changes nothing except parameter-change timing.

---

## 7. Files

Created (owned):
- `faust/classic2_soft.dsp`, `faust/classic2_reso.dsp` — new candidates
- `faust/gen/classic2_soft.cpp`, `faust/gen/classic2_soft.dsp.json`, `faust/gen/classic2_reso.cpp`,
  `faust/gen/classic2_reso.dsp.json` — native generated C++ / control JSON
- `faust/out/classic2_soft_demo.wav` (variant `classic2_soft`), `faust/out/classic2_reso_demo.wav`
  (variant `classic2_reso`), `faust/out/classic2_ref_demo.wav` (variant label `classic_ping_ref`,
  generated from `classic_ping.dsp`) — 20.05 s device-class demo renders (peak 0.4500)
- `faust/out/classic2_stats_soft.txt`, `classic2_stats_reso.txt`, `classic2_stats_ref.txt`,
  `classic2_stats.txt` — native harness stats (peak/RMS/centroid/decay30/per-strike)
- `faust/out/classic2_mcp.txt` — MCP second-opinion table + WAV diff
- `faust/out/classic2_mcp_compile.txt` — MCP compile summary (0 in / 1 out; 6 and 7 controls)
- `faust/out/classic2_verify_wav.txt`, `faust/out/classic2_verify_wav.ps1` — independent WAV re-parse
- `faust/out/classic2_controls.txt`, `faust/out/classic2_controls_check.js` — JSON control diff
- `faust/out/classic2_mcp_driver.js` — reproducible MCP render driver
- `faust/out/classic2_harness_soft.exe`, `faust/out/classic2_harness_reso.exe`,
  `faust/out/classic2_harness_ref.exe` — additive harness builds
- `faust/NOTES-classic.md` — this file

Edited (additive only):
- `faust/harness.cpp` — 3 new `#elif` include lines, extended `#error` text + appended
  `GEN_CLASSIC2_SOFT / RESO / REF` block (existing modes untouched; `-DGEN_CLASSIC` re-render
  byte-identical, `-DGEN_WIFI` compiles)

Untouched: `classic_ping.dsp`, `NOTES.md`, `INTEGRATION.md`, `LEARNINGS.md`, all pre-existing WAVs/exes,
all app code (`lib/`, `android/`, `test/`).
