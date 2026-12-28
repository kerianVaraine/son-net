# NOTES-cell.md — cell2 desktop refinement lab (new effective cell levels + tower sequence)

Date: 2026-12-25. Scope: only `faust/` artifacts created for this dispatch (`cell2_*.dsp`,
`harness_cell.cpp`, `gen/cell2_*`, `out/*cell2*`, `out/stats_cell2_*`, `out/mcp_cell2*`,
`out/verify_wav_cell2_powershell.txt`, this note). No app files, no `NOTES.md` / `INTEGRATION.md` /
`LEARNINGS.md`, no existing `.dsp`, no `harness.cpp` modes touched; `cell_pulsar_v3.dsp` and
`cell_membrane.dsp` were used read-only as references.

Goal: desktop reference renders of the cell layer at the **new effective cell staging** for a 3-tower
scene (~20 s, strongest tower changes ~10-11 s, raw strength 0.25 -> 0.60), for pulsar exc-c (in-DSP
smoothed copy) and struck membrane (sparse 147 -> 196 Hz), plus static matched-peak references, stats,
MCP second opinion, WAV re-parse.

**Status: PASS (desktop).** All 4 renders finite, non-clipping (`nonfinite=0`, `over1.0=0`), WAV
re-parse `ALL_WAV_OK=True`, MCP (WASM 44.1 kHz) reproduces both sequences to 4 decimals.

---

## 1. New effective cell staging (what the renders simulate)

Inputs from the integration dispatch: `strength01 = ((rssi + 120) / 60) ^ 0.6`, `trim = 1.3`,
gain staging documented below. (A 3-tower scene is driven by the strongest live cell only — both
pulsar and membrane take pitch/level from the strongest tower — so the 20 s scene is strongest
tower A LTE -> tower B NR at the tower change; the third tower is not sounded. Let `raw =
clamp((rssi + 120)/60, 0, 1)` be the old linear strength:)

| quantity | formula | raw 0.25 (rssi −105 dBm) | raw 0.60 (rssi −84 dBm) |
| :--- | :--- | ---: | ---: |
| strength01 | `raw ^ 0.6` | 0.435275 | 0.736022 |
| LEVEL | `clamp(strength01 * 1.3, 0, 1)` (pulsar `gain` slider max is 1) | **0.565858** | **0.956828** |
| pulsar `gain` zone | = LEVEL | 0.565858 | 0.956828 |
| membrane voice velocity | = LEVEL (assumed: same curve) | 0.565858 | 0.956828 |
| membrane trim (`trim.membrane`) | 1.3 | 1.3 | 1.3 |
| membrane effective mul `vg = velocity * trim` | `LEVEL * 1.3` | 0.735615 | 1.243877 |
| membrane effective DSP gain `0.8 * vg` | `0.8 * LEVEL * 1.3 = 1.04 * LEVEL` | **0.588492** | **0.995102** |
| static membrane matched ref | velocity 1.0 * trim 1.3 -> vg 1.3, eff. gain 0.8*1.3 = 1.04 | — | — |

`LEVEL` saturates at 1.0 for raw >= 0.6459 (rssi >= −81.2 dBm). At raw 0.60 it is still 0.9568.
All renders are **pre-master** (cell source gain 1.0, no master 0.8); the app's master 0.8 multiplies
both instruments identically, so relative levels are unchanged; absolute app peaks = 0.8 x the WAV
peaks below (static refs -> 0.40 peak; sequences -> 0.37 / 0.40).

Why these numbers:
- Pulsar: v3 at gain 0.7 gives peak 0.3666 at f0 55 scaled (NOTES §8.1). At LEVEL 0.956828 ->
  0.3666 * 0.956828/0.7 = **0.5011**. That is the "peak ~0.5" target; the f0 65 tower A at LEVEL
  0.565858 gives peak 0.3609 * 0.565858/0.7 = 0.2917 (matches the measured 0.2926 first-half peak).
- Membrane: `cell_membrane.dsp` is linear in `gain`; app output = internal 0.8 x voice velocity x
  trim. Rendering the DSP with the effective gain `0.8 * LEVEL * 1.3` (0.5885 / 0.9951, both <= 1 so
  inside the slider range) is sample-identical to the app's external velocity*trim multiplier.
  Static matched-peak ref: velocity 1.0 x trim 1.3 -> effective gain 1.04 (done in harness by
  rendering at gain 0.8 and multiplying samples by vg = 1.3) -> peak 0.3847 * 1.3 = **0.5001**,
  matching static pulsar peak 0.5011.
