# NOTES-ble.md — BLE sound-design refinement lab (desktop-only, 2026-12-25)

Scope: desktop-only Faust SOUND DESIGN lab for BLE. Nothing in the app (`lib/`, `android/`, `faust/ble_bar*.dsp`,
`faust/harness.cpp`, `NOTES.md`, `INTEGRATION.md`, `LEARNINGS.md`) was edited; every new artifact is additive
(`ble2_*.dsp`, `harness_ble.cpp`, `gen/ble2_*`, `out/*ble2*`, this file). Step 0: `adb devices` → `<device-serial> device`
(phone attached, not used — nothing to install/test for a desktop lab).

**Status: PASS.** Native compile clean, controls 7/7 vs intended (native + MCP), MCP aligned renders match the
native harness probes exactly, 16/16 new WAVs re-parsed OK, `pitchdrop` at 0 st is byte-identical to `ble_bar2`
marimba (SHA-256), pitch glide measured from the WAVs matches theory.

---

## 1. Files added

```
faust/ble2_pitchdrop.dsp                 BLE bar variant: ble_bar2 + strike pitch envelope (7 controls)
faust/ble2_fm.dsp                        FM bell/marimba 2-op alternative (7 controls)
faust/harness_ble.cpp                    additive BLE sequence/probe harness (-DGEN_BAR2/-DGEN_PITCHDROP/-DGEN_FM)
faust/gen/ble2_pitchdrop.cpp, .dsp.json  native generated C++ + UI JSON
faust/gen/ble2_fm.cpp, .dsp.json         native generated C++ + UI JSON
faust/out/harness_ble_{bar2,pitchdrop,fm}.exe
faust/out/ble2_seq_*.wav (7)             ~13.17 s 90 bpm strike sequences (§3)
faust/out/ble2_pitchdrop_330_pd{0,4,7,12}.wav, ble2_fm_{220,330,440}.wav, ble2_fm_330_idx_{low,high}.wav (9 probes)
faust/out/stats_ble2_{bar2,pitchdrop,fm}.txt       harness stats lines
faust/out/mcp_compile_ble2_{pitchdrop,fm}.txt      MCP compile output (JSON)
faust/out/mcp_ble2.txt, out/mcp_ble2_run.mjs       MCP aligned render matrix (dominant/centroid/decay)
faust/out/ble2_controls_diff.txt, out/ble2_controls_diff.mjs   JSON controls diff vs intended (native + MCP)
faust/out/verify_wav_ble2.txt, out/verify_wav_ble2.mjs         independent WAV re-parse
faust/out/ble2_pitch_track.txt, out/analyze_ble2_pitch.mjs     windowed autocorrelation pitch-glide proof
```

---

## 2. Designs

### 2.1 `ble2_pitchdrop.dsp` — bar2 + strike pitch drop (chiptune/blip "peow")

Copy of `ble_bar2.dsp` (identical material tables, brightness exponents, exciter, `modeScale`, 0.45·SR clamp)
plus one control and an 80 ms pitch envelope shared by all modes:

```
pitchDrop  = hslider("pitchDrop[unit:st]", 4, 0, 12, 0.01);   // 0 = off (== ble_bar2), default 4
trigger    = gate > gate';
dropEnv    = trigger : + ~ *(exp(-6.9078 / (0.08 * ma.SR))); // 1 at strike -> T60 80 ms
bend       = 2.0 ^ (pitchDrop * dropEnv / 12.0);
mf(r)      = min(freq * bend * r, 0.45 * ma.SR);              // same bend on every mode ratio
```

- The bend multiplies **all** mode ratios (the bar glides as one inharmonic-free structure, like tape/Doppler
  bend; bending only the fundamental would detune modes 2–5 against it during the 80 ms). `pm.modeFilter` takes
  a per-sample `freq` signal (its own library test does freq modulation), so the glide is smooth with no steps.
- Envelope shape: 20 ms → 0.178 of the offset, 40 ms → 0.032, 60 ms → 0.006, 80 ms → 0.001 (settled). At +7 st
  that is 495 Hz → 330 Hz in the first ~60 ms; at +12 st 660 → 330 Hz.