- **Handoff warning**: for membrane to land at these levels the app needs `velocity = LEVEL`
  (`clamp(raw^0.6 * 1.3, 0, 1)`) **and** `trim.membrane = 1.3` (net `vg = LEVEL * 1.3`, up to 1.3).
  If the app keeps a lower velocity mapping (e.g. old pad velocity 0.18..0.85 * curve) or does not
  apply the 1.3 trim, membrane will sit proportionally lower (e.g. velocity = strength01 with trim
  1.3 gives 0.736*1.3 = 0.957 -> peak 0.368 at 196 Hz, −2.7 dB below the target). Pulsar only needs
  `gain = LEVEL` (trim 1.3 included once).

---

## 2. Designs

### 2.1 `cell2_pulsar.dsp` — v3 exc-c + in-DSP smoothing on f0/formants/gains/level

Copy of `cell_pulsar_v3.dsp` (13 controls identical labels/ranges/inits, `exciter` default 2) plus
one new control and smoothing; **14 controls** (generated JSON diffed: `exciter, f0, formant1_freq,
formant1_gain, formant2_freq, formant2_gain, formant3_freq, formant3_gain, gain, noiseMix, outLP,
pulseWidth, q, smooth`; 0 in / 1 out).

- `smooth[unit:s]` init **1.5**, range 0.01..10, step 0.01; pole `pSm = ba.tau2pole(max(smooth,0.001))`.
- `si.smooth(pSm)` (same idiom as `wifi_additive.dsp`) applied to `f0, formant1_freq,
  formant2_freq, formant3_freq, formant1_gain, formant2_gain, formant3_gain, gain`.
  Smoothed frequencies clamped to safe floors only for the startup ramp from smoother state 0:
  `f0s >= 30`, `ff1s >= 100`, `ff2s >= 300`, `ff3s >= 800` Hz; gains/gain start at 0 (fade-in).
  `t60(f)` and `norm(f)` and the mode filters all use the smoothed frequencies, so level
  normalisation stays consistent while the vowel morphs. `q` is not smoothed (host constant 5).
- Exciter branches (0/1/2), breath, outLP logic unchanged from v3; `process` uses `gainS`.
- Startup behaviour: smoother state is 0, so the sequence fades/glides in from silence over ~1.5 s
  (windowed RMS −27.3 dBFS in second 1, steady −16.6 by 7-10 s). Good for the 20 s scene; for static
  levels use `cell_pulsar_v3.dsp` (or wait >5 s).
- **Integration caveat**: `faust_engine.cpp` already glides these 8 params host-side with
  `kPulsarSmoothTau = 1.5 s`. If this DSP is adopted with the host glide still active, the two
  one-poles cascade (effective tau ~3 s). Either set DSP `smooth = 0.01` and keep the host glide, or
  drop/zero the host glide and use `smooth = 1.5`.
- Format check: ee preset F2 2290 and F3 3010 are inside the v3 slider ranges (`ff2` max 3000,
  `ff3` max 4200), so no override issue; LTE ah at f0 65 scaled = 650 / 970.548 / 2172.603.

### 2.2 `cell2_membrane_seq.dsp` — self-contained 20 s sparse struck-membrane sequence

Same 6-mode clamped circular-membrane bank (`modeScale 0.13`, Bessel-zero ratios 1 / 1.593 / 2.136 /
2.295 / 2.653 / 2.917, brightness exponents, T60 factors) and same gate rising-edge noise-burst
exciter (T60 10 ms, HP 25 Hz, LP `400+4000*b^2`, x0.5) as `cell_membrane.dsp`, with an internal
schedule instead of an external gate. **6 controls**: `freqA` 147, `freqB` 196 (55..240), `decay`
2.5 s (0.1..8), `brightness` 0.6, `gainA` 0.58849, `gainB` 0.99510 (0..1, step 0.00001).