- Controls (7/7): `freq` 330 (80..1200), `decay` 0.9 (0.05..4), `brightness` 0.6 (0..1), `pitchDrop` **4**
  (0..12 st), `gate` 0, `gain` 0.8, `material` 0 (0..2). Everything else = bar2 defaults (marimba material 0).
- **Identity at 0 st**: `bend = 1.0` exactly, so the output is sample-for-sample `ble_bar2` marimba:
  `ble2_pitchdrop_330_pd0.wav` SHA-256 = `bar2_marimba_330.wav` (`f25bcfd83456e8ba…`), and
  `ble2_seq_pitchdrop_0st.wav` = `ble2_seq_bar2_marimba.wav` (`c37a82a8eddb7a99…`).

### 2.2 `ble2_fm.dsp` — 2-operator FM bell/marimba

```
trigger = gate > gate';
ampEnv  = trigger : + ~ *(exp(-6.9078 / (decay * SR)));                 // amplitude T60 = decay
modEnv  = trigger : + ~ *(exp(-6.9078 / (decay*modDecay * SR)));        // index T60 = decay*modDecay
counter = 1 : + ~ *(1 - trigger); since = counter - 1;                  // samples since strike (as classic_ping)
pc  = frac(since * freq / SR);   phm = frac(since * freq * ratio / SR); // phases restart at 0 each strike
fMod = freq * max(ratio, 0.5);
maxIdx = min(6.0, max(0.0, 0.45*SR/fMod - 1.0));                        // Carson guard: (idx+1)*fMod <= 0.45*SR
idx = brightness * maxIdx * modEnv;
process = sin(2*PI*pc + idx * sin(2*PI*phm)) * ampEnv * 0.85 * gain;
```

- `brightness` = peak FM index (0 = pure sine), `decay` = carrier amplitude T60 (same slider as bar),
  `modDecay` = index-envelope T60 as a fraction of decay (fast mod decay = marimba-like strike transient into
  a clean tail; near 1 = metallic bell where sidebands ring with the carrier), `ratio` = modulator/carrier
  (3.5 = inharmonic bell default; 4.0 → marimba-ish 1:4; integers → harmonic).
- Both oscillator phases restart on the gate rising edge (same edge-trigger protocol as the bar), so every
  strike is identical regardless of inter-strike time — no phase drift between sequence hits.
- **Nyquist guard**: Carson sidebands of an FM pair live in `(idx+1)·f_mod`; the index is capped so that stays
  ≤ 0.45·SR, with a peak index of 6 at lower notes (covers `freq` up to 1200 and ratio 8 without folding).
- **Loudness vs bar** (single strike, gain 0.8, decay 0.9, brightness 0.6, 330 Hz): FM peak 0.675 / RMS 0.0776
  (−22.2 dBFS) vs bar2 marimba 0.677 / 0.0668 (−23.5 dBFS) → peak matched, RMS +1.3 dB (FM carrier is a clean
  decaying sine, bar has a noise-strike transient). `fmLevel = 0.85` was tuned for that peak match (0.9 gave
  0.715). In the peak-normalised sequences FM has the higher RMS (0.125 vs 0.093) — a merge trim of ~0.85–0.9
  on the FM voice would equalise RMS if wanted.
- Controls (7/7): `freq` 330 (80..1200), `decay` 0.9 (0.05..4 s), `brightness` 0.6 (0..1), `ratio` 3.5
  (0.5..8), `modDecay` 0.35 (0.05..1), `gate` 0, `gain` 0.8.

---

## 3. Sequence renders (90 bpm, 4 bases, simulated RSSI velocity)

`harness_ble.cpp` (additive; `harness.cpp` untouched and not rebuilt):

- **Grid**: 90 bpm → beat = 29400 samples exactly at 44.1 kHz. 16 beats (4 bars × 4) rooted at **220 / 330 /
  440 / 660 Hz** (bar 0..3), pitches on minor-pentatonic ratios {1, 6/5, 4/3, 3/2, 9/5, 2} × root (highest note
  660 × 9/5 = 1188 Hz, inside the 1200 Hz slider max). 22 strikes (5+6+5+6 per bar) with some 8th-note off-beats,
  + 2.5 s tail → **580650 frames = 13.17 s** each.
- **Per-strike velocity = simulated RSSI** via the app's mapper BLE formula (`lib/core/mapper.dart`):
  `strength = clamp((rssi+95)/60)`, `activity = clamp(rate/4)`, `activityFactor = 0.8 + 0.2·activity`,
  `velocity = clamp((0.06 + 0.89·strength^1.5)·activityFactor, 0.03, 1)`. Fixed 22-entry RSSI/rate table
  (-42 … -82 dBm, 1.5 … 8 ads/s) reused for every sequence → velocities **0.131 … 0.799** (same loudness
  contour across timbres, ~15 dB strike-to-strike spread). Values are printed on each `seq …` stats line.
- **Voicing mirrors the app**: DSP `gain` = 0.8 (`kBaseGain`), velocity applied as a 5 ms linear ramp envelope on
  each strike (`kAttackSeconds`), each strike rendered on its own Engine (like the 8-voice pool) and summed.
- **Realisation spread**: per-strike trigger pre-roll = `2205 + (strikeIndex·977) % 4500` samples, so each
  strike's 6 ms noise burst is a different slice of `no.noise` (like a running voice pool / real noise
  excitation); deterministic and identical across all sequences.
- **Peak normalisation**: 5 ms edge fades, then each sequence is scaled to peak **0.85** (< 0.9, no clipping).
  Raw (pre-norm) peak and scale factor are printed so intrinsic loudness stays documented.

### 3.1 Sequence stats (44.1 kHz, 16-bit mono; all `nonfinite=0`, `over1.0=0`, `dc≈0`; `out/stats_ble2_*.txt`)

| file (out/) | raw peak | norm × | final peak | RMS dBFS | tail 0.5 s dBFS | settings |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| `ble2_seq_bar2_marimba.wav` (ref) | 0.7761 | 1.0952 | 0.8500 | −20.66 | −194.57 | material 0, decay 0.9, bri 0.6 |
| `ble2_seq_bar2_vibraphone.wav` | 0.8405 | 1.0114 | 0.8500 | −17.95 | −102.36 | material 1 |
| `ble2_seq_bar2_metal.wav` | 0.6513 | 1.3051 | 0.8500 | −18.85 | −126.81 | material 2 |
| `ble2_seq_pitchdrop_0st.wav` | 0.7761 | 1.0952 | 0.8500 | −20.66 | −194.57 | pitchDrop 0 (== ref, SHA equal) |
| `ble2_seq_pitchdrop_7st.wav` | 0.8026 | 1.0590 | 0.8500 | −22.81 | −205.67 | pitchDrop 7 st |
| `ble2_seq_fm_index_low.wav` | 0.5213 | 1.6304 | 0.8500 | −18.07 | −195.20 | brightness 0.20, ratio 3.5, modDecay 0.35 |
| `ble2_seq_fm_index_high.wav` | 0.5190 | 1.6379 | 0.8500 | −18.03 | −195.16 | brightness 0.90 |

Raw-peak reading: at the app's real voicing (gain 0.8, velocity ≤ 0.8) bar sequences reach 0.65–0.84 raw;
FM sequences 0.52 raw because its clean decaying sines overlap coherently less than the bar's ringing tails,
even though a single FM strike peaks the same as a bar strike (0.675 vs 0.677, §2.2).

### 3.2 Single-strike probes (2.50 s, pre-roll 2205, gate 2205→3087, gain 0.8)