- Schedule derived from `t = ba.time / ma.SR`: 20 ms gate pulses at **0.8, 4.3, 7.8 s** (freqA 147 Hz,
  gainA = raw 0.25 effective gain 0.588492) and **11.3, 14.8, 18.3 s** (freqB 196 Hz, gainB = raw
  0.60 effective gain 0.995102); spacing 3.5 s; tower change `freq/gain` select at `t >= 11.0 s`.
- Strike times were chosen (0.02 s grid, spacing 3.4/3.5/3.6 s scan) so the six noise-burst
  realisations are representative rather than a lucky/hot draw. Measured per-strike peaks in the
  final sequence: 0.4020, 0.2368, 0.1365 (147 Hz) and 0.5012, 0.4971, 0.4437 (196 Hz) -> max 0.501.
- **Gotcha — membrane strike realisation spread (NOTES §7.2)**: narrow modes are excited by a
  different white-noise slice for every strike offset. On the same schedule, changing the first
  strike offset by 0.05 s moved the six-strike max peak between 0.48 and 1.11 (e.g. t0=0.50 -> max
  0.719, t0=0.55 -> max 1.106, t0=0.70 -> max 0.641, t0=0.80 -> max 0.501). Offsets were picked to
  show representative peaks; in the app per-strike peaks will still vary by several dB and can
  occasionally exceed the nominal 0.5 (up to ~0.8-1.0 before the ±0.95 limiter). The static
  `cell_membrane.dsp` render at trigger frame 2205 is the nominal realisations (0.4397 @147,
  0.3847 @196 at gain 0.8 -> 0.571/0.500 at gain 1.04).
- **Gotcha — float schedule boundary**: `t = ba.time / ma.SR` in float32 can make `t >= t0` true one
  sample later than `round(t0*SR)` for some t0 (that is why strike 2 peak is 0.1365 in the sequence
  vs 0.176 in an isolated `pre = round(t*SR)` scan; MCP and native agree exactly on the sequence
  file). Harmless; MCP's render matches the harness bit-statistically (4 decimals).

### 2.3 `harness_cell.cpp` — additive harness (existing `harness.cpp` untouched)

Four `-D` modes, one generated header each (generated classes all named `mydsp`, so one per exe):

| `-D` flag | includes | renders |
| :--- | :--- | :--- |
| `GEN_CELL2_PULSAR` | `gen/cell2_pulsar.cpp` | `out/cell2_pulsar_seq.wav` (20 s, in-DSP smoothing, tower change at 10 s = frame 441000) |
| `GEN_CELL2_MEMBRANE_SEQ` | `gen/cell2_membrane_seq.cpp` | `out/cell2_membrane_seq.wav` (20 s internal schedule) |
| `GEN_CELL2_STATIC_PULSAR` | `gen/cell_pulsar_v3.cpp` | `out/cell2_static_pulsar_f0_55.wav` (4 s, scaled 550/821.233/1838.356, gain = LEVEL(0.6) 0.956828) |
| `GEN_CELL2_STATIC_MEMBRANE` | `gen/cell_membrane.cpp` | `out/cell2_static_membrane_196.wav` (3 s, gain 0.8 x external vg 1.3, trigger frame 2205) |

Stats printed as before (peak/RMS/tail/dc/nonfinite/over1.0) + 1 s windowed RMS per sequence.
Sequence tower A = LTE ah: f0 65, F 730/1090/2440 x 65/73 = 650 / 970.548 / 2172.603, gains
1 / 0.55 / 0.25, raw 0.25. Tower B = NR ee: f0 73, F 270 / 2290 / 3010 x 73/73, gains 1 / 0.50 / 0.35,
raw 0.60. Common: q 5, noiseMix 0, exciter 2, pulseWidth 0.40, outLP 1200, smooth 1.5.

---

## 3. Results (44.1 kHz, 16-bit mono WAV)

### 3.1 Harness stats (`out/stats_cell2_*.txt`)

| file | dur | peak | RMS (dBFS) | tail 0.5 s | dc | nonfinite / over1.0 |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| `cell2_pulsar_seq.wav` | 20.00 s | 0.4619 (−6.71 dBFS) | 0.1897 (−14.44) | −12.10 dBFS | −0.00003 | 0 / 0 |
| `cell2_membrane_seq.wav` | 20.00 s | 0.5012 (−6.00) | 0.0397 (−28.02) | −52.53 dBFS | 0.00000 | 0 / 0 |
| `cell2_static_pulsar_f0_55.wav` | 4.00 s | 0.5011 (−6.00) | 0.2514 (−11.99) | −11.99 dBFS | −0.00001 | 0 / 0 |
| `cell2_static_membrane_196.wav` | 3.00 s | 0.5001 (−6.02) | 0.0596 (−24.50) | −76.14 dBFS | 0.00000 | 0 / 0 |