| file (out/) | peak | RMS dBFS | tail 0.5 s | MCP aligned peak / RMS | MCP dom / centroid Hz | desc. centroid Hz | decay:30 s |
| :--- | ---: | ---: | ---: | :--- | :--- | ---: | ---: |
| `ble2_pitchdrop_330_pd0.wav` | 0.6766 | −23.51 | −146.54 | 0.6766 / 0.0668 | 331.1 / 331.4 | 354.1 | 0.46 |
| `ble2_pitchdrop_330_pd4.wav` | 0.7433 | −25.02 | −148.26 | 0.7433 / 0.0561 | 331.1 / 331.4 | 395.9 | 0.45 |
| `ble2_pitchdrop_330_pd7.wav` | 0.7207 | −26.21 | −149.88 | 0.7207 / 0.0489 | 331.1 / 333.5 | 457.9 | 0.43 |
| `ble2_pitchdrop_330_pd12.wav` | 0.6802 | −28.31 | −152.11 | 0.6802 / 0.0384 | 331.1 / 332.9 | 470.3 | 0.42 |
| `ble2_fm_220.wav` | 0.6773 | −22.20 | −145.23 | — | 220.7 / 227.1 (MCP 220) | 749.1 | 0.45 |
| `ble2_fm_330.wav` | 0.6753 | −22.20 | −145.23 | 0.6753 / 0.0776 | 331.1 / 335.0 | 1124.1 | 0.46 |
| `ble2_fm_440.wav` | 0.6774 | −22.20 | −145.23 | — | 438.7 / 454.1 (MCP 440) | 1499.1 | 0.46 |
| `ble2_fm_330_idx_low.wav` | 0.6786 | −22.20 | −145.23 | 0.6786 / 0.0776 | 331.1 / 335.0 | 465.5 | 0.46 |
| `ble2_fm_330_idx_high.wav` | 0.6779 | −22.20 | −145.23 | 0.6779 / 0.0776 | 331.1 / 335.0 | 1644.3 | 0.46 |

(`pd0` probe SHA equals `bar2_marimba_330.wav`.) MCP matrix incl. bar2 materials at 330 Hz is in
`out/mcp_ble2.txt`: bar2 vibraphone 0.5551/0.0869, centroid 368.3, decay:30 0.91, last>−60 1.84 s; metal
0.6661/0.0748, centroid 408.0, decay:30 0.71, last>−60 1.44 s; marimba 0.6766/0.0668, centroid 331.4,
decay:30 0.46, last>−60 0.93 s. All MCP renders `clipped=0 nonFinite=0`.