Pulsar sequence 1 s window RMS (dBFS): −27.3 −20.9 −18.6 −17.5 −17.1 −16.8 −16.7 −16.7 −16.6 −16.6
| −15.1 −13.5 −12.8 −12.4 −12.3 −12.2 −12.1 −12.1 −12.1 −12.1. Steady segment 6-10 s: peak 0.2926,
RMS 0.1472 (−16.64 dBFS); steady 16-20 s: peak 0.4619, RMS 0.2480 (−12.11 dBFS). In-DSP smoothing
gives a ~4 s glide at the 10 s tower change (level +4.6 dB, pitch 65 -> 73, ah -> ee vowel morph);
no jumps, fade-in from 0 at t=0.

Membrane sequence 1 s window RMS (dBFS): −24.2 −27.6 −52.0 −76.0 −28.9 −45.8 −69.9 −34.0 −37.3 −61.5
−85.5 −18.3 −35.2 −59.3 −23.5 −26.9 −51.1 −75.1 −25.9 −43.2. Strikes 0.8/4.3/7.8 s (147 Hz) peaks
0.4020 / 0.2368 / 0.1365; strikes 11.3/14.8/18.3 s (196 Hz) peaks 0.5012 / 0.4971 / 0.4437. Group
0-10.6 s peak 0.4020, RMS −31.53 dBFS; group 10.6-20 s peak 0.5012, RMS −25.91 dBFS.

### 3.2 MCP second opinion (`out/mcp_cell2.txt`, raw JSON in `out/mcp_cell2_*_render.json`)

WASM engine, `--sr 44100`, same params / `--at 441000` tower change for pulsar; membrane render uses
the DSP's own internal schedule. All `clipped=0 nonFinite=0`.

| file | harness peak / RMS | MCP peak / RMS | MCP dominant Hz | MCP centroid Hz |
| :--- | :--- | :--- | ---: | ---: |
| `cell2_pulsar_seq` | 0.4619 / 0.1897 | 0.461858 / 0.189693 | 64.6 (time-avg; final 4 s steady is 73 Hz) | 513.3 |
| `cell2_membrane_seq` | 0.5012 / 0.0397 | 0.501191 / 0.039734 | 148.0 | 153.4 |
| static pulsar f0 55 scaled (v3) | 0.5011 / 0.2514 | 0.501067 / 0.251365 | 53.8 | 275.8 |
| static membrane 196 (gain 0.8 ref) | 0.3847 / 0.0458 | 0.384668 / 0.045814 | 196.5 | 211.5 |

Static membrane matched-peak file is that gain-0.8 render x 1.3 (same spectrum: dominant 196.5,
centroid 211.5). Note MCP dominant on pulsar seq is the whole-file FFT peak (the 65 Hz tower-A line
is present for ~10 s, the 73 Hz tower-B line only ~5 s at steady state -> 64.6 Hz wins the 20 s
window); the steady-state level/spectrum is verified by tail RMS (−12.10 vs static −11.99 dBFS).

### 3.3 WAV re-parse (`out/verify_wav_cell2_powershell.txt`)

PowerShell RIFF parse (offsets per spec: fmt at 20, data tag 36, PCM at 44): all 4 files
RIFF/WAVE, fmt PCM=1, mono, 44100 Hz, 16-bit, expected frame counts (882000 / 882000 / 176400 /
132300), data size matches file length, non-zero samples, peak < 1, no clipped int16. Peaks/RMS match
harness to 4 decimals: `ALL_WAV_OK=True`.

---

## 4. Loudness / staging analysis (membrane vs pulsar)

- **Peak-matched at ~0.5**: pulsar static 0.5011 vs membrane static 0.5001; pulsar strong-tower
  sequence peak 0.4619 vs membrane sequence max 0.5012. Both are finite, ~6 dB below full scale.
- **RMS is NOT matched**: pulsar sequence RMS −14.44 dBFS vs membrane sequence −28.02 dBFS
  (**13.6 dB lower**); steady strong-tower pulsar RMS −12.11 vs membrane strong group −25.91
  (**13.8 dB lower**); static refs pulsar −11.99 vs membrane −24.50 (**12.5 dB lower**). Cause:
  membrane is transient — 6 strikes with T60 2.5 s over 3.5 s spacing (duty < 1), whereas pulsar is
  a continuous 4-line sine sum; membrane crest factor is ~10x higher per strike. Matching integrated
  RMS would require ~4.8x membrane gain (peak 2.4 -> clipping, impossible without limiting).
  So "loudness-comparable" in the renders is done by **matching peak ~0.5** (also the headroom-safe
  criterion), not RMS; expect membrane to sound quieter in integrated level, louder per transient.
  If the ear wants more membrane presence in the mix, raise `trim.membrane` from 1.3 toward
  ~1.6-2.0 (peaks scale linearly: 196 Hz static -> 0.62-0.77; watch hot noise realisations and the
  app ±0.95 limiter); until then keep membrane as sparse accent under the pulsar bed, or accept the
  quiet drum character.
- Size of the raise: vs the **old app staging** (pulsar level = raw*0.5: 0.125 / 0.30) the new LEVEL
  0.566 / 0.957 is **+13.1 dB / +10.1 dB**; membrane vs old pad velocity ~0.29 / 0.52 x trim 1.0 ->
  new vg 0.736 / 1.244 is roughly **+8 dB / +7.5 dB**. Vs the **v3 desktop static renders** (pulsar
  gain 0.7, membrane gain 0.8): weak-tower settings are 1.9 dB (pulsar) / 2.7 dB (membrane) *lower*,
  strong-tower settings are +2.7 dB (pulsar) / +1.9 dB (membrane) *higher*; static membrane ref
  (vg 1.3 vs 1.0) is +2.3 dB. Pulsar at the strong tower is now clearly audible; membrane strikes
  at strong tower peak ~0.5 but each strike is short.

---

## 5. Recommendation (membrane vs pulsar vs both in app; selector already exists)

- **Keep both in the app selector** — they occupy different roles and the selector already exists.
- **Pulsar (exc-c) is the stronger continuous bed at the new staging**: −14.4 dBFS over the scene
  (−12 dBFS strong tower), peak 0.46, clean pitch/vowel/level morph at the tower change, centroid
  ~513 Hz over the morph (low static centroid ~276-325 Hz at f0 55/65). It will be clearly audible
  under BLE; risk is it may now be too present/static-pure on long towers (pure sine lines) — the
  level/trim curve or `noiseMix` can tame it.
- **Membrane is the character/accent layer**: peak-matched 0.50 but 13.6 dB lower RMS, centroid
  ~150 Hz, sparse 3.5 s hits gliding 147 -> 196 Hz on the tower change, and strike peaks vary with
  noise realisation. At current trim 1.3 it is a quiet heartbeat, not a bed; raise trim (~1.6-2.0)
  if the ear wants it to sit closer to pulsar loudness. Its low integrated level also means it
  won't mask BLE/WiFi.