Reading the FM MCP columns: the steady-state `centroidHz` (335) sits at the carrier because sidebands exist only
during the fast `modDecay` transient; the decay-windowed `describe.centroid` separates the index settings
clearly: **465.5 Hz (index 0.2) → 1124.1 Hz (0.6) → 1644.3 Hz (0.9)** at 330 Hz, so `brightness` really is the
brightness/index control. Pitchdrop `describe.centroid` rises 354 → 396 → 458 → 470 Hz with pd 0/4/7/12 (the
glide's spectral spread) while the settled dominant stays 331.1 Hz.

### 3.3 Pitch-glide proof (`out/ble2_pitch_track.txt`, windowed autocorrelation on the probe WAVs)

Fundamental (Hz) per window after the trigger at 330 Hz (measured vs theory `330·2^(pd·exp(−ln1000·t/0.08)/12)`):

| pd | 0–10 ms | 10–20 ms | 20–30 ms | 30–40 ms | 40–60 ms | 60–80 ms | 80–100 ms | 500–1000 ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0 st | 331.7 | 331.7 | 330.5 | 329.9 | 330.5 | 329.2 | 329.2 | 330.1 |
| 4 st | 383.4 (385.5) | 353.7 (352.3) | 340.8 (339.2) | 336.4 (333.9) | 333.4 (331.2) | 332.0 (330.2) | 330.6 (330.0) | 329.9 |
| 7 st | 426.7 (433.6) | 368.2 (370.1) | 345.0 (346.3) | 335.9 (336.8) | 331.5 (332.0) | 329.7 (330.4) | 330.5 (330.1) | 330.3 |
| 12 st | 521.6 (528.5) | 402.7 (401.8) | 360.7 (358.5) | 343.8 (341.7) | 334.0 (333.5) | 329.9 (330.6) | 329.2 (330.1) | 330.2 |

(parentheses = mean theory over the window; early windows span a steep glide so they read slightly under the
midpoint value — the envelope is confirmed, settled by ~80–100 ms in every case.)

---

## 4. Commands (PowerShell 7, from `<home>\aiShit\son-net\faust`)

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
& $faust -lang cpp -json -o gen/ble2_pitchdrop.cpp ble2_pitchdrop.dsp   # exit 0
& $faust -lang cpp -json -o gen/ble2_fm.cpp ble2_fm.dsp                 # exit 0
Move-Item -Force ble2_pitchdrop.dsp.json, ble2_fm.dsp.json gen/         # JSON lands beside the .dsp
g++ -O2 -std=c++17 -DGEN_BAR2      harness_ble.cpp -o out/harness_ble_bar2.exe
g++ -O2 -std=c++17 -DGEN_PITCHDROP harness_ble.cpp -o out/harness_ble_pitchdrop.exe
g++ -O2 -std=c++17 -DGEN_FM        harness_ble.cpp -o out/harness_ble_fm.exe
./out/harness_ble_bar2.exe      out | Tee-Object out/stats_ble2_bar2.txt
./out/harness_ble_pitchdrop.exe out | Tee-Object out/stats_ble2_pitchdrop.txt
./out/harness_ble_fm.exe        out | Tee-Object out/stats_ble2_fm.txt

# MCP second opinion (faust-mcp 0.3.1 CLI, WASM engine)
$cli = "$env:USERPROFILE\.config\opencode\faust-agent-kit\packages\faust-mcp\src\cli.js"
node $cli compile ble2_pitchdrop.dsp > out/mcp_compile_ble2_pitchdrop.txt   # ok=true 0 in / 1 out / 7 controls
node $cli compile ble2_fm.dsp        > out/mcp_compile_ble2_fm.txt          # ok=true 0 in / 1 out / 7 controls
node out/mcp_ble2_run.mjs      # 12 aligned renders -> out/mcp_ble2.txt (see §3.2; matches native probes)
node out/ble2_controls_diff.mjs # controls diff vs intended (native + MCP) -> out/ble2_controls_diff.txt
node out/verify_wav_ble2.mjs    # independent WAV re-parse (RIFF header + PCM stats vs stats lines) -> out/verify_wav_ble2.txt
node out/analyze_ble2_pitch.mjs # windowed autocorrelation pitch glide -> out/ble2_pitch_track.txt
```

MCP aligned render form used for every comparison (matches the harness probe trigger frame 2205 = 0.05 s):
`node $cli render <file>.dsp --param ... --sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0 --seconds 2.5 --describe centroid,decay:30`

---

## 5. Gates (all PASS)

| gate | result |
| :--- | :--- |
| native compile | `ble2_pitchdrop.dsp`, `ble2_fm.dsp` exit 0, 0 in / 1 out; generated C++ in `gen/` |
| JSON controls vs intended | native 7/7 + MCP 7/7 for both files, missing=[] extra=[] mismatch=[] (`out/ble2_controls_diff.txt`, `CONTROLS_DIFF_ALL_OK=true`) |
| MCP compile | `ok: true`, 0 in / 1 out, 7 controls each (`out/mcp_compile_ble2_*.txt`) |
| MCP render alignment | pitchdrop pd7: MCP 0.7207 / 0.0489 = harness probe 0.7207 / 0.0489; FM 330 default: MCP 0.6753 / 0.0776 = harness 0.6753 / 0.0776; further MCP renders 220/440, idx low/high, pd 0/4/12 all match the harness probes to 4 decimals; `clipped=0 nonFinite=0` |
| WAV re-parse | 16 files (7 seq × 580650 frames = 13.17 s, 9 probes × 110250 = 2.50 s): RIFF/`fmt `/`data`, PCM=1, mono, 44100, 16-bit, byte length, non-zero, peak<1, over1.0=0, peak/RMS equal to harness stats; `ALL_WAV_OK=true` (`out/verify_wav_ble2.txt`) |
| identity at 0 st | `ble2_seq_pitchdrop_0st.wav` == `ble2_seq_bar2_marimba.wav` (SHA-256 `c37a82a8eddb7a99…`); `ble2_pitchdrop_330_pd0.wav` == `bar2_marimba_330.wav` (`f25bcfd83456e8ba…`) |
| pitch envelope | WAV autocorrelation trajectory matches theory, settled by 80–100 ms (§3.3) |
| untouched | `ble_bar.dsp`, `ble_bar2.dsp`, `harness.cpp`, `NOTES.md`, `INTEGRATION.md`, `LEARNINGS.md`, all prior WAVs not modified |

---

## 6. Listen first (max 4)

1. `out/ble2_seq_bar2_marimba.wav` — reference: approved marimba bar on the 90 bpm / 220→330→440→660 Hz grid
   with RSSI-style velocity variation (ear anchor for everything else).
2. `out/ble2_seq_pitchdrop_7st.wav` — pitchdrop +7 st on the same pattern (then `ble2_seq_pitchdrop_0st.wav`
   if you want the control; it is bit-identical to #1). Probes `ble2_pitchdrop_330_pd4.wav` / `_pd12.wav`
   show the on/off amount choices.
3. `out/ble2_seq_fm_index_high.wav` — FM bell at index 0.9 on the same pattern (A/B against
   `ble2_seq_fm_index_low.wav`, mellow index 0.2, and probes `ble2_fm_330_idx_{low,high}.wav`).
4. `out/ble2_seq_bar2_vibraphone.wav` — vibraphone in sequence form (then `ble2_seq_bar2_metal.wav`).

---

## 7. Recommendation for the merge phase

- **Pitchdrop: low-risk, adopt as a superset of the integrated bar.** `ble2_pitchdrop.dsp` keeps all 6
  `ble_bar2` control names/ranges and adds one `pitchDrop` (0..12 st) slider; at `pitchDrop = 0` the output is
  bit-identical to `ble_bar2` (proven on both probe and sequence). Merge path: regenerate
  `android/app/src/main/cpp/faust_gen/BleBarDsp.h` from `ble2_pitchdrop.dsp` (`-cn BleBarDsp`), cache the
  `pitchDrop` zone next to `material` in `faust_engine.cpp` (BLE source only, like material), add a persisted
  `blePitchDrop` to `SoundSettings` + slider in the BLE Sound design tile + Kotlin `setParam` map entry
  (next free id). Set the persisted/UI default from the ear test — keep **0** if the approved bar should stay
  untouched by default, or **4** if the user wants the blip character on out of the box. No new voice/pool.
- **FM: a separate instrument candidate, merge only if the ear picks it.** It is not a superset of the modal
  bar, so it would need a new generated header (`-cn BleFmDsp`), a new voice pool / `kInstr*` entry in
  `faust_engine.cpp`, an instrument selector in the BLE Sound design tile (`SoundSettings.bleInstrument`
  bar|fm), and two new synth params for `ratio` and `modDecay` (brightness/decay/velocity/decayScale reuse the
  existing plumbing). Per-strike peak already matches the bar at gain 0.8; if RMS matching is wanted use a voice
  gain trim of ~0.85–0.9, or lower `fmLevel` in the DSP (single knob, 0.9 → 0.85 already matched peak).
  Suggested starting presets: bell = ratio 3.5, brightness 0.9, modDecay 0.35; mellow marimba = ratio 4.0,
  brightness 0.3–0.4, modDecay 0.25; long bell = decay 2–4 s, modDecay 0.8–1.0.
- **Do not integrate both BLE instruments by default**: the set is meant to decide the BLE direction (keep
  approved marimba + optional pitchdrop vs switch to FM). The sequence WAVs are the decode-by-ear material;
  measures only prove level/finite/centroid/pitch-glide behaviour.
- **Not verified**: the ear (timbre taste, whether +4/+7 st pitchdrop reads chiptune or gimmicky, whether FM
  3.5 ratio reads bell or out-of-tune marimba). No on-device run was needed or done (desktop-only lab).

---

## 8. Gotchas / reusable findings

- `pm` is a reserved library alias in `stdfaust.lib` (physmodels): a local `pm = …` fails with
  `stdfaust.lib:68 ERROR : redefinition of symbols are not allowed : pm`. Renamed the modulator phase to `phm`.
- `ma.frac(x)` exists (maths.lib) = `x - floor(x)`; phase restart per strike = `counter = 1 : + ~ *(1 - trigger);
  since = counter - 1;` (same counter as `classic_ping.dsp`) then `frac(since * f / SR)`.
- `pm.modeFilter` accepts a per-sample frequency signal, so the pitch drop can bend all modes via
  `mf(r) = min(freq * bend * r, maxF)` with zero structural change to the modal bank.
- A sequence in MCP is impractical (22 strikes × 2 `--at` events); instead align single-strike probes at
  44.1 kHz (`--sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0 --seconds 2.5`) — MCP WASM then
  reproduces the native harness probe peak/RMS to the last printed digit (both deterministic noise burst and
  FM phases restart at the same trigger frame).
- MCP `centroidHz` is steady-state (for FM it sits at the carrier because sidebands only live in the fast
  index transient); use `--describe centroid` (decay-windowed) to see the brightness/index effect.
- `Set-Content`/here-string node scripts in `out/` are used for WAV re-parse/autocorrelation because pure
  PowerShell per-sample loops over 580k-sample sequences are slow; node reads/parses all 16 WAVs in <1 s.
- Peak-normalising every sequence to 0.85 makes timbre A/B fair but hides intrinsic level: keep printing both
  `rawPeak` and the normalisation factor (harness already does on the `seq …` line).

---

## 9. Proposed LEARNINGS.md entries (text only — LEARNINGS.md was NOT edited)

```
## 2026-12-25 — Faust BLE v2 lab: pitchdrop pitch envelope, FM alternative, 90 bpm sequence harness (faust BLE refinement)
Symptom/problem: BLE rhythm from ad-rate works and bar2 marimba is approved; timbre needs explorable
variants rendered convincingly as multi-strike sequences, not isolated hits.
Fix/workaround:
- ble2_pitchdrop.dsp = ble_bar2 copy + `pitchDrop` hslider (0..12 st, default 4) + strike pitch envelope:
  trigger = gate > gate'; dropEnv = trigger : + ~ *(exp(-6.9078/(0.08*SR))); bend = 2^(pitchDrop*dropEnv/12);
  mf(r) = min(freq*bend*r, 0.45*SR) passed to every pm.modeFilter (accepts signal freq). Settles in ~80 ms;
  at pitchDrop=0 output is byte-identical to ble_bar2 (probe SHA == bar2_marimba_330.wav; sequence SHA ==
  ble2_seq_bar2_marimba.wav). 7 controls (freq, decay, brightness, pitchDrop, gate, gain, material).
- ble2_fm.dsp = 2-op phase modulation: carrier + index(t)*modulator, amplitude env T60=decay, index env
  T60=decay*modDecay (default 35%), both phases restart at 0 on trigger via since-counter (frac(since*f/SR)).
  Main gotcha: don't name a local signal `pm` (stdfaust.lib redefinition error) -> use phm. Index capped
  by Carson guard min(6, 0.45*SR/(freq*ratio) - 1) so sidebands stay below Nyquist. Controls: freq, decay,
  brightness (= peak index, 0..1), ratio (default 3.5 bell, 4.0 marimba-ish), modDecay (0.05..1), gate, gain.
  fmLevel 0.85 gives single-strike peak 0.675 at 330 Hz / gain 0.8 (bar2 marimba 0.677), RMS +1.3 dB.
- harness_ble.cpp (additive; harness.cpp untouched): -DGEN_BAR2/-DGEN_PITCHDROP/-DGEN_FM, 90 bpm = 29400
  samples/beat exactly at 44.1k, 4 bars rooted 220/330/440/660 Hz on minor-pentatonic ratios, 22 strikes,
  velocity from mapper BLE formula (rssi/rate table -> v 0.131..0.799), app voicing mirrored (gain 0.8 +
  5 ms linear velocity ramp), per-strike pre-roll offset 2205+(i*977)%4500 for noise-slice variation, mix
  peak-normalised to 0.85 (raw peak printed), +2.5 s tail -> 580650 frames = 13.17 s.
- Outputs: out/ble2_seq_{bar2_marimba,bar2_vibraphone,bar2_metal,pitchdrop_0st,pitchdrop_7st,fm_index_low,
  fm_index_high}.wav + 9 probes (ble2_pitchdrop_330_pd{0,4,7,12}, ble2_fm_{220,330,440}, ble2_fm_330_idx_{low,high}).
  Gates: native + MCP compile ok, controls 7/7 both, MCP aligned renders (--sr 44100 --param gate=0 --at 2205
  gate=1 --at 3087 gate=0) match native probe peak/RMS to 4 decimals, 16/16 WAV re-parse OK (out/verify_wav_ble2.txt).
  Details: faust/NOTES-ble.md.
Applies to: faust BLE sound design, future BLE instrument merge (pitchDrop slider / FM selector), sequence A/Bs.
```