- **If forced to choose one**: choose **pulsar** for continuous cell presence at the new level
  (the user's earlier favorite "best of pulsars, but quiet" is fixed by the raise; confirm by ear
  that the pure-line exc-c character at ~−12 dBFS isn't fatiguing); choose **membrane** if the goal
  is a sparse organic pulse and quiet background is desired (then raise trim to taste).
- App integration notes: (a) if adopting `cell2_pulsar.dsp`, set `smooth = 1.5` and remove/zero the
  host `kPulsarSmoothTau` glide (or keep host glide and set `smooth = 0.01`); (b) membrane parity
  needs `velocity = LEVEL` and `trim.membrane = 1.3`; (c) both are pre-master; at master 0.8 peaks
  are 0.40 (static), 0.37-0.40 (sequences) — safe under the ±0.95 limiter.

---

## 6. Listening order (short list)

1. `out/cell2_pulsar_seq.wav` — 20 s 3-tower scene, exc-c: LTE ah f0 65 (raw 0.25, LEVEL 0.566)
   fade-in, then at 10 s glides over ~4 s to NR ee f0 73 (raw 0.60, LEVEL 0.957). Judge: is the new
   pulsar level right, and does the tower change read as pitch+vowel+level morph without clicks?
2. `out/cell2_membrane_seq.wav` — same scene as sparse strikes: 147 Hz at 0.8/4.3/7.8 s (weak tower)
   then 196 Hz at 11.3/14.8/18.3 s (strong tower), decay 2.5 s, brightness 0.6, peak-matched to
   pulsar (~0.50 at strong tower). Judge: character/level relationship vs file 1; is it too quiet in
   RMS (then raise membrane trim) or right as accent?
3. `out/cell2_static_pulsar_f0_55.wav` then `out/cell2_static_membrane_196.wav` — static matched-peak
   A/B (both peaks 0.50, RMS −11.99 vs −24.50 dBFS) for direct timbre/loudness comparison at the
   same peak headroom. (If you only want one more file: `cell2_static_membrane_196.wav`.)

---

## 7. Commands (PowerShell 7, from `faust/`)

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
foreach ($n in "cell2_pulsar","cell2_membrane_seq") {
  & $faust -lang cpp -json -o "gen/$n.cpp" "$n.dsp"      # exit 0 each
  if (Test-Path "$n.dsp.json") { Move-Item -Force "$n.dsp.json" gen\ }   # JSON lands beside .dsp
}
g++ -O2 -std=c++17 -DGEN_CELL2_PULSAR          harness_cell.cpp -o out/harness_cell2_pulsar.exe
g++ -O2 -std=c++17 -DGEN_CELL2_MEMBRANE_SEQ    harness_cell.cpp -o out/harness_cell2_membrane_seq.exe
g++ -O2 -std=c++17 -DGEN_CELL2_STATIC_PULSAR   harness_cell.cpp -o out/harness_cell2_static_pulsar.exe
g++ -O2 -std=c++17 -DGEN_CELL2_STATIC_MEMBRANE harness_cell.cpp -o out/harness_cell2_static_membrane.exe
./out/harness_cell2_pulsar.exe           out | Tee-Object out/stats_cell2_pulsar.txt
./out/harness_cell2_membrane_seq.exe     out | Tee-Object out/stats_cell2_membrane_seq.txt
./out/harness_cell2_static_pulsar.exe    out | Tee-Object out/stats_cell2_static_pulsar.txt
./out/harness_cell2_static_membrane.exe  out | Tee-Object out/stats_cell2_static_membrane.txt

# MCP second opinion (WASM, 44.1 kHz; full commands + results in out/mcp_cell2.txt)
$cli = "$env:USERPROFILE\.config\opencode\faust-agent-kit\packages\faust-mcp\src\cli.js"
node $cli compile cell2_pulsar.dsp
node $cli compile cell2_membrane_seq.dsp
node $cli render cell2_pulsar.dsp --sr 44100 --seconds 20 --param smooth=1.5 --param q=5 --param noiseMix=0 `
  --param exciter=2 --param pulseWidth=0.4 --param outLP=1200 --param f0=65 --param formant1_freq=650 `
  --param formant2_freq=970.548 --param formant3_freq=2172.603 --param formant1_gain=1 --param formant2_gain=0.55 `
  --param formant3_gain=0.25 --param gain=0.565858 --at 441000 f0=73 --at 441000 formant1_freq=270 `
  --at 441000 formant2_freq=2290 --at 441000 formant3_freq=3010 --at 441000 formant1_gain=1 `
  --at 441000 formant2_gain=0.5 --at 441000 formant3_gain=0.35 --at 441000 gain=0.956828
node $cli render cell2_membrane_seq.dsp --sr 44100 --seconds 20

# WAV re-parse: PowerShell RIFF check -> out/verify_wav_cell2_powershell.txt (ALL_WAV_OK=True)
```

## 8. Gotchas / reusable learnings

- Pulsar sequence MCP vs harness: use `--sr 44100` and change params with `--at 441000 ...`
  (10 s = 441000 frames exactly; harness renders 10*SR frames then updates zones, same boundary).
  Both agree to 4 decimals (peak 0.461858 / 0.4619; RMS 0.189693 / 0.1897) and membrane seq agrees
  likewise (0.501191 / 0.5012; 0.039734 / 0.0397).
- In-DSP smoothing (`si.smooth(ba.tau2pole(tau))`) state starts at 0: static refs should not use the
  smoothed DSP unless pre-rolled; frequencies need startup floor clamps or they ramp from 0 Hz.
  If host already has a one-pole glide on the same controls, the taus cascade.
- Membrane strike peak is realisation-dependent (noise burst slice at each trigger time): a 0.05 s
  offset change moved the 6-strike max from 0.48 to 1.11; pick representative offsets for demo, and
  leave app headroom. Internal schedule based on `ba.time / ma.SR` (float) can fire 1 sample late
  vs integer frame rounding; identical in native/MCP so not a mismatch source.
- WAV verify PowerShell: `[IO.File]::ReadAllBytes("relative\path")` resolves against the .NET
  process CWD, not the tool `workdir`; use an absolute path or `Join-Path (Get-Location)`.
- `cell2_pulsar.dsp` control count 14 (v3 13 + `smooth`); generated C++ header-only classes all
  named `mydsp`, so compile one generated header per harness executable (existing pattern).

## 9. Proposed LEARNINGS entry (text only; LEARNINGS.md NOT edited)

```
## 2026-12-25 - cell2 desktop renders: new cell staging + in-DSP smoothing + membrane realisation spread
Symptom/problem: need desktop reference renders of cell pulsar (exc-c) and struck membrane at the
new cell staging (strength01=((rssi+120)/60)^0.6, trim 1.3) with tower-change sequences.
Fix/workaround:
- Staging used: raw=(rssi+120)/60; strength01=raw^0.6; LEVEL=clamp(strength01*1.3,0,1) (clamp at raw>=0.646).
  raw 0.25 -> strength01 0.4353, LEVEL 0.5659; raw 0.6 -> 0.7360, LEVEL 0.9568.
  Pulsar gain=LEVEL (static f0 55 scaled at 0.9568 -> peak 0.5011). Membrane velocity=LEVEL, trim=1.3,
  effective DSP gain=0.8*LEVEL*1.3 = 0.5885/0.9951 (linear in gain; static matched peak: velocity 1.0 x
  trim 1.3 -> gain 1.04 -> peak 0.5001). Membrane needs velocity=LEVEL AND trim 1.3 to match peak 0.5.
- cell2_pulsar.dsp = v3 copy + smooth[unit:s] control (default 1.5, 0.01..10) + si.smooth(ba.tau2pole)
  on f0/F1..F3/formant gains/output gain; floors f0>=30,F1>=100,F2>=300,F3>=800 for startup-from-0;
  t60/norm use smoothed freqs. 14 controls. If host glide (kPulsarSmoothTau 1.5 s) also active the taus
  cascade (~3 s): set DSP smooth=0.01 or remove host glide.
- cell2_membrane_seq.dsp = cell_membrane bank + internal schedule 0.8/4.3/7.8 s @147 (gainA 0.58849) and
  11.3/14.8/18.3 s @196 (gainB 0.99510), tower select t>=11 s, 6 controls. Strike offsets chosen for
  representative noise realisations: per-strike peak 0.40/0.24/0.14 then 0.50/0.50/0.44; t0 offset scan
  showed six-strike max peak 0.48..1.11 over 0.5..1.0 s (realisation spread §7.2). MCP/native at 44.1k
  match to 4 decimals (pulsar seq peak 0.4619 RMS 0.1897; membrane seq peak 0.5012 RMS 0.0397).
- Peak-matched at ~0.5 but integrated RMS gap 13.6 dB (pulsar -14.44 vs membrane -28.02 dBFS): raise
  trim.membrane (e.g. 1.6-2.0) if more membrane presence wanted; matching RMS exactly would need peak ~2.4.
- Harness: new harness_cell.cpp modes -DGEN_CELL2_{PULSAR,MEMBRANE_SEQ,STATIC_PULSAR,STATIC_MEMBRANE};
  harness.cpp untouched; gen/cell2_*.cpp/.dsp.json; out/*cell2*, stats_cell2_*, mcp_cell2*, verify_wav_cell2*.
- PowerShell WAV check: [IO.File]::ReadAllBytes(relative) uses .NET CWD not tool workdir -> absolute path.
Applies to: cell amplitude staging in app integration, future cell2 renders, membrane trim tuning by ear.
```
