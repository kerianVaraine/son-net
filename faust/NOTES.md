# Faust workflow spike — notes (desktop-only, no app integration)

Date: 2026-12-24. Scope: everything in this folder (`faust/`) + a user-local Faust install.
No existing app file (`lib/`, `android/`, `pubspec.*`, `PLAN.md`, `LEARNINGS.md`) was touched.

**Status: PASS.** Local Faust 2.95.5 runs; both `.dsp` compile to C++; both instruments render
to clean 16-bit WAVs (no NaN/Inf, no clipping, non-silent, peaks 0.24–0.85). Listen to
`out/ble_bar_demo.wav`, `out/ble_bar_*.wav`, `out/cell_pulsar_demo.wav`, `out/cell_pulsar_*.wav`.
Integration route research is in §4.

---

## 1. Toolchain (installed, no admin)

| item | value |
| :--- | :--- |
| Source | GitHub release `2.95.5` (latest at time, via `api.github.com/repos/grame-cncm/faust/releases/latest`): `https://github.com/grame-cncm/faust/releases/download/2.95.5/Faust-2.95.5-win64.exe` (140,622,726 bytes, Authenticode **NotSigned**, NSIS installer) |
| Downloaded to | `<home>\AppData\Local\Temp\opencode\faust-dl\Faust-2.95.5-win64.exe` (13 s) |
| Installed to | `<home>\AppData\Local\Programs\faust` (`bin\`, `include\`, `lib\`, `share\`, `Uninstall.exe`) |
| Install command | `Start-Process -FilePath <exe> -ArgumentList '/S', "/D=<home>\AppData\Local\Programs\faust" -PassThru` → exit code 0, no UAC prompt in this shell |
| Compiler | `<home>\AppData\Local\Programs\faust\bin\faust.exe` (60 MB) — **not on PATH**, call by full path |
| Host C++ compiler | MinGW-w64 `g++ 15.2.0` already on PATH (`<home>\bin\mingw64\bin\g++.exe`) |
| Android cross-compiler | NDK `28.2.13676358` clang++ (`<home>\SDK\Android\Sdk\ndk\28.2.13676358\toolchains\llvm\prebuilt\windows-x86_64\bin\clang++.exe`), CMake `3.22.1` in SDK |

`winget search faust` and msstore: **no package**. The NSIS installer's manifest requests
administrator, but `/S /D=<user-writable dir>` completed silently with exit 0 here and installed
entirely under `%LOCALAPPDATA%\Programs\faust` (no system PATH/registry changes needed; the
uninstaller is inside that folder).

`faust --version`:

```
FAUST Version 2.95.5
Source commit: ba7873735
Embedded backends: (AS, C, C++, Cmajor, Codebox, CSharp, DLang, FIR, Interpreter, Java, NNX, Linen, Julia, JSFX, LLVM IR, old C++, Rust, SDF3, wast/wasm)
Build with LLVM version 23.1.3
```

Libraries (`share\faust\`, import root for `import("stdfaust.lib")` / `pm.` / `fi.` / `os.` / `en.` / `no.`):
`stdfaust.lib`, `physmodels.lib` **1.2.15** (`pm.modeFilter` exists, see §2), `filters.lib` 1.13.7,
`maths.lib` 2.9.6, `noises.lib` 1.9.3, `oscillators.lib`, `basics.lib`, `envelopes.lib`, `signals.lib`, …
Also installed: `share\faust\android\` (full Android Studio template project + **Oboe source** +
libsndfile), `share\faust\api\` (`DspFaust.h/.cpp`, JNI/SWIG files, `doc\Android.md`),
`bin\faust2android` (bash; Linux/macOS only), `bin\faust2api`.

---

## 2. Instruments

Both files are small, commented, mono, 0 inputs / 1 output, with labelled `hslider` controls
(`unit:Hz` / `unit:s` metadata where relevant).

### `ble_bar.dsp` — modal struck bar (BLE event timbre)

- **Controls** (init / min..max): `freq` 330 (80..1200 Hz), `decay` 0.9 s T60 (0.05..4 s, fundamental),
  `brightness` 0.6 (0..1), `gate` 0 (0..1, trigger), `gain` 0.8 (0..1).
- **Modes**: 5 parallel `pm.modeFilter(freq, t60, gain, x)` (Chamberlin SVF biquad-resonator,
  poles at `r = 0.001^(1/(t60·SR))`, freqs clamped to `0.42·SR`).

  | mode | ratio | base gain | T60 factor | brightness exponent |
  | :--- | ---: | ---: | ---: | ---: |
  | 1 | 1.00 | 1.00 | 1.00 | 0 |
  | 2 | 3.99 | 0.42 | 0.65 | 1.0 |
  | 3 | 10.15 | 0.20 | 0.42 | 1.5 |
  | 4 | 18.20 | 0.09 | 0.28 | 2.0 |
  | 5 | 29.60 | 0.04 | 0.18 | 2.5 |

  Ratios are **marimba-tuned bar** overtones (1 : 4 : 10, overtones tuned to 2 and 3 octaves above
  the fundamental); an ideal free-free beam (1 : 2.756 : 5.40 : 8.93 : 13.34 …) rings glassy/bell-like,
  tuned bar is the wooden struck-bar direction for BLE plucks. Higher modes die faster (T60 factors).
  Brightness opens upper modes progressively (`gain_i = base_i · brightness^k`) and raises the strike
  filter cutoff, so it behaves like strike position/hardness: low = mellow thump, high = bright click.
- **Exciter**: rising edge of `gate` (`gate > gate'`, 1-sample trigger) fires a one-pole burst envelope
  (`+ ~ *(exp(-ln1000/(6 ms·SR)))`, T60 = 6 ms) on white noise → HP 40 Hz → LP `600 + 9000·brightness²` Hz → ×0.5.
  Gate length does not matter (pulse it high then low; a gate held at 1 fires once).
- **Output**: sum of the 5 modes × `modeScale 0.40` × `gain` (chosen from measured peaks; never exceeds
  0.86 at default brightness 0.6, 0.85 at brightness 0.95, gain 0.8).

### `cell_pulsar.dsp` — pulsar / formant drone (cellular RAT timbre)

- **Controls** (init / range): `f0` 73 Hz (40..200); `formant1_freq` 730 (150..1200); `formant2_freq`
  1090 (400..3000); `formant3_freq` 2440 (1000..4200); `formant1_gain` 1.0; `formant2_gain` 0.55;
  `formant3_gain` 0.25 (gains 0..1); `q` 10 (1..40, shared formant Q); `noiseMix` 0.15 (0..1, breath);
  `gain` 0.7 (0..1).
- **Excitation**: raised-cosine pulse train at `f0` — `os.lf_sawpos(f0)` phase, a Hann-shaped pulse over
  the first 9 % of each period (open quotient), DC removed. Zero value and slope at both pulse edges →
  fast (~1/n³) spectral roll-off, negligible naive-form aliasing at 40–200 Hz, still enough energy
  through F3 (2.4–3 kHz).
- **Formants**: 3 parallel `pm.modeFilter(f, t60, fg)` with `t60 = ln(1000)·q/(π·f)` (pole radius
  `r = exp(-π·f/(q·SR))` ⇒ bandwidth `f/q`). Because `pm.modeFilter`'s peak gain for a sinusoid at
  resonance is `1/(1-r) = q·SR/(π·f)`, each mode is multiplied by `norm(f) = π·f/(q·SR)·5.0` so formant
  gains mean the same thing across formants and across `q` (no low-formant / high-q blow-up).
- **Breath**: white noise → `fi.bandpass(2, 500, 3500)` → ×`noiseMix`×0.9. At 0.15 it is ~14 dB under the
  tone; at 1.0 it is a clear wash and the mix still stays under 0 dBFS.
- **Output**: `(vowel + breath)·gain`.
- **Vowel control values used in renders** (`q = 10`, `noiseMix = 0.15`, `gain = 0.7`):

  | vowel | f0 | F1 | F2 | F3 | g1 | g2 | g3 |
  | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
  | ah | 73 | 730 | 1090 | 2440 | 1.00 | 0.55 | 0.25 |
  | ee | 98 | 270 | 2290 | 3010 | 1.00 | 0.50 | 0.35 |
  | oo | 82 | 300 | 870 | 2240 | 1.00 | 0.45 | 0.22 |

### `harness.cpp` — tiny offline renderer (no external libs)

Compiled twice against the header-only generated C++ (`-DGEN_BAR` / `-DGEN_PULSAR`). Defines the minimal
`dsp` / `UI` / `Meta` base types the generated class expects, implements a `UI` that records every
`FAUSTFLOAT*` zone by label, sets parameters by writing those zones, renders in 256-frame blocks via
`mydsp::compute(n, nullptr, outputs)`, writes 16-bit mono PCM WAV (own RIFF writer), and prints
peak / RMS / dBFS / tail-RMS / DC / non-finite / >1.0 counts per file. Scripts: 7 single-strike bar
notes + 1 demo (12.6 s); 3 four-second vowels + 0.25 s equal-power crossfaded demo (11.5 s) + one
breath-open ("ah", `noiseMix = 1.0`) audition file.

---

## 3. Render proof (reproducible)

All commands from `<home>\aiShit\son-net\faust` in PowerShell 7:

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
New-Item -ItemType Directory -Force gen, out | Out-Null
& $faust --version                                             # FAUST Version 2.95.5
& $faust -lang cpp -json -o gen/ble_bar.cpp ble_bar.dsp        # exit 0; JSON lands next to the .dsp
& $faust -lang cpp -json -o gen/cell_pulsar.cpp cell_pulsar.dsp
Move-Item -Force *.dsp.json gen/                               # (already moved; -json ignores -o's folder)
g++ -O2 -std=c++17 -DGEN_BAR    harness.cpp -o out/harness_bar.exe
g++ -O2 -std=c++17 -DGEN_PULSAR harness.cpp -o out/harness_pulsar.exe
./out/harness_bar.exe    out | Tee-Object out/stats_bar.txt
./out/harness_pulsar.exe out | Tee-Object out/stats_pulsar.txt
```

Generated: `gen/ble_bar.cpp` (14.1 KB), `gen/cell_pulsar.cpp` (16.1 KB), `gen/*.dsp.json` (control lists).

### Harness stats (44.1 kHz, 16-bit mono WAV, all `nonfinite=0`, all `over1.0=0`)

| file | dur | peak | rms | tail 0.5 s | note |
| :--- | ---: | ---: | ---: | ---: | :--- |
| `ble_bar_220.wav` | 2.50 s | 0.787 | 0.0748 (-22.5 dBFS) | -145.7 dBFS | freq 220, T60 0.9, bright 0.6 |
| `ble_bar_330.wav` | 2.50 s | 0.677 | 0.0668 (-23.5 dBFS) | -146.5 dBFS | freq 330, T60 0.9, bright 0.6 |
| `ble_bar_440.wav` | 2.50 s | 0.740 | 0.0596 (-24.5 dBFS) | -147.6 dBFS | freq 440, T60 0.9, bright 0.6 |
| `ble_bar_330_T60_0p25.wav` | 2.50 s | 0.656 | 0.0351 (-29.1 dBFS) | -490 dBFS | short decay |
| `ble_bar_330_T60_2p0.wav` | 2.50 s | 0.681 | 0.0996 (-20.0 dBFS) | -71.7 dBFS | long decay (still ringing at 2.5 s) |
| `ble_bar_330_bright_0p15.wav` | 2.50 s | 0.369 | 0.0429 (-27.4 dBFS) | -150 dBFS | dull |
| `ble_bar_330_bright_0p95.wav` | 2.50 s | 0.852 | 0.0735 (-22.7 dBFS) | -146 dBFS | bright |
| `ble_bar_demo.wav` | 12.60 s | 0.852 | 0.0797 (-22.0 dBFS) | -99.2 dBFS | 7×1.8 s: 220, 330, 440, short, long, dull, bright |
| `cell_pulsar_ah.wav` | 4.00 s | 0.513 | 0.0992 (-20.1 dBFS) | -20.1 dBFS | f0 73, F 730/1090/2440 |
| `cell_pulsar_ee.wav` | 4.00 s | 0.236 | 0.0772 (-22.2 dBFS) | -22.3 dBFS | f0 98, F 270/2290/3010 |
| `cell_pulsar_oo.wav` | 4.00 s | 0.341 | 0.0883 (-21.1 dBFS) | -21.1 dBFS | f0 82, F 300/870/2240 |
| `cell_pulsar_demo.wav` | 11.50 s | 0.512 | 0.0889 (-21.0 dBFS) | -21.1 dBFS | ah→ee→oo, 4 s each, 0.25 s equal-power crossfades |
| `cell_pulsar_ah_breath_1p0.wav` | 4.00 s | 0.823 | 0.1700 (-15.4 dBFS) | -15.3 dBFS | ah with `noiseMix=1` (breath control proof) |

Note the bar files: two-strike energy lives in the first 50 ms + decay; `tail 0.5 s` near -145 dBFS means
the 2.5 s files have fully decayed (T60 0.9 → ~10 half-lives). Long T60 2.0 still rings (-72 dBFS) at 2.5 s.

### Independent verification

1. **PowerShell WAV re-parse** (`out/verify_wav_powershell.txt`, offsets per RIFF spec: fmt at 20..35,
   `data` at 36, PCM from 44): all 13 files are `RIFF/WAVE`, PCM fmt=1, mono, 44100 Hz, 16-bit, expected
   frame counts, non-zero samples, peaks/RMS identical to the harness numbers above.
2. **Second compiler/engine** (Faust skill's MCP `tools.faust.render`, WASM compiler, 48 kHz, `seconds=1.5`):
   - `ble_bar` 220 / 330 / 440 → dominant 219.7 / 331.1 / 439.5 Hz, peak 0.596 / 0.539 / 0.519, clipped 0, nonFinite 0.
   - T60 0.25 / 0.9 / 2.0 at 330 Hz → last time above -60 dBFS 0.215 / 0.776 / 1.727 s; centroid 330 / 384 / 391 Hz.
   - brightness 0.15 vs 0.95 → peak 0.217 vs 0.673, centroid 336 vs 415 Hz (brighter, louder upper modes).
   - `cell_pulsar` ah / ee / oo → dominant 729.5 / 293.0 / 328.1 Hz (nearest f0 harmonic to F1 730 / 270 / 300),
     centroid 2593 / 2972 / 2747 Hz, peak 0.477 / 0.222 / 0.301, clipped 0, nonFinite 0.
   - Throughput check: levels at 48 kHz are ~2 dB lower than at 44.1 kHz because `pm.modeFilter`
     normalises its gain to 44.1 kHz by design (comment in physmodels.lib). Fine for this use.

---

## 4. Android integration note (research only — no code written)

### 4.1 What the generated C++ gives us

`faust -lang cpp -o gen/x.cpp x.dsp` emits a **header-only** TU (`#ifndef __mydsp_H__`, no include of any
`faust/*.h`): `class mydsp : public dsp` with

- `init(int sample_rate)`, `instanceInit(int)`, `instanceConstants(int)`, `instanceResetUserInterface()`,
  `instanceClear()`, `classInit(int)`, `clone()`, `getSampleRate()`
- `getNumInputs()` (0), `getNumOutputs()` (1)
- `buildUserInterface(UI* ui)` → registers each control as `addHorizontalSlider(label, FAUSTFLOAT* zone,
  init, min, max, step)`; `metadata(Meta*)`
- `compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)` — reads the zone floats once at the top
  of each call into locals (`fSlow*`) and runs the whole block; no allocation, no locks, no I/O.
- Generator needs host-provided `dsp`, `UI`, `Meta` base types (this spike's `harness.cpp` shows the
  ~25-line shims; generated code uses single-argument `UI::openVerticalBox(const char*)` etc.).
- There is **no** `setParamValue` on the raw `-lang cpp` class (that lives in the higher-level `DspFaust`
  API generated by `faust2api`). Our wrapper's job: hold a `UI` that maps label → `FAUSTFLOAT*` zone
  (like `ZoneMap`), and expose e.g. `create(sr)`, `set_param(name, float)`, `render(nframes, out)`,
  `destroy()` as `extern "C"`.
- Both generated files share the header guard `__mydsp_H__` and class name `mydsp`: compile each in its
  own `.cpp` (one per TU), or pass `-cn <Class>` to rename. Entry point for a native lib is just a C ABI
  wrapper compiled into the app's `.so` (CMake) or into a standalone small `.so` (`jniLibs`).
- **Polyphony**: `mydsp` is one mono voice. `ble_bar` strikes that overlap need N instances mixed in the
  wrapper (fixed pool, e.g. 4–8, round-robin/oldest-steal) or Faust polyphony (`-nvoices N` +
  `faust2api`/`DspFaust` with `keyOn/keyOff/setParamValue` and JSON/poly-dsp headers from the Faust
  include tree — heavier). `cell_pulsar` needs a single continuous instance.

### 4.2 Route (i) — own Oboe/AAudio callback (no flutter_soloud upgrade)

- Add an app-level native target: `android/app/src/main/cpp/CMakeLists.txt` + `externalNativeBuild { cmake { path = ... } }`
  in `android/app/build.gradle.kts` (currently the app has no app-level `externalNativeBuild`; `minSdk = 26`,
  `ndkVersion = flutter.ndkVersion`; NDK 28.2.13676358 + CMake 3.22.1 already installed in the SDK).
  Or build a tiny standalone `libsonify_faust.so` per ABI and put it in `jniLibs`.
- Audio driver: **AAudio** is in the platform at minSdk 26 (float32 low-latency output), or **Oboe**
  (Apache-2.0 C++ source is already shipped in the Faust install: `share\faust\android\app\oboe\`,
  header `oboe/Oboe.h`, fallback to OpenSL ES / API-level quirks handled). An Oboe `AudioStreamCallback::onAudioReady`
  calls `mydsp::compute(numFrames, nullptr, outs)` per buffer on the audio thread.
- Kotlin owns the stream (start/stop alongside the engine button, respect audio focus); a `MethodChannel`
  from Dart sets parameters (`freq`, `gate`, formant fields, `gain`) and maps app gain sliders to a
  wrapper `masterGain`. Dart already has a Kotlin channel pattern from T4.
- Cost/risks: second audio engine alongside flutter_soloud (two output streams mixed by Android; master
  volume slider only affects SoLoud unless we replicate it; audio focus/silence handling must cover both;
  lifecycle: our stream must also keep running under the foreground service). Faust's own `faust2android`
  is not a shortcut here: it is a bash script for Linux/macOS only, and builds a complete standalone app
  (SWIG/JNI + `DspFaust` + its own UI), not a Flutter plugin.

### 4.3 Route (ii) — flutter_soloud ≥ 5.3 `createCustomAudioSource` (recommended if we upgrade)

Verified from the actual package sources (local pub cache `flutter_soloud-4.1.7`; pub.dev archive of
latest `flutter_soloud-5.6.1`, inspected in `%TEMP%\opencode\soloud-5.6.1`):

- **4.1.7 (current app) has no `createCustomAudioSource`, no `setRealtimeStream`, no `createCustomFilter`.**
  These were added in **5.3.0 (13 Nov 2026)**: "Procedural Custom Audio Sources (`createCustomAudioSource`)"
  — native (C/C++/Rust) callbacks invoked synchronously on the audio mixing thread.
- 5.6.1 Dart API (still `@experimental`):
  `SoLoud.instance.createCustomAudioSource({int sampleRate = 48000, Channels channels = Channels.stereo,
  int dspCallbackAddress = 0, int onInstanceCreatedAddress = 0, int onInstanceDestroyedAddress = 0,
  int userdataAddress = 0, bool mustTickWhenInaudible = true, bool killWhenInaudible = false,
  bool autoDispose = false, bool singleInstance = false}) → AudioSource`.
- Callback type (`SoLoudSourceDspCallback_t` in `src/enums.h`):
  `unsigned int (*)(float* aBuffer, unsigned int aSamplesToRead, unsigned int aBufferSize,
  unsigned int aChannels, float aSamplerate, double aStreamTime, double aStreamPosition,
  uint32_t* aOutHasEnded, void* aUserData)`. It is called from `CustomAudioSourceInstance::getAudio()`
  inside SoLoud's mixer (`src/synth/custom_source.cpp`); buffer is **planar** (channel ch at
  `aBuffer + ch*aBufferSize`), fill `aSamplesToRead` floats, return samples written; `*aOutHasEnded = 1`
  ends the voice. Mono source: `Channels.mono` exists.
- Wiring: our native lib exports a C callback `sonify_bar_cb`/`sonify_pulsar_cb` (thin adapter around
  `mydsp::compute`) plus setters; in Dart obtain the function address with
  `DynamicLibrary.open('libsonify_faust.so').lookup<NativeFunction<...>>('sonify_bar_cb').address`
  (or JNI-returned int), pass it as `dspCallbackAddress`, then `play(source, volume: ..., ...)` like any
  other source (fades, filters, buses, the 40-voice pool all keep working). One shared DSP state per
  instrument → `singleInstance: true` (every `play()` calls the callback once per mix; docs say to use
  it when the callback renders one shared state such as a synthesizer).
- **Upgrade caveats (4.1.7 → 5.6.1)** from `CHANGELOG.md`: 5.0.0 (3 Sep 2026) is a major bump —
  **build system migrated to Dart build hooks** (`hook/build.dart`, `package:hooks` + `native_toolchain_c`
  replace the plugin's Android CMake/CocoaPods plumbing), web loader renamed, audio-visualisation API
  replaced, `NO_XIPH_LIBS` moved to `hooks.user_defines` in the app pubspec. 5.6.1 requires
  Dart ≥3.11 / Flutter ≥3.41 (we have Dart 3.12.2 / Flutter 3.44.6, ok). First build after upgrade is
  long again; our app's SoLoud call sites need a compile check against the 5.x API. The plugin issues
  `libflutter_soloud_plugin.so` (name from the hook build) — the app keeps calling the same `SoLoud.instance`.
- **Stopgap on 4.1.7 without upgrading**: 4.1.7 has `setBufferStream(...)` + `addAudioDataStream(...)`
  (push PCM bytes into a buffered stream). One could run `mydsp::compute` through FFI from Dart and push
  chunks, but audio would be generated on the Dart/UI isolate, not the audio callback → jitter/underrun
  risk and extra latency; acceptable at best for the slow drone, not for tight BLE rhythms. Not recommended.

### 4.4 Thread-safety caveats (both routes)

- `compute()` must only run on the audio thread. `init()`, `instanceClear()`, `buildUserInterface()` and
  anything allocating must run before the stream starts (or with the stream stopped) — never on the audio
  thread and never concurrently with `compute()`.
- Parameter writes from Dart/UI thread are plain stores to the `FAUSTFLOAT*` zones. The generated code
  snapshots each control once per `compute()` block, so a store is picked up at the next block boundary.
  Aligned 32-bit float stores do not tear on ARM, but in C++ terms it is a data race: in integration use
  `std::atomic<float>` (relaxed) or a small lock-free parameter ring if strict correctness matters;
  never take a mutex, allocate, call JNI, or log inside the audio callback.
- No internal smoothing in either DSP: stepping `freq`/`decay`/`brightness` on `ble_bar` while a note rings
  recomputes mode coefficients at the block boundary (can jump/click); set them just before the gate edge.
  Stepping `f0`/formant freqs on `cell_pulsar` while playing also steps block-by-block; add `si.smoo` on
  those controls (or crossfade) when live retuning is added. `gate` is edge-triggered: drive 0→1→0.
  Calling `set()` for a label that does not exist must be treated as a wiring error (our harness exits 2).

### 4.5 APK size impact (measured, arm64-v8a, NDK 28.2 clang++, `-O2 -ffunction-sections -Wl,--gc-sections`)

- Standalone probe `.so` containing only the generated DSP + a `compute` wrapper:
  `ble_bar` = **3,840 bytes stripped**; `cell_pulsar` = **3,840 bytes stripped** (both 5,080 B unstripped;
  ELF overhead dominates). Linked into the app's existing native lib the marginal cost is a few KB.
- Existing reference (current debug APK, 178 MB with 3 ABIs + debug Flutter): `lib/arm64-v8a/libflutter_soloud_plugin.so`
  = 1,995,088 bytes (~1.90 MiB); `libflutter.so` arm64 = 37.6 MB.
- So: adding both Faust instruments costs **< 0.01 MB per ABI** (negligible) as long as we embed
  statically compiled C++ — no libfaust runtime / LLVM / dynamic compilation is needed. (Using libfaust
  or `faust2api` with runtime JSON would be MBs and is not proposed.)

### 4.6 Licence notes (from installed libraries, no GPL/AGPL used here)

- `physmodels.lib` header (GRAME, LGPL-2.1-or-later with Faust exception), lines 69–77:
  > EXCEPTION TO THE LGPL LICENSE : As a special exception, you may create a
  > larger FAUST program which directly or indirectly imports this library
  > file and still distribute the compiled code generated by the FAUST
  > compiler, or a modified version of this compiled code, under your own
  > copyright and license. This EXCEPTION TO THE LGPL LICENSE explicitly
  > grants you the right to freely choose the license for the resulting
  > compiled code. In particular the resulting compiled code has no obligation
  > to be LGPL or GPL. For example you are free to choose a commercial or
  > closed source license or any other license if you decide so.
- Generated metadata for our two instruments lists only `LicenseRef-LGPL-2.1-or-later-with-Faust-exception`
  (maths.lib) and `LicenseRef-STK-4.3` (filters.lib `highpass/lowpass/bandpass/svf/tf2sb` and
  oscillators.lib `lf_sawpos`, © Julius O. Smith III, permissive STK licence) — no GPL/AGPL functions.
  The LGPL exception above covers distributing the generated `mydsp` C++ in the APK.

### 4.7 Recommendation

- **Preferred: route (ii)** (flutter_soloud ≥ 5.3 `createCustomAudioSource`) — the instruments become
  normal SoLoud sources, so voice mixing, volume/fades, engine start/stop, FGS lifecycle and the app's
  existing gain plumbing stay in one audio engine and one thread. Gate: a timeboxed upgrade spike
  4.1.7 → 5.6.1 (Dart build-hooks migration; re-run `flutter analyze` / `flutter build apk --debug`;
  fix any 5.x API breaks), then check `createCustomAudioSource` is on Android arm64 on the phone.
- **Fallback / parallel proof: route (i)** (own Oboe/AAudio via app CMake + Kotlin channel) — no
  dependency migration, fully under our control, but adds a second audio stream/engine and its own
  focus/lifecycle handling. Useful to get a Faust instrument on the phone quickly while the SoLoud
  upgrade is evaluated separately.

---

## 5. Proposed LEARNINGS.md entries (text only — LEARNINGS.md was NOT edited)

```
## 2026-12-24 — Faust 2.95.5 toolchain + generated-C++ harness recipe (faust spike)
Symptom/problem: need a local Faust compiler and a way to render/test .dsp on this Windows box.
Cause/facts: winget/msstore have no faust package; official release is an NSIS installer
(Faust-2.95.5-win64.exe, NotSigned, 140.6 MB).
Fix/workaround:
- Download https://github.com/grame-cncm/faust/releases/download/2.95.5/Faust-2.95.5-win64.exe,
  install per-user without admin: Start-Process <exe> -ArgumentList '/S', "/D=$env:LOCALAPPDATA\Programs\faust"
  (exit 0). faust.exe is NOT on PATH: "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe" (--version: FAUST
  Version 2.95.5, source ba7873735). Libraries in share\faust (physmodels.lib 1.2.15, filters.lib 1.13.7,
  oscillators/envelopes/noises/basics/maths/signals...). Host g++ = MinGW-w64 15.2 already on PATH.
- `faust -lang cpp -o gen/x.cpp x.dsp` is HEADER-ONLY: class mydsp : public dsp with init(sr),
  instanceClear(), getNumInputs/Outputs(), buildUserInterface(UI*), compute(count, inputs, outputs).
  Host must supply minimal dsp/UI/Meta base structs; generated UI calls use single-arg
  openVerticalBox(const char*), addHorizontalSlider(label, FAUSTFLOAT*, init, min, max, step),
  declare(FAUSTFLOAT*, key, val). No setParamValue on the raw class: implement a UI that records
  label -> FAUSTFLOAT* zone and write *zone (see faust/harness.cpp ZoneMap/Engine).
- Both generated files use guard __mydsp_H__ and class mydsp -> one generated file per TU; `-cn <Name>`
  renames the class. `-json` writes <name>.dsp.json next to the .dsp (not into -o's folder): gave
  faust/ble_bar.dsp.json, faust/cell_pulsar.dsp.json (moved to faust/gen/).
- Harness build from faust/: g++ -O2 -std=c++17 -DGEN_BAR harness.cpp -o out/harness_bar.exe (and
  -DGEN_PULSAR); run `out/harness_bar.exe out` / `out/harness_pulsar.exe out`. Reproducible commands
  and stats in faust/NOTES.md §3.
- faust-dsp skill's MCP tools (tools.faust.compile / render) work on the same .dsp files as an
  independent second opinion (dominantHz, lastAboveMinus60dBSec, centroidHz; 48 kHz WASM engine).
Applies to: faust/ spike artifacts, any future Faust DSP work on this machine.

## 2026-12-24 — Faust pm.modeFilter gotchas + level normalisation (faust spike)
Symptom/problem: a 3-formant pm.modeFilter voice rendered at peak 14-23 (massive clipping); a `q`
slider silently missing from generated code.
Cause/facts:
- pm.modeFilter(freq,t60,gain,x) exists in physmodels.lib 1.2.15 (Chamberlin SVF): t60 = ln(1000)*Q/(pi*f)
  for a resonator of bandwidth f/Q. Its resonant peak gain for a sinusoid is 1/(1-r) = Q*SR/(pi*f), so
  low-frequency/high-Q modes dominate (a 270 Hz formant was ~2.5x hotter than 730 Hz at equal "gain").
  Gain is also scaled to 44.1 kHz (comment in lib): same controls render ~2 dB quieter at 48 kHz.
- Multiplying each mode by norm(f) = pi*f/(Q*SR) (and a scale) makes gains level across formants/Q;
  bar normalisation: modeScale 0.40, pulsar: norm*5.0 + breathScale 0.9.
- `max(1.0, 2.19*q/(pi*f))` in a t60 helper folded to the constant 1.0 for all slider ranges, so the
  compiler eliminated the q hslider entirely (no error, just missing control) -> always diff the
  generated JSON control list against the intended controls.
- Slider labels with two colons inside brackets ("decay[T60:unit:s]") parse as meta key T60 value
  "unit:s"; use "decay[unit:s]".
- Render sanity: harness prints peak/rms/tail/nonfinite/over1.0 per file; PowerShell re-parse of the WAV
  (PCM data starts at offset 44; header chunks are 12 + 8+16 + 8 = 44 bytes) matched harness stats.
- Licence: instruments use only LGPL-2.1+-with-Faust-exception (physmodels/maths) and STK-4.3
  (filters/oscillators helpers) library functions, no GPL/AGPL; physmodels.lib lines 69-77 grant the
  LGPL exception for generated code (quoted in faust/NOTES.md §4.6).
Applies to: faust/ble_bar.dsp, faust/cell_pulsar.dsp, any formant/modal instrument; keep the
physmodels LGPL exception text for the licence pass.

## 2026-12-24 — flutter_soloud 4.1.7 vs >=5.3 CustomAudioSource for Faust DSP (research, faust spike)
Symptom/problem: choose how to embed statically compiled Faust C++ in this Flutter app.
Cause/facts (verified in pub cache flutter_soloud-4.1.7 + pub.dev archive of 5.6.1):
- 4.1.7 has NO createCustomAudioSource / setRealtimeStream / createCustomFilter; those arrived in
  5.3.0 (13 Nov 2026). Latest is 5.6.1 (19 Dec 2026, sdk >=3.11, flutter >=3.41; we have 3.12.2/3.44.6 ok).
- 5.x createCustomAudioSource(sampleRate, channels: Channels.mono, dspCallbackAddress: <native fn ptr>,
  singleInstance: true, ...) -> AudioSource. Native callback typedef SoLoudSourceDspCallback_t:
  unsigned (*)(float* buf, unsigned samplesToRead, unsigned bufferSize, unsigned channels,
  float sampleRate, double streamTime, double streamPosition, uint32_t* outHasEnded, void* userData);
  called synchronously from CustomAudioSourceInstance::getAudio() on SoLoud's mixer thread; buffer is
  planar (ch at buf + ch*bufferSize), return samples written, *outHasEnded=1 ends voice. Get the
  pointer address in Dart via DynamicLibrary.open(...).lookup<NativeFunction<...>>(sym).address.
- 5.0.0 (3 Sep 2026) migrated the plugin build to Dart build hooks (hook/build.dart, package:hooks +
  native_toolchain_c; replaces Android CMake). So 4.1.7 -> >=5.3 is a major build-system migration +
  API checks (web loader rename, audioVisualizationEvents replaces AudioData, NO_XIPH_LIBS now pubspec
  hooks.user_defines). Timebox the upgrade as its own spike.
- 4.1.7 stopgap: setBufferStream + addAudioDataStream exist (push PCM from Dart) but generation would
  run off the audio thread -> jitter; not recommended for rhythm.
- Route (i) own Oboe/AAudio: app has no app-level externalNativeBuild; minSdk 26; NDK 28.2.13676358 +
  CMake 3.22.1 installed; Oboe source ships in faust share\faust\android\app\oboe (Apache-2.0); NDK
  clang++ cross-compiles generated DSP: clang++ --target=aarch64-linux-android26 -O2 -std=c++17 -fPIC
  -shared -Wl,--gc-sections ... (quote '-Wl,--gc-sections' in PowerShell). Probe .so = 3.8 KB stripped
  per instrument (arm64), vs libflutter_soloud_plugin.so arm64 1,990,088 B -> size impact negligible.
  faust2android is bash/Linux+macOS-only (builds a whole standalone app, not a Flutter plugin).
- Thread-safety: compute only on audio thread; init/UI collection before stream start; setters are
  plain zone-float stores picked up at next compute block (use atomics/lock-free if strict); no
  smoothing inside our DSPs -> set bar params before the gate edge, smooth/ramp pulsar frequencies.
Applies to: future Faust integration task (sound engine upgrade item in PLAN.md §8).
```

---

## 6. Gotchas hit during the spike (fixed)

- `faust -O gen` wrote only the JSON in `gen/`; use explicit `-o gen/name.cpp` (JSON still goes next to the `.dsp`).
- Generated C++ expects `UI` methods with one `const char*` for `openVerticalBox`; two-arg stubs fail to compile.
- `pm.modeFilter` `gain` is not perceptual: see §5 entry 2 (t60 typo hid the `q` slider; Q-dependent level).
- First pulsar render clipped (peak 23) until formant peak-gain normalisation was added; breath at
  `noiseMix=1` nudged peak 1.16 until `breathScale` was lowered 1.5 → 0.9.
- PowerShell parses `-Wl,--gc-sections` as an array separator; quote it when calling NDK clang++.

## 7. v2 desktop iteration (2026-12-24, user ear feedback on v1)

User ear feedback: **v1 cell pulsar sounds static-laden; v1 BLE bar samples are very good — keep
that design direction.** Root-cause hypotheses tested in the renders below:
(H1) the 9 %-duty pulse train has rich broadband harmonics; (H2) breath noise (default
`noiseMix 0.15`, 500–3500 Hz bandpass, bypassing the formants) is a constant hiss; (H3) formant
`Q = 10` rings harshly. All v1 files are untouched (`ble_bar.dsp`, `cell_pulsar.dsp`, v1 WAVs);
`harness.cpp` keeps `-DGEN_BAR` / `-DGEN_PULSAR` and its v1 stats re-run **byte-identical**.
New sources: `cell_pulsar_v2.dsp`, `cell_membrane.dsp`, `ble_bar2.dsp`.

### 7.1 `cell_pulsar_v2.dsp` — smoother pulsar, selectable exciter

Controls (generated JSON diffed against this intended list: 13/13 labels match, 0 inputs / 1 output):

| label | init | min..max | step | note |
| :--- | ---: | :--- | ---: | :--- |
| `f0` | 73 | 40..200 Hz | 0.01 | as v1 |
| `formant1_freq` / `formant2_freq` / `formant3_freq` | 730 / 1090 / 2440 | 150..1200 / 400..3000 / 1000..4200 Hz | 0.1 | as v1 |
| `formant1_gain` / `formant2_gain` / `formant3_gain` | 1.0 / 0.55 / 0.25 | 0..1 | 0.001 | as v1 |
| `q` | **5** (v1 10) | 1..40 | 0.01 | lowered preset |
| `noiseMix` | **0** (v1 0.15) | 0..1 | 0.001 | breath off by default |
| `gain` | 0.7 | 0..1 | 0.001 | as v1 |
| `exciter` | 1 | 0..2 | 1 | 0 = wide pulse, 1 = granular, 2 = near-additive |
| `pulseWidth` | 0.40 | 0.05..0.60 | 0.001 | duty of exciter 0 |
| `outLP` | 1200 | 300..12000 Hz | 1 | gentle 2nd-order post lowpass |

Harness presets: ah (f0 73, 730/1090/2440, 1/0.55/0.25, **q 5**), ee (f0 98, 270/2290/3010,
1/0.50/0.35, **q 6**), oo (82, 300/870/2240, 1/0.45/0.22, q 5); all v2 renders use `noiseMix 0`,
`outLP 1200`, `pulseWidth 0.40`, `gain 0.7`. Formant bank, `t60(f) = ln(1000)·q/(πf)` and peak-gain
normalisation `norm(f)·5` are unchanged from v1 (identical definitions).

- **Exciter 0 — wide raised-cosine pulse train into the same 3-formant bank.** A 40 %-duty flat-top
  pulse with raised-cosine transitions of width `e = min(0.05, pw/2)` on both edges, DC removed
  (mean = `pw − e`), unit height; at `pw = 0.09` this is algebraically v1's Hann bump.
  **Gotcha found:** a *full-width* 40 % Hann/sin² bump has spectral zeros at `f·pw = 2,3,4…`; at ah
  (f0 73) the formant harmonics 730 Hz (10×f0, `f·pw = 4`) and 1090 Hz (15×f0, `f·pw = 6`) land
  exactly on zeros, so the bank is not excited: first render was peak 0.077, RMS 0.030, dominant
  146.5 Hz, centroid 231.7 Hz (MCP, 48 kHz) — a low buzz, not a vowel. Flat-top + raised-cosine
  edges keeps the wide 40 % duty and zero-slope edges while restoring formant lines (edge width
  ≈ v1 transition time): ah exc 0 is peak 0.426, RMS 0.108, dominant 729.5 Hz, centroid 570 Hz.
- **Exciter 1 — true granular pulsar, synthesised directly.** Every f0 period a raised-cosine
  (Hann) grain starts on each carrier: 0.35·sin(f0) plus `formant_gain_k`·sin(F_k), k = 1..3.
  Grain length `1.5/f0` (1.5 periods) so the current grain and the previous one overlap; window
  sum written explicitly from `ph = os.lf_sawpos(f0)`:
  `W(ph) = win(ph/1.5) + win((ph+1)/1.5)`, `win(x) = (x<1)·0.5(1−cos(2πx))`, continuous across
  the period wrap, then `×0.45`. No resonators, no broadband excitation → clean formant sidebands
  spaced f0. `W` is not symmetric around half a period, so carriers that are exact multiples of f0
  (the 0.35 fundamental and ah's F1 = 10·f0) got a DC term (dc −0.014, i.e. −43 dBFS); fixed with
  a 20 Hz first-order highpass on the exciter output (`dc −0.00008`, peak 0.553 → 0.529).
- **Exciter 2 — sine fundamental + formant resonators softly driven (near-additive, least static).**
  `0.35·sin(f0)` plus each mode filter driven at its own centre frequency by a tiny sine
  (`cDrive = 0.07`): because a resonator driven at resonance with peak-gain normalisation outputs
  `cDrive·5·formant_gain = 0.35·formant_gain` as a pure sine, this is additive sine synthesis with
  the resonators acting as clean narrow band-passes. Peak bound with all gains at 1 stays < 1.0 at
  gain 0.7.
- Selector `select2(exciter < 0.5, select2(exciter < 1.5, vC, vB), vA)`; breath is the v1
  bandpass noise gated by `noiseMix·0.9` (now 0 by default); output `fi.lowpass(2, min(outLP, 0.45·SR))`.
- DC / finite: all 11 v2 WAVs `nonfinite=0`, `over1.0=0`, `dc ≤ 1e-4`.

### 7.2 `cell_membrane.dsp` — struck circular membrane for cell

Controls (5/5 JSON labels match, 0 inputs / 1 output): `freq` 73 Hz (55..140), `decay` 2.5 s T60
(0.1..8), `brightness` 0.6 (0..1), `gate` 0 (0..1, rising-edge trigger, same protocol as ble_bar),
`gain` 0.8 (0..1). Six parallel `pm.modeFilter` modes:

| mode | Bessel zero | ratio to fundamental | base gain | T60 factor | brightness exp |
| :--- | :--- | ---: | ---: | ---: | ---: |
| 1 | j_0,1 = 2.4048 | 1.000 | 1.00 | 1.00 | 0 |
| 2 | j_1,1 = 3.8317 | 1.593 | 0.55 | 0.80 | 1.0 |
| 3 | j_2,1 = 5.1356 | 2.136 | 0.38 | 0.65 | 1.5 |
| 4 | j_0,2 = 5.5201 | 2.295 | 0.30 | 0.55 | 2.0 |
| 5 | j_3,1 = 6.3802 | 2.653 | 0.20 | 0.45 | 2.5 |
| 6 | j_1,2 = 7.0156 | 2.917 | 0.13 | 0.38 | 2.5 |

Ratio source: clamped circular membrane `f_mn = (j_mn / j_0,1)·f_11`, Bessel zeros from
Abramowitz & Stegun table 9.5, ratios 1, 1.593, 2.136, 2.295, 2.653, 2.917 … (Fletcher & Rossing,
*The Physics of Musical Instruments*, ch. 3; Wikipedia "Vibrations of a circular membrane").
Strike: same gate rising-edge noise burst as ble_bar, T60 10 ms (softer mallet), noise HP 25 Hz →
LP `400 + 4000·brightness²` Hz → ×0.5. Mode freqs `min(freq·ratio, 0.45·SR)`. `modeScale = 0.13`
(tuned down from 0.35 which clipped: peak 1.407 / over1.0=458 at 73 Hz, and from 0.15 which
clipped at the brightness=1.0 / 55 Hz extreme: peak 1.098). Final: 73 Hz peak 0.523, brightness 1.0
at 55 Hz peak 0.952 (no clip), 140 Hz peak 0.727.
**Known behaviour — strike-realisation spread:** the low modes have ~1 Hz bandwidth, so a 10 ms
noise burst excites them with large per-strike variance. Over 8 trigger offsets at 73 Hz the final
scale 0.13 gives peaks 0.156–0.785, RMS 0.0091–0.0797, never clipping in the sample. v1 `ble_bar`
has the same physics (220 Hz offsets 0/2205/4410/6615 → peaks 0.630/0.787/0.432/1.750 at its
unchanged scale), so this is inherited from the shared gate-edge noise-burst design, not new to
the membrane.

### 7.3 `ble_bar2.dsp` — material selector + 0.45·SR clamp (v1 `ble_bar.dsp` untouched)

Controls (6/6 JSON labels match, 0 inputs / 1 output): `freq` 330 (80..1200), `decay` 0.9
(0.05..4) s, `brightness` 0.6 (0..1), `gate` 0 (0..1), `gain` 0.8 (0..1), `material` 0 (0..2,
step 1). Same exciter as v1 (gate edge, noise burst T60 6 ms, HP 40 Hz, ×0.5) with material strike
cutoff `cutBase + cutSpan·brightness²`. Shared brightness exponents 0 / 1.0 / 1.5 / 2.0 / 2.5.

| material | mode ratios | base gains (modes 1..5) | T60 factors | decayMul | cutBase+span | modeScale |
| :--- | :--- | :--- | :--- | ---: | :--- | ---: |
| 0 marimba | 1, 3.99, 10.15, 18.20, 29.60 | 1.00, 0.42, 0.20, 0.09, 0.04 | 1.00, 0.65, 0.42, 0.28, 0.18 | 1.0 | 600 + 9000 | 0.40 |
| 1 vibraphone | 1, 4.00, 10.00, 18.20, 29.60 | 1.00, 0.30, 0.12, 0.05, 0.02 | 1.00, 0.85, 0.65, 0.50, 0.40 | 2.0 | 400 + 5000 | 0.42 |
| 2 metal / free bar | 1, 2.756, 5.404, 8.933, 13.344 | 1.00, 0.50, 0.30, 0.18, 0.10 | 1.00, 0.85, 0.70, 0.55, 0.45 | 1.6 | 1000 + 12000 | 0.32 |

Metal ratios are the uniform free-free Euler–Bernoulli beam overtones `(β_n/β_1)²` with
β_n L = 4.730, 7.853, 10.996, 14.137, 17.279. Marimba/vibraphone are tuned 1:4:10 bars
(marimba table identical to v1).

**Nyquist clamp fix/verification:** `maxF = 0.45·SR` (v1 used 0.42·SR). At `freq = 1200` marimba
modes 4 (21840 Hz) and 5 (35520 Hz) exceed 0.45·SR (19845 Hz at 44.1 kHz) and are clamped to the
ceiling; v1 clamped them to 18522 Hz. Measured (`faust-mcp compare`, 44.1 kHz, same gate trigger):
- freq 330 marimba vs v1: **`identical: true`, max_abs 0** — the marimba table reproduces v1
  sample-for-sample while the clamp is inactive.
- freq 1200 marimba vs v1: differs only slightly — `max_abs 2.76e-4` at frame 85, `max_rel 2.8e-4`
  (~−71 dB relative); peak 0.558 (bar2) vs 0.557 (v1), RMS 0.0553 both, dominant 1200.5 Hz both,
  centroid 1201.3 Hz both, lastAbove−60 dB 0.93 s both, clipped 0. So the clamp change is
  inaudible at max fundamental but now guarantees modes ≤0.45·SR.
- Row `bar2_marimba_1200.wav` in the harness stats gives the same peak 0.5575 / RMS 0.0553.
- Extremes at 220 Hz, brightness 1.0, gain 0.8: peaks marimba 0.991 (same as v1), vibraphone
  0.965, metal 0.883 — no clip. At brightness 1.0 **and** gain 1.0 all three exceed 1.0
  (1.10–1.24), same convention as v1 (gain 0.8 nominal).

### 7.4 Exact commands (PowerShell 7, from `faust/`)

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
foreach ($n in "cell_pulsar_v2","cell_membrane","ble_bar2") {
  & $faust -lang cpp -json -o "gen/$n.cpp" "$n.dsp"          # exit 0 each
  if (Test-Path "$n.dsp.json") { Move-Item -Force "$n.dsp.json" gen\ }   # JSON still lands beside .dsp
}
g++ -O2 -std=c++17 -DGEN_BAR      harness.cpp -o out/harness_bar.exe
g++ -O2 -std=c++17 -DGEN_PULSAR   harness.cpp -o out/harness_pulsar.exe
g++ -O2 -std=c++17 -DGEN_PULSAR2  harness.cpp -o out/harness_pulsar2.exe
g++ -O2 -std=c++17 -DGEN_MEMBRANE harness.cpp -o out/harness_membrane.exe
g++ -O2 -std=c++17 -DGEN_BAR2     harness.cpp -o out/harness_bar2.exe
./out/harness_pulsar2.exe  out | Tee-Object out/stats_pulsar2.txt
./out/harness_membrane.exe out | Tee-Object out/stats_membrane.txt
./out/harness_bar2.exe     out | Tee-Object out/stats_bar2.txt
# v1 regression: re-running harness_bar / harness_pulsar gave stats byte-identical to §3 files

# MCP second opinion (faust-mcp 0.3.1 cli, WASM compiler/engine)
$cli = "$env:USERPROFILE\.config\opencode\faust-agent-kit\packages\faust-mcp\src\cli.js"
node $cli compile cell_pulsar_v2.dsp    # ok=true, 0 in / 1 out / 13 controls
node $cli compile cell_membrane.dsp     # ok=true, 0 in / 1 out / 5 controls
node $cli compile ble_bar2.dsp          # ok=true, 0 in / 1 out / 6 controls
# pulsar (48 kHz default): ah/ee preset params + --param exciter=0|1|2 + --param pulseWidth/outLP/q/noiseMix --seconds 1.5
node $cli render cell_pulsar_v2.dsp --param f0=73 --param formant1_freq=730 --param formant2_freq=1090 `
  --param formant3_freq=2440 --param formant1_gain=1 --param formant2_gain=0.55 --param formant3_gain=0.25 `
  --param q=5 --param noiseMix=0 --param gain=0.7 --param exciter=0 --param pulseWidth=0.4 --param outLP=1200 --seconds 1.5
# membrane / bar2 aligned with the harness noise segment (same trigger frame 2205 at 44.1 kHz -> stats match native exactly):
node $cli render cell_membrane.dsp --param freq=73 --param decay=2.5 --param brightness=0.6 --param gain=0.8 `
  --sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0 --seconds 4 --describe decay:30,centroid
node $cli render ble_bar2.dsp --param freq=330 --param decay=0.9 --param brightness=0.6 --param gain=0.8 `
  --param material=1 --sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0 --seconds 2.5 --describe decay:30,centroid
node $cli compare ble_bar2.dsp --other ble_bar.dsp --param freq=1200 --param decay=0.9 --param brightness=0.6 `
  --param gain=0.8 --param gate=1 --seconds 1.5 --sr 44100
# independent WAV re-parse: PowerShell script (RIFF/WAVE, fmt=1, ch=1, 44100, 16-bit, expected frame counts,
# nonzero samples, peak/rms + v1/v1like sample diff) -> out/verify_wav_v2_powershell.txt (ALL_WAV_OK=True)
```

### 7.5 Harness stats (44.1 kHz, 16-bit mono WAV; all `nonfinite=0`, `over1.0=0`)

**cell_pulsar_v2** (all 4.00 s; `pulseWidth 0.40`, `outLP 1200`, `noiseMix 0` unless noted):

| file | peak | RMS (dBFS) | tail 0.5 s | dc | settings |
| :--- | ---: | ---: | ---: | ---: | :--- |
| `pulsar_v2_ah_exc_a.wav` | 0.4655 | 0.1179 (−18.57) | −18.63 | −0.00002 | ah q5 exc 0 |
| `pulsar_v2_ee_exc_a.wav` | 0.3937 | 0.1719 (−15.29) | −15.29 | −0.00003 | ee q6 exc 0 |
| `pulsar_v2_ah_exc_b.wav` | 0.5294 | 0.1861 (−14.60) | −14.58 | −0.00008 | ah q5 exc 1 (granular) |
| `pulsar_v2_ee_exc_b.wav` | 0.4630 | 0.1823 (−14.78) | −14.78 | −0.00010 | ee q6 exc 1 |
| `pulsar_v2_ah_exc_c.wav` | 0.3556 | 0.1827 (−14.76) | −14.76 | −0.00000 | ah q5 exc 2 (near-additive) |
| `pulsar_v2_ee_exc_c.wav` | 0.3382 | 0.1820 (−14.80) | −14.80 | −0.00001 | ee q6 exc 2 |
| `pulsar_v2_diag_v1like.wav` | 0.5137 | 0.0992 (−20.07) | −20.09 | −0.00000 | ah exc 0, pw 0.09, q 10, noise 0.15, outLP 12000 ≈ v1 |
| `pulsar_v2_diag_a_pw09_q10_noLP.wav` | 0.4593 | 0.0970 (−20.27) | −20.33 | −0.00000 | H1 A/B: 9 % duty, q10, breath 0, no LP |
| `pulsar_v2_diag_a_pw40_q10_noLP.wav` | 0.3315 | 0.0803 (−21.91) | −21.97 | −0.00001 | H1 A/B: 40 % duty, q10, breath 0, no LP |
| `pulsar_v2_diag_b_breath.wav` | 0.5481 | 0.1863 (−14.60) | −14.57 | −0.00008 | H2 A/B: exc 1 ah + noiseMix 0.15 |
| `pulsar_v2_diag_a_q10.wav` | 0.2894 | 0.0764 (−22.33) | −22.39 | −0.00001 | H3 A/B: exc 0 ah q 10, pw 0.40, outLP 1200 |

v1 reference `cell_pulsar_ah.wav`: peak 0.5133, RMS 0.0992. `pulsar_v2_diag_v1like.wav` matches
its level stats (0.5137 / 0.0992); sample-by-sample diff is max_abs 0.0438, RMS diff 0.00815
(−21.7 dB rel) — the residual is the always-in-chain `outLP(2, 12000)` phase response (spectrum and
level agree; see MCP centroid 2421.6 vs 2593.3 Hz).

**cell_membrane** (4.00 s, decay 2.5 s, brightness 0.6, gain 0.8):

| file | peak | RMS (dBFS) | tail 0.5 s | note |
| :--- | ---: | ---: | ---: | :--- |
| `membrane_73.wav` | 0.5227 | 0.0594 (−24.53) | −98.91 | freq 73 |
| `membrane_98.wav` | 0.4980 | 0.0568 (−24.92) | −99.23 | freq 98 |
| `membrane_123.wav` | 0.4700 | 0.0536 (−25.41) | −99.66 | freq 123 |

**ble_bar2** (2.50 s notes, decay 0.9 s, brightness 0.6, gain 0.8; demo segments 1.8 s):

| file | peak | RMS (dBFS) | tail 0.5 s |
| :--- | ---: | ---: | ---: |
| `bar2_marimba_220 / 330 / 440.wav` | 0.7871 / 0.6766 / 0.7403 | 0.0748 / 0.0668 / 0.0596 | −145.67 / −146.54 / −147.64 |
| `bar2_vibraphone_220 / 330 / 440.wav` | 0.7063 / 0.5551 / 0.5986 | 0.0960 / 0.0869 / 0.0800 | −78.60 / −79.32 / −80.08 |
| `bar2_metal_220 / 330 / 440.wav` | 0.7728 / 0.6661 / 0.5826 | 0.0808 / 0.0748 / 0.0645 | −96.31 / −97.20 / −98.41 |
| `bar2_demo2.wav` (16.20 s) | 0.7871 | 0.0905 (−20.87) | −69.23 |
| `bar2_marimba_1200.wav` | 0.5575 | 0.0553 (−25.15) | −148.14 |

### 7.6 MCP second opinion (WASM compiler/engine)

Pulsar v2 at 48 kHz (1.5 s; `clipped=0`, `nonFinite=0`, `lastAbove−60 = 1.50 s` steady):

| config | peak | RMS | dominant Hz | centroid Hz |
| :--- | ---: | ---: | ---: | ---: |
| v1 `cell_pulsar` ah (q10, breath 0.15) | 0.477 | 0.0913 | 729.5 | 2593.3 |
| v1 `cell_pulsar` ee | 0.222 | 0.0711 | 293.0 | 2972.3 |
| v2 ah exc 0 (wide pulse) | 0.426 | 0.1082 | 729.5 | 570.2 |
| v2 ah exc 1 (granular) | 0.530 | 0.1859 | 729.5 | 765.3 |
| v2 ah exc 2 (near-additive) | 0.346 | 0.1812 | 73.2 | 325.0 |
| v2 ee exc 0 | 0.362 | 0.1577 | 196.3 | 332.2 |
| v2 ee exc 1 | 0.463 | 0.1823 | 269.5 | 519.2 |
| v2 ee exc 2 | 0.330 | 0.1806 | 96.7 | 238.6 |
| v2 diag v1like | 0.477 | 0.0913 | 729.5 | 2421.6 |
| v2 diag a pw09 q10 (no breath, no LP) | 0.421 | 0.0891 | 729.5 | 722.7 |
| v2 diag a pw40 q10 (no breath, no LP) | 0.304 | 0.0738 | 729.5 | 653.0 |
| v2 diag a pw40 q5 (no LP) | 0.474 | 0.1128 | 729.5 | 636.7 |
| v2 diag a pw40 q10 (LP 1200) | 0.265 | 0.0703 | 729.5 | 594.0 |
| v2 diag b ah + breath 0.15 | 0.543 | 0.1860 | 729.5 | 999.9 |

Membrane / bar2 at 44.1 kHz with the aligned gate trigger (`--at 2205 gate=1`, `--at 3087 gate=0`):
peak/RMS reproduce the native harness numbers in §7.5 **exactly** (WASM == native given the same
noise segment), all clipped 0 / nonFinite 0.

| render | peak | RMS | dominant Hz | centroid Hz | last>−60 dB s | decay:30 s |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| membrane 73 Hz | 0.523 | 0.0594 | 72.7 | 77.0 | 2.43 | 1.10 |
| membrane 98 Hz | 0.498 | 0.0568 | 96.9 | 102.7 | 2.44 | 1.18 |
| membrane 123 Hz | 0.470 | 0.0536 | 123.8 | 128.3 | 2.45 | 1.23 |
| bar2 marimba 220 / 330 / 440 | 0.787 / 0.677 / 0.740 | 0.0748 / 0.0668 / 0.0596 | 220.7 / 331.1 / 438.7 | 221.7 / 331.4 / 442.7 | 0.92 / 0.93 / 0.90 | 0.46 / 0.46 / 0.45 |
| bar2 vibraphone 220 / 330 / 440 | 0.706 / 0.555 / 0.599 | 0.0960 / 0.0869 / 0.0800 | 220.7 / 331.1 / 438.7 | 286.5 / 368.3 / 520.4 | 1.81 / 1.84 / 1.81 | 0.91 / 0.91 / 0.91 |
| bar2 metal 220 / 330 / 440 | 0.773 / 0.666 / 0.583 | 0.0808 / 0.0748 / 0.0645 | 220.7 / 331.1 / 438.7 | 257.1 / 408.0 / 533.9 | 1.43 / 1.44 / 1.44 | 0.73 / 0.71 / 0.72 |
| bar2 marimba 1200 (clamp probe) | 0.558 | 0.0553 | 1200.5 | 1201.3 | 0.93 | 0.46 |

Membrane extremes (aligned): 55 Hz dark 0.281 / bright 0.952; 140 Hz dark 0.250 / bright 0.727;
all clipped 0. Note MCP 48 kHz `--param gate=1` (trigger at sample 0) gives membrane peak 0.39 at
modeScale 0.19 / 0.31 at 0.13 — not a level mismatch, just a different slice of the white-noise
burst (noise realisation spread, §7.2). Use the aligned trigger for level comparisons.

### 7.7 Static diagnosis — which hypotheses the A/B renders support

- **H2 (breath hiss) — strongly supported, largest measurable contributor.** In v1-style ah
  (9 % pulse, q10, no LP), switching breath from 0 to `noiseMix 0.15` moves the MCP spectral
  centroid from 722.7 Hz to 2421.6 Hz (×3.4, +1700 Hz) while RMS barely changes (0.0891 → 0.0913,
  +0.2 dB). v1's ah centroid (2593 Hz) is therefore essentially breath-dominated: the band-passed
  noise (500–3500 Hz, added after the formants, not shaped by Q) is constant and unfiltered by
  pitch, exactly the "static hiss" percept, even though it is ~14 dB below the tone. In v2
  exciter 1 ah, breath 0.15 raises centroid 765.3 → 999.9 Hz (+235 Hz) with RMS unchanged
  (0.1859 → 0.1860). Making `noiseMix` default 0 and adding the 1200 Hz output lowpass targets this.
- **H1 (9 % pulse broadband harmonics) — partial support.** Holding q10, breath 0, no LP fixed,
  widening the pulse 9 % → 40 % drops centroid 722.7 → 653.0 Hz (−10 %), RMS 0.0891 → 0.0738
  (−1.6 dB) and peak 0.421 → 0.304: fewer/weaker high lines, a smoother vowel. The formant bank
  clamps the centroid near F1 either way, so the scalar change is modest; in v1's full stack
  centroid was 2593 Hz. Caveat: a pure full-width 40 % Hann bump is self-defeating (its spectral
  zeros sit on ah's 730/1090 Hz formants, leaving only 73/146 Hz leakage: centroid 232 Hz,
  peak 0.077) — the flat-top raised-cosine-edge pulse keeps formant excitation.
- **H3 (Q = 10 rings harshly) — weak in centroid, clear in level/ringing.** At pw 0.40, breath 0,
  outLP 1200: q10 vs q5 → centroid 594.0 vs 570.2 Hz (−24 Hz, −4 %), but RMS 0.0703 vs 0.1082
  (+3.7 dB for q5) and peak 0.265 vs 0.426; without LP, centroid 653.0 vs 636.7 Hz (−16 Hz) and
  RMS 0.0738 vs 0.1128 (+3.7 dB). So q10 mainly narrows/peaks the resonant harmonics (it also
  shortens resonance T60 at F1 from 9.6 ms at q10 to 4.8 ms at q5); whether the remaining
  "ringing" harshness is audible needs the ear test, but lower Q removes the resonant peaking and
  is included (presets q = 5/6).
- **Net v1 → v2 (exc 0, ah)**: peak 0.477 → 0.426, RMS 0.091 → 0.108, dominant 729.5 Hz unchanged,
  centroid 2593 → 570 Hz (−78 %). Risks to listen for: exc 2 is fundamental-dominant (73 Hz,
  centroid 325 Hz) and could sound dull; exc 0 is dullest of the pulse/granular pair (centroid
  570 Hz vs exc 1 765 Hz).

### 7.8 Proposed ear-test order (first 4)

1. `out/pulsar_v2_ah_exc_c.wav` — cleanest, least static (near-additive baseline).
2. `out/pulsar_v2_ah_exc_b.wav` — granular pulsar, the new signature candidate.
3. `out/pulsar_v2_ah_exc_a.wav`, then `out/cell_pulsar_ah.wav` (v1 A/B reference) — wide pulse.
4. `out/membrane_73.wav` then `out/membrane_98.wav` — struck-membrane cell alternative.
Then `out/bar2_demo2.wav` (marimba → vibraphone → metal, 220/330/440 each) to confirm the bar
direction is preserved and judge the new materials.

### 7.9 Proposed LEARNINGS.md entries (text only — LEARNINGS.md was NOT edited)

```
## 2026-12-24 - Faust pulsar/membrane iteration: pulse width vs formants, noise-burst variance (faust v2)
Symptom/problem: widening v1's 9 % Hann glottal pulse to 40 % duty made the 3-formant ah render
tiny/dull (peak 0.077, dominant 146 Hz, centroid 232 Hz).
Cause/facts: a 0.40-period sin^2 bump has spectral zeros at f*pw = 2,3,4...; at f0=73 Hz the ah
formants 730 Hz (10*f0, f*pw=4) and 1090 Hz (15*f0, f*pw=6) sit on zeros -> no formant excitation.
Fix/workaround: use a wide flat-top pulse (duty pw) with raised-cosine transitions of width
e = min(0.05, pw/2) on both edges, DC-remove by subtracting (pw - e); at pw 0.09 this equals v1's
Hann bump. Result ah exc_a peak 0.426 RMS 0.108 dominant 729.5 Hz. Also: overlap-add Hann grain
train W(ph)=win(ph/1.5)+win((ph+1)/1.5) is asymmetric -> carriers at multiples of f0 get DC
(dc -0.014); add fi.highpass(1,20) on that exciter (dc -0.00008).
Applies to: faust/cell_pulsar_v2.dsp and any pulse/grain excited formant synth.

## 2026-12-24 - faust-mcp render vs native harness: align the gate trigger when comparing levels (faust v2)
Symptom/problem: same program (cell_membrane/ble_bar) gives very different RMS/peak from MCP render
(default gate=1 triggers at sample 0) vs faust/harness.cpp (gate edge after 0.05 s pre-roll).
Cause/facts: noise-burst excited narrow modes (BW ~1 Hz at T60 2.5 s / 73 Hz) are excited by a
different slice of the deterministic noise -> per-strike amplitude spread of 10-15 dB. Not engine
mismatch: v1 ble_bar at 220 Hz over trigger offsets 0/2205/4410/6615 gave peaks 0.63/0.79/0.43/1.75.
Fix/workaround: MCP render with `--sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0`
reproduces the native harness WAV stats exactly (membrane peak 0.523 RMS 0.0594 etc.). For 48 kHz
second opinions either use this aligned 44.1 kHz form or expect different realisation levels.
faust-mcp compare also works as an equivalence check: ble_bar2 material 0 at 330 Hz is identical
to ble_bar (identical:true); at 1200 Hz the 0.45*SR vs 0.42*SR mode clamp differs by max_abs
2.76e-4 (~-71 dB rel), peak 0.558 vs 0.557.
Applies to: any faust-mcp render of noise-burst modal instruments and all future harness/MCP A/Bs.

## 2026-12-24 - v1 pulsar static diagnosis: breath noise dominates spectral centroid (faust v2)
Symptom/problem: v1 cell_pulsar sounds static-laden.
Cause/facts (measured A/B, MCP 48 kHz): ah at 9 % pulse/q10/no LP, breath 0 -> 0.15 moves centroid
722.7 -> 2421.6 Hz (+1700 Hz) with RMS +0.2 dB; v1 ah centroid 2593 Hz is breath-dominated.
Pulse 9 % -> 40 % at fixed q10/no breath: centroid -10 %, RMS -1.6 dB. Q10 -> Q5: centroid -4 %,
RMS +3.7 dB (q10 narrows/peaks resonances). v2 fixes: noiseMix default 0, q presets 5-6, wide
pulse with raised-cosine edges, outLP 1200 Hz 2nd-order -> ah exc0 centroid 570 Hz (-78 %).
Applies to: tuning cell_pulsar_v2 / judging static vs breath in formant-drone renders.
```

---

## 8. v3 desktop iteration (2026-12-24, user ear feedback on v2)

User ear feedback driving v3: (1) membrane is nice in **higher** pitches; (2) bar is good — keep v1
`ble_bar` design/materials as-is; (3) pulsar v2 **exciter-c** is the best of the pulsars but needs
**lower pitch**. New/edited sources: `cell_pulsar_v3.dsp` (new, copy of v2 with `exciter` default 2),
`classic_ping.dsp` (new), `cell_membrane.dsp` (**one parameter range only**: `freq` slider max
140 → 240 Hz; DSP compute unchanged — old `membrane_73/98/123.wav` re-render byte-identical).
`ble_bar.dsp`, `cell_pulsar_v2.dsp`, `ble_bar2.dsp` and all v1/v2 WAVs untouched.
`harness.cpp` extended with `-DGEN_PULSAR3`, `-DGEN_MEMBRANE3`, `-DGEN_CLASSIC` (v1/v2 branches untouched).

### 8.1 `cell_pulsar_v3.dsp` — exc-c at lower pitch, transposed formants

Copy of `cell_pulsar_v2.dsp`; diff is only `declare name/version/description` and `exciter` default
1 → 2 (all 13 controls keep the same labels/ranges; native + MCP compile ok, 0 in / 1 out). Lower
pitch is done through harness params, same gain staging as v2 `pulsar_v2_ah_exc_c.wav` (ah preset:
`formant1/2/3_gain = 1 / 0.55 / 0.25`, `q = 5`, `noiseMix = 0`, `gain = 0.7`, `exciter = 2`,
`pulseWidth = 0.40`, `outLP = 1200`, 4.00 s, 44.1 kHz). Formants scaled by `×f0/73` (vowel transposed
down with pitch); one control render keeps fixed ah formants 730/1090/2440 at f0 55.

| file | f0 Hz | F1 / F2 / F3 Hz | peak | RMS dBFS | MCP dom Hz | MCP centroid Hz |
| :--- | ---: | :--- | ---: | ---: | ---: | ---: |
| `pulsar_v3_f0_73_ah_scaled.wav` | 73 | 730 / 1090 / 2440 | 0.3556 | −14.76 | 73.2 | 325.0 |
| `pulsar_v3_f0_65_ah_scaled.wav` | 65 | 650 / 970.55 / 2172.60 | 0.3609 | −14.74 | 64.5 | 300.8 |
| `pulsar_v3_f0_55_ah_scaled.wav` | 55 | 550 / 821.23 / 1838.36 | 0.3666 | −14.71 | 55.7 | 268.4 |
| `pulsar_v3_f0_49_ah_scaled.wav` | 49 | 490 / 731.64 / 1637.81 | 0.3699 | −14.70 | 49.8 | 244.0 |
| `pulsar_v3_f0_55_ah_unscaled.wav` (control) | 55 | 730 / 1090 / 2440 | 0.3564 | −14.76 | 55.7 | 308.2 |

All 5 finite/non-clipping (`nonfinite=0 over1.0=0`, `dc ≤ 1e-5`), tails steady at −14.7 dBFS.
`pulsar_v3_f0_73_ah_scaled.wav` is **byte-identical** (SHA-256 equal) to `pulsar_v2_ah_exc_c.wav`,
proving the v3 copy changes nothing at the v2 reference point. MCP (48 kHz WASM, 1.5 s, `--describe
centroid`) agrees on level within ~2–4 % and shows the expected split: scaling formants with f0
lowers centroid 325 → 244 Hz while the control at f0 55 with fixed ah formants stays 308 Hz; dominant
is always the exciter-2 fundamental (harmonic pitch line) not F1, consistent with §7.6 (exc 2 ah
dominant 73.2 Hz). Because exciter 2 is a pure sine at f0 + three pure sine formant lines, the
scaled renders move both the fundamental and the vowel down together; the unscaled render keeps the
vowel colour while only the fundamental drops (ear must decide which reads as "less static, low").

### 8.2 `cell_membrane.dsp` — higher fundamentals × decays

Only change to the DSP file: `freq` hslider max 55..**240** Hz (was 140; needed so higher-pitch
renders are valid in a Faust host and in MCP — no compute/`modeScale` change). Brightness 0.6
(default), gain 0.8, 3.00 s per strike, trigger at 0.05 s / 20 ms gate pulse (frame 2205 / 3087).

| file | decay T60 s | peak | RMS dBFS | tail 0.5 s dBFS | MCP dom / centroid Hz |
| :--- | ---: | ---: | ---: | ---: | :--- |
| `membrane_110_d1p2.wav` | 1.2 | 0.4837 | −27.10 | −141.97 | 110.4 / 112.4 |
| `membrane_110_d2p5.wav` | 2.5 | 0.4851 | −23.89 | −75.38 | 110.4 / 117.6 |
| `membrane_147_d1p2.wav` | 1.2 | 0.4385 | −28.00 | −142.87 | 148.0 / 149.7 |
| `membrane_147_d2p5.wav` | 2.5 | 0.4397 | −24.80 | −76.27 | 148.0 / 156.1 |
| `membrane_196_d1p2.wav` | 1.2 | 0.3839 | −29.96 | −145.04 | 196.5 / 200.8 |
| `membrane_196_d2p5.wav` | 2.5 | 0.3847 | −26.78 | −78.42 | 196.5 / 211.5 |
| `membrane_220_d1p2.wav` | 1.2 | 0.3635 | −30.98 | −146.22 | 220.7 / 226.4 |
| `membrane_220_d2p5.wav` | 2.5 | 0.3642 | −27.81 | −79.59 | 220.7 / 239.9 |
| `membrane_demo3.wav` (24 s, 8 strikes) | — | 0.4851 | −26.86 | −79.59 | — |

All `nonfinite=0 over1.0=0 dc=0`; MCP aligned renders reproduce peak/RMS exactly. Which range avoids
the muddy low register: v2's 73–123 Hz default sits in the sub/chest zone (fundamental 73 Hz in §7.5 /
§7.6); **110–220 Hz is the clear higher register**. 110 Hz is already out of the sub-bass but still
warm/low; **147–220 Hz** is where the membrane reads as a pitched drum rather than a thump (MCP
centroid stays within 2–9 % of the fundamental, i.e. overtones are weak and the pitch is unambiguous;
the 220 Hz / 2.5 s combination is the brightest/clearest, 196 Hz the middle). Decay 1.2 s gives a
tight "tok", 2.5 s a ringing drum; both leave plenty of headroom (peak ≤ 0.49).

### 8.3 `classic_ping.dsp` — soft sparse ping for Classic

New instrument to replace the harsh square Classic sound. Reuses the **ble_bar2 metal / free-free
beam** modal table verbatim (ratios 1 : 2.756 : 5.404 : 8.933 : 13.344, base gains 1/0.50/0.30/0.18/
0.10, T60 factors 1/0.85/0.70/0.55/0.45, brightness exponents 0/1/1.5/2/2.5, `decayMul 1.6`,
`modeScale 0.32`, bar2-metal strike noise HP 40 / burst T60 6 ms / cutoff 1000+12000·b²), plus two
softening stages: a **12 ms raised-cosine output attack** (`0.5·(1−cos(π·min(since,attN)/attN))`,
sample counter reset on the gate rising edge) and a 2nd-order **post lowpass `lp` control default
600 Hz** (range 200..5000). Controls (6/6 JSON labels match intended, 0 in / 1 out): `freq` 262
(80..1200 Hz), `decay` 0.9 (0.05..4 s), `brightness` 0.6 (0..1), `lp` 600 (200..5000 Hz), `gate` 0
(0..1), `gain` 0.6 (0..1, conservative velocity headroom). Render settings: decay 0.9, brightness
0.6, lp 600, gain 0.6, 2.50 s per ping, trigger at 0.05 s / 20 ms gate pulse.

| file | pitch Hz | peak | RMS dBFS | tail 0.5 s dBFS | MCP dom / centroid Hz |
| :--- | ---: | ---: | ---: | ---: | :--- |
| `classic_ping_196.wav` | 196 | 0.4478 | −24.44 | −98.50 | 196.5 / 218.0 |
| `classic_ping_262.wav` | 262 | 0.4070 | −25.38 | −99.43 | 261.1 / 287.2 |
| `classic_ping_330.wav` | 330 | 0.3712 | −26.05 | −100.09 | 331.1 / 359.7 |
| `classic_ping_demo.wav` (7.5 s) | 196 → 262 → 330 | 0.4478 | −25.24 | −100.09 | strikes 2.5 s apart |

All `nonfinite=0 over1.0=0 dc=0`; peaks 0.37–0.45 ≤ 0.6 target, ~3.5 dB below the 0.8-gain v1 bar
files. MCP aligned render matches native peak/RMS exactly; MCP `--describe attack` reports attack
0.06 s (slow, soft) and decay:30 0.73 s at 262 Hz. Centroid 218–360 Hz (vs square Classic which
would sit far higher) — a mellow low-passed metallic ping; ear must confirm it replaces the square
without being too dull (brightness and lp are the two knobs).

### 8.4 Gates, MCP second opinion, verification, regression

- Native: `faust -lang cpp -json -o gen/<n>.cpp <n>.dsp` exit 0 for `cell_pulsar_v3`,
  `classic_ping`, `cell_membrane`; JSON moved to `gen/`. Control lists diffed against intended:
  `cell_pulsar_v3` 13/13 labels/init/ranges (= v2 except exciter init 2), `cell_membrane` 5/5
  (`freq` max 240), `classic_ping` 6/6.
- MCP (faust-mcp 0.3.1 CLI): `compile` ok for all three; renders in `out/mcp_v3.txt` (pulsar v3 at
  48 kHz, membrane and classic aligned at 44.1 kHz with `--param gate=0 --at 2205 gate=1 --at 3087
  gate=0`), `clipped=0 nonFinite=0` everywhere.
- Harness stats: `out/stats_pulsar3.txt`, `out/stats_membrane3.txt`, `out/stats_classic.txt`.
  Builds: `g++ -O2 -std=c++17 -DGEN_PULSAR3 harness.cpp -o out/harness_pulsar3.exe` (and
  `-DGEN_MEMBRANE3` → `harness_membrane3.exe`, `-DGEN_CLASSIC` → `harness_classic.exe`).
- Independent WAV re-parse: `out/verify_wav_v3_powershell.txt` — all 18 new WAVs `ALL_WAV_OK=True`
  (RIFF/WAVE, PCM=1, mono, 44100 Hz, 16-bit, expected frame counts, non-zero, peak < 1).
- Regression: fresh rebuild + rerun of `harness_bar.exe` produces all 8 `ble_bar*.wav`
  **byte-identical** (SHA-256) to v1; rebuilt `harness_membrane.exe` reproduces `membrane_73/98/123.wav`
  byte-identical; `harness_pulsar2.exe` reproduces all 11 `pulsar_v2_*.wav` byte-identical.
  Hashes before/after: only `cell_membrane.dsp` and `gen/cell_membrane.dsp.json` changed among pre-v3
  files (`out/_hashes_before_v3.txt` is the before-snapshot; `ble_bar.dsp`, `cell_pulsar_v2.dsp`,
  `ble_bar2.dsp`, all v1/v2 WAVs unchanged).

### 8.5 Proposed ear-test order (4–6 files)

1. `out/pulsar_v3_f0_55_ah_scaled.wav` — exc-c at f0 55 with vowel transposed down (main candidate).
2. `out/pulsar_v3_f0_55_ah_unscaled.wav` — same low f0, formants fixed at 730/1090/2440 (A/B control:
   separates pitch-lowering from formant-lowering).
3. `out/pulsar_v3_f0_49_ah_scaled.wav` — lowest pitch; and `out/pulsar_v2_ah_exc_c.wav`
   (f0 73 reference; same as `pulsar_v3_f0_73_ah_scaled.wav`).
4. `out/membrane_demo3.wav` (24 s: 110/147/196/220 Hz × 1.2/2.5 s) — which membrane pitch/decay is
   right; spot-check `out/membrane_196_d2p5.wav` and `out/membrane_220_d2p5.wav`.
5. `out/classic_ping_demo.wav` (196 → 262 → 330 Hz, 2.5 s apart) + `out/classic_ping_262.wav` —
   is the soft ping an acceptable replacement for the square Classic?

### 8.6 Proposed LEARNINGS.md entries (text only — v3, merged into LEARNINGS by integration)

```
## 2026-12-24 - Faust v3: lower-pitch pulsar formant scaling, membrane freq range, classic_ping (faust v3)
Symptom/problem: ear feedback - exc-c pulsar needs lower pitch, membrane better at higher pitches,
Classic square too harsh; need renders + a soft ping candidate.
Fix/workaround:
- cell_pulsar_v3.dsp = copy of v2 with exciter default 2 (same 13 controls). Lower pitch via params:
  scale ah formants by f0/73 (f0 73/65/55/49 -> F1 730/650/550/490 etc), same gain staging as v2
  exc_c (q 5, gains 1/0.55/0.25, noiseMix 0, gain 0.7, outLP 1200). f0=73 render is byte-identical to
  pulsar_v2_ah_exc_c.wav. Control f0=55 unscaled formants (730/1090/2440): MCP centroid 268 (scaled)
  vs 308 Hz (unscaled); dominant is the exc-2 fundamental (f0) in all cases. MCP compile/render 48k,
  native harness 44.1k.
- cell_membrane.dsp: freq hslider max 140 -> 240 needed for higher-pitch renders (MCP refuses params
  outside the slider range unless --clamp; generated C++ does not clamp). No compute change; old
  membrane renders byte-identical. Renders 110/147/196/220 Hz x decay 1.2/2.5 s (brightness 0.6,
  gain 0.8, 3 s): peaks 0.36-0.49, MCP aligned (--at 2205 gate=1 --at 3087 gate=0) matches native
  exactly. 147-220 Hz is the clear pitched register; 73-98 Hz is the muddy sub zone.
- classic_ping.dsp: ble_bar2 metal mode table (1:2.756:5.404:8.933:13.344, decayMul 1.6, modeScale
  0.32, bar2 metal strike) + 12 ms raised-cosine output attack (counter = 1 : + ~ *(1-trigger),
  env = 0.5*(1-cos(pi*min(since,attN)/attN))) + 2nd-order post lowpass control lp default 600 Hz
  (range 200..5000) + gain 0.6. 6 controls (freq, decay, brightness, lp, gate, gain). 196/262/330 Hz
  renders + 7.5 s demo (strikes 2.5 s apart): peak 0.37-0.45 <= 0.6, centroid 218-360 Hz, MCP
  attack 0.06 s, aligned peak/RMS exact.
- Verification: harness -DGEN_PULSAR3/-DGEN_MEMBRANE3/-DGEN_CLASSIC; PowerShell WAV re-parse all OK;
  v1 ble_bar (8 files) + v2 membrane/pulsar re-renders byte-identical; only cell_membrane.dsp/json
  changed among pre-v3 files. Details in faust/NOTES.md §8.
Applies to: faust v3 renders, future app presets for pulsar/membrane/classic.
```

---

## 9. Files

```
faust/ble_bar.dsp, faust/cell_pulsar.dsp          v1 instrument sources (untouched)
faust/cell_pulsar_v2.dsp, faust/ble_bar2.dsp      v2 sources (untouched)
faust/cell_pulsar_v3.dsp                          v3 pulsar (v2 copy, exciter default 2)
faust/cell_membrane.dsp                           v2 membrane (v3: freq max 140->240 only)
faust/classic_ping.dsp                            v3 soft classic ping (metal modes + attack + lp)
faust/harness.cpp                                 desktop render harness (-DGEN_BAR/-DGEN_PULSAR/-DGEN_PULSAR2/-DGEN_MEMBRANE/-DGEN_BAR2/-DGEN_PULSAR3/-DGEN_MEMBRANE3/-DGEN_CLASSIC)
faust/gen/ble_bar.cpp, cell_pulsar.cpp            v1 generated C++ (header-only classes)
faust/gen/ble_bar2.cpp, cell_pulsar_v2.cpp, cell_membrane.cpp          v2/v3 generated C++
faust/gen/cell_pulsar_v3.cpp, classic_ping.cpp    v3 generated C++
faust/gen/*.dsp.json                              generated UI/control JSON (v1 + v2 + v3)
faust/out/ble_bar*.wav, cell_pulsar_*.wav         v1 renders (see §3 table)
faust/out/pulsar_v2_*.wav                         v2 pulsar renders (6 matrix + 5 diagnostics, §7.5)
faust/out/membrane_*.wav                          membrane strikes 73/98/123 Hz (v2)
faust/out/bar2_*.wav                              bar2 material notes 220/330/440, demo2, marimba_1200
faust/out/pulsar_v3_*.wav                         v3 pulsar lower-pitch renders (5, §8.1)
faust/out/membrane_{110,147,196,220}_d{1p2,2p5}.wav, membrane_demo3.wav   v3 membrane renders (§8.2)
faust/out/classic_ping_{196,262,330,demo}.wav     v3 classic ping renders (§8.3)
faust/out/stats_bar.txt, stats_pulsar.txt         v1 harness stats (unchanged)
faust/out/stats_pulsar2.txt, stats_membrane.txt, stats_bar2.txt   v2 harness stats
faust/out/stats_pulsar3.txt, stats_membrane3.txt, stats_classic.txt   v3 harness stats
faust/out/verify_wav_powershell.txt               v1 independent WAV check
faust/out/verify_wav_v2_powershell.txt            v2 independent WAV re-parse + v1/v1like sample diff
faust/out/verify_wav_v3_powershell.txt            v3 independent WAV re-parse (ALL_WAV_OK=True)
faust/out/mcp_v3.txt                              MCP second-opinion render table (dominant/centroid)
faust/out/harness_{bar,pulsar,pulsar2,membrane,bar2,pulsar3,membrane3,classic}.exe   compiled harnesses
faust/NOTES.md                                    this file
```
Temp-only (not in repo): `%TEMP%\opencode\faust-dl\` installer, `%TEMP%\opencode\soloud-5.6.1\` pub.dev
package for API reading, `%TEMP%\opencode\faust-android-probe\` NDK size probe. Installed toolchain:
`%LOCALAPPDATA%\Programs\faust` (uninstall via its `Uninstall.exe`).

---

## 10. v4 WiFi additive instrument (2026-12-25) — clipping fix, desktop proof, Android integration

### 10.1 User ear report + diagnosis (additive clipping)

User heard the first Faust WiFi build clipping (combined partials too hot). Two causes:
1. **Level mismatch vs SoLoud**: SoLoud's sine waveform source peaks at +/-0.5, while the Faust
   partials are unit sines. The first Faust version summed mapper gains g_i directly at amplitude 1.0
   -> +6 dB louder than the approved SoLoud partial pool before any crest effects.
2. **Phase alignment of harmonic stacks**: every oscillator started at phase 0. Same-MHz AP stacks
   (x1, x2, x3 collisions) are harmonically related; phase-0 gives impulse-like aligned peaks
   (measured harmonic stack 241.2 x1..x8, equal gains 0.088: raw pre-norm peak 0.5408 vs RMS 0.1693,
   crest ~3.2; 16 unit partials all gain 1 raw pre-norm peak 13.94, RMS 2.71). The mapper's
   0.25/sqrt(n) scaling is RMS-only; peak can approach sum(g_i) as stacks align.

### 10.2 `wifi_additive.dsp` v0.2 design (37 controls, 0 in / 1 out)

Controls (JSON control list diffed against intended: 37/37, missing=[] extra=[]):

| label | init | range | meaning |
| :--- | ---: | :--- | :--- |
| `smooth[unit:s]` | 3.0 | 0.01..10 | one-pole tau for all partial freq+gain smoothers (`si.smooth(ba.tau2pole(max(smooth,0.001)))`) |
| `brightness[unit:Hz]` | 12000 | 100..20000 | post lowpass cutoff (2nd order, clamped 0.45*SR; 12 kHz ~ off for <=1.8 kHz partials) |
| `headroom` | 0.5 | 0.1..1.0 | equal-power peak budget; effective H = headroom * levelTrim |
| `norm` | 1.0 | 0..2 | manual multiplier on top of auto equal-power norm |
| `gain` | 1.0 | 0..1 | output level |
| `p1f..p16f[unit:Hz]` | 0 | 0..4000 | partial frequencies (Dart writes Mapper targets) |
| `p1g..p16g` | 0 | 0..1 | partial gains (Dart writes 0 for unused slots) |

Constants: `levelTrim = 0.25`, `maxAutoNorm = 4.0`, `eps = 1e-8`.
- **Phase spread**: `os.oscp(p_i_fs, phi_i)` with `phi_i = 2*PI * frac(i*i * 0.6180339887498949)`,
  i=1..16 (quadratic golden-ratio). Nonlinear in slot index so same-MHz harmonic stacks (x1..x8)
  are NOT time-shifted copies of each other. (A linear golden offset `i*0.618` is equivalent to a
  time shift for a harmonic stack and does NOT reduce its peak — measured identical 0.2716 peak.)
- **Equal-power auto-norm** from smoothed gains: `sumSq = Σ p_i_gs^2`;
  `autoNorm = min(headroom * levelTrim / sqrt(sumSq + eps), 4.0)`; `scale = autoNorm * norm`.
  Computed every sample from actual smoothed gains (cheap: 16 mults + sqrt + div). Clamp 4 prevents
  a single faint partial from exploding (norm reaches 4 at all-raw-1 n=16; single faint g=0.02
  gives output amplitude 0.02*0.25*4=0.02).
- **No in-DSP softclip** (chosen over tanh): at default headroom the analytic worst-case coherent
  peak is H*sqrt(16) = 0.125*4 = 0.5 for ANY gains <= 1 (Cauchy-Schwarz), phase spread lowers real
  crest (observed 0.20-0.30). A tanh stage would distort every normal level for no needed headroom;
  the native mix's +/-0.95 clamp stays as the last-resort brick wall.
- **Level matching vs SoLoud** (relative partial amplitudes unchanged: Mapper math untouched):
  SoLoud plays each partial as a +/-0.5 sine at volume = mapper gain g_i (already scaled by
  0.25/sqrt(n)); for equal raw=1 targets SoLoud RMS = 0.5 * sqrt(sum g_i^2 / 2) = 0.5 * 0.25 /
  sqrt(2) = 0.0884 pre-master (-21.1 dBFS; master 0.8 -> -23.0 dBFS). Effective H = headroom *
  levelTrim = 0.5 * 0.25 = 0.125 = SoLoud waveform 0.5 * mapper trim 0.25, and auto-norm output
  RMS = H / sqrt(2) = 0.0884 -> identical for typical scenes. For the non-uniform snapshot below
  (-58/-64/-70/-76/-95/-102 dBm) SoLoud would be 0.0791 pre-master; Faust auto-norm gives 0.0889
  (~+0.9 dB) because it holds power constant instead of scaling with raw-gain mean.
- Output: `((partials * scale) : fi.lowpass(2, min(brightness, 0.45*SR))) : *(gain)`. Mono.

### 10.3 Desktop renders / measurement (`out/stats_wifi.txt`, `out/mcp_wifi.txt`)

Harness `-DGEN_WIFI` (`g++ -O2 -std=c++17 -DGEN_WIFI harness.cpp -o out/harness_wifi.exe`); MCP
renders at 44.1 kHz match native peak/RMS to 4 decimals (`clipped=0 nonFinite=0`).

| render | peak | RMS dBFS | MCP peak / RMS | note |
| :--- | ---: | ---: | :--- | :--- |
| `wifi_additive_static_smooth0p2.wav` (4 s) | 0.2788 | −21.02 (rms 0.0889) | 0.2788 / 0.0889, dom 724.1, cent 493.1 Hz | snapshot A: 6 partials 241.2/482.4/723.6/518.0/242.7/246.2 Hz, gains 0.102 x4, 0.077, 0.051 |
| `wifi_additive_static_smooth3.wav` (6 s) | 0.2752 | −21.12 (0.0879) | 0.2752 / 0.0879, dom 304.2, cent 337.2 Hz | same targets, slow swell from 0 |
| `wifi_additive_step_smooth3.wav` (7 s) | 0.2743 | −21.85 (0.0808) | 0.2743 / 0.0808, dom 166.9, cent 323.7 Hz | t=1 s step: 3 quiet gains 0.02 -> snapshot A (MCP `--at 44100 p1g=..`) |
| `wifi_additive_extreme_all_ones.wav` (4 s) | 0.3049 | −21.04 (0.0887) | 0.3049 / 0.0887, dom 349.9, cent 542.9 Hz | 16 distinct partials, all gains 1.0, auto-norm + phase spread |
| `wifi_additive_harmonic_stack8.wav` (4 s) | 0.2023 | −21.09 (0.0882) | 0.2023 / 0.0882, dom 1205.9, cent 1084.8 Hz | 241.2 Hz x1..x8, equal gains 0.088, phase spread |

All renders `nonfinite=0 over1.0=0 dc<=1.1e-4`, peak <= 0.305 (< 0.9 target, < 1.0). Reference
DSPs in `gen/` (desktop comparison only, not integrated): `wifi_ref_phase0_autonorm.dsp`
(phase 0, auto-norm on), `wifi_ref_phase0_raw.dsp` (phase 0, no auto-norm/levelTrim).

| pre-norm / phase comparison (MCP, 44.1 kHz, 4 s) | peak | RMS |
| :--- | ---: | ---: |
| extreme all-ones: PHASE-0 RAW pre-norm (compute Σ) | **13.9447** | 2.7142 |
| extreme all-ones: phase-0 + auto-norm | 0.4358 | 0.0897 |
| extreme all-ones: **phase-spread + auto-norm (final)** | **0.3049** | 0.0887 |
| harmonic stack8: PHASE-0 RAW pre-norm | 0.5408 | 0.1693 |
| harmonic stack8: phase-0 + auto-norm | 0.2716 | 0.0881 |
| harmonic stack8: **phase-spread + auto-norm (final)** | **0.2023** | 0.0882 |

Auto-norm turns the 13.94 raw sum into 0.44 peak at constant RMS; phase spread then cuts the
extreme 0.436 -> 0.305 and the harmonic stack 0.272 -> 0.202 (~25 % lower crest) at the same RMS.

### 10.4 Static vs swell behaviour

- `smooth = 0.2 s`: one-pole settles to ~99 % within ~1 s; static render reaches steady RMS 0.0889
  (tail −20.96 dBFS), peak 0.279.
- `smooth = 3 s` (default/Dart `FaustEngine.wifiPartialSmoothSeconds`): 6 s static swell starts
  near silence and approaches steady level (tail −21.74 dBFS). Step render (t=1 s gains 0.02 -> A)
  windowed RMS in 0.25 s windows: −46.8 −38.7 −34.7 −32.0 −25.8 −20.8 −22.3 −22.5 −20.9 −20.4
  −19.9 −22.5 −21.9 −20.8 −20.1 −21.9 −22.0 −19.9 −21.0 −22.7 −20.4 −20.4 −22.6 −21.1 −20.1
  −22.0 −20.9 −20.3 dBFS. Smooth exponential rise from t=1 s to the ~−21 dBFS plateau with only
  multi-partial beating ripple (~±1 dB), no jump/click/overshoot. Retunes (freq smoothing) and slot
  removal (gain -> 0) use the same tau; `smooth` also acts as a crossfade time for new partials.

### 10.5 Android integration + on-device verification (OPPO <device-serial>, 2026-12-25)

- Native: `faust_gen/WifiAdditiveDsp.h` (`-cn WifiAdditiveDsp`), `voice_wifi_additive.cpp`, CMake
  source added. `faust_engine.cpp`: continuous `wifiDsp_` initialised with the pools before stream
  start, computed every callback block and mixed at unity x `sourceGain_[wifi]` x master; JNI
  `nativeUpdateWifiPartials(float[16], float[16], smooth)` writes zone floats directly from the JNI
  thread (plain 32-bit stores; generated compute snapshots zones per block; smoothers hide any
  one-block skew — documented thread rule); `nativeGetWifiPartials()` returns [slots, sumGain,
  smooth, 16 freqs, 16 gains] readback; **WiFi peak meter**: callback tracks max
  |wifi_out * sourceGain_wifi * masterGain| (pre ±0.95 clamp) in an atomic, `nativeGetStats` returns
  it scaled x1e6 and resets it, Kotlin maps `wifiPeak`, Dart exposes `peak=0.xxx` in the 1 Hz
  `partials=...` tick field. `ZoneMap::kMaxZones` raised 12 -> 64 after a null-zone crash with 36
  controls (now 37) + null guard (`error=wifiZonesMissing`, WiFi disabled safely).
- Dart: `FaustEngine.updatePartials(wifi)` now forwards sanitized mapper targets (same cap 16,
  freq 20..4000 clamp, gain 0..1, list order = slot order, padded with 0), logs
  `SonNetEngine partialsState source=wifi engine=faust slots=N ... smooth=3.0 targets=[...]` and
  `partialsReadback engine=faust slots=N sumEff=.. smooth=3.00 freqs=[...] gains=[...]`; AppState
  logs `partials source=wifi engine=faust slots=N targets=[...]`; `partialsDiagnostics` =
  `slots=N voices=N sumEff=.. wifiGain=.. cap=16 peak=.. engine=faust`; `stats.partialSlots` from
  native readback. SoLoud partial pool untouched (regression PASS).
- On-device final build (installed 06:54:29, pid 27535): Faust Start `SonNetFaust init ok=true`,
  `streamStarted sr=48000 ... voices=16`, `SonNetEngine state=started engine=faust ... wifi->additive16`.
  WiFi on 66 s (2 scans): `partialsState ... slots=5` (0.112 x5, freqs 243.7/487.4/731.1/518.0/1036.0)
  -> `slots=7` (0.094 x7, +242.7/485.4), readback freqs/gains match; tick `partialSlots=7
  partials=slots=7 voices=7 sumEff=0.658 wifiGain=1.00 cap=16 peak=0.203 engine=faust`; max WiFi
  peak over 68 tick polls **0.224 < 0.95** (scene 7 unique APs). WiFi gain 0%: `sourceGain=...wifi:0.00`
  -> next tick `peak=0.000` (native gating silent); restore 100%. WiFi off: `partials source=wifi
  engine=faust slots=0 reason=wifi-off fadeOutMs=3000`, readback zeros, peak decays 0.22 -> 0.002
  over ~15 s (tau 3 s), `partialSlots=0`. Stop: `SonNetFaust streamStopped voices=0 partials=0`,
  `activeVoices=0`, `peak=0.000`, service/wakelock released. SoLoud regression: switch back, Start
  `startupChirp=played`, WiFi on `partialSlots=1 voices=1 sumEff=0.250`, Stop `state=stopped
  activeVoices=0`; phone left clean (SoLoud default, stopped, sources off). Zero FATAL/E.flutter.
- Files added/changed: `faust/wifi_additive.dsp`, `faust/gen/wifi_additive.cpp/.dsp.json`,
  `faust/gen/wifi_ref_phase0_{autonorm,raw}.dsp`, `faust/harness.cpp` (-DGEN_WIFI),
  `faust/out/wifi_additive_*.wav`, `faust/out/stats_wifi.txt`, `faust/out/mcp_wifi.txt`,
  `android/app/src/main/cpp/{voice_wifi_additive.cpp,faust_gen/WifiAdditiveDsp.h,faust_dsp_shims.h,
  faust_engine.cpp,CMakeLists.txt}`, `.../faust/FaustPlugin.kt`, `lib/engine/faust_engine.dart`,
  `lib/app_state.dart`, `lib/ui/home_screen.dart`, `README.md`, `faust/INTEGRATION.md`,
  `LEARNINGS.md`.

### 10.6 32-partial WiFi additive, wrap/detune collisions, SoLoud removal, cell level, voicing (2026-12-25 evening)

- `faust/wifi_additive.dsp` regenerated with 32 partials: 5 globals + 64 partial controls = **69
  controls**; phases `phi_i = 2*PI*frac(i*i*0.6180339887498949)`, `sumSq` over 32 partials.
  Regenerated `faust/gen/wifi_additive.cpp` (+ `.dsp.json`) and Android
  `android/app/src/main/cpp/faust_gen/WifiAdditiveDsp.h` (`faust -lang cpp -cn WifiAdditiveDsp`).
  Generated control labels diff vs intended list: 69/69. MCP compile: ok, 0 in / 1 out / 69 controls.
- Desktop proof (`faust/harness.cpp` -DGEN_WIFI, `faust/out/stats_wifi.txt`): static32 smooth 0.2 s
  4 s render peak **0.3309** rms 0.0887 dom 244.9 Hz centroid 673.8 Hz; extreme32 (all 32 gains 1,
  phase-spread) peak **0.3295** rms 0.0888 dom 244.9 centroid 678.5; non-finite 0, clipped 0.
  Earlier renders unchanged (static 0.2788, smooth3 0.2752, step 0.2743, extreme16 0.3049, harm8
  0.2023). MCP second opinion (`faust/out/mcp_wifi.txt`): same peaks 0.3309 / 0.3295, centroid
  673.8 / 678.5, clip 0, nonFinite 0. The phase-spread extreme stays ~0.33 (< 0.9).
- Native: `kNumPartials=32`; `getWifiPartials` readback 67 floats ([0] active slots, [1] sumGain,
  [2] smooth, [3..34] freqs, [35..66] gains); JNI arrays 32 / 67; `ZoneMap::kMaxZones` 64 -> 128
  (69 WiFi controls; the 13-control pulsar is a separate instance). Kotlin `FaustPlugin` arrays 32,
  `stats`/`wifiState` lengths 67.
- Dart: `FaustEngine.maxPartialSlots=32`; `SoundSettings.wifiMaxPartials` choices
  `[8,16,24,32]` default 16; mapper pool `partialPoolMax=32`; spectrum panel `maxRows=32` inside
  a 300-logical-px `SingleChildScrollView` viewport so 32 rows never overflow the outer list.
- Collision rules (`Mapper.partialTargets`): same-MHz rank i -> `mult=(i % 4)+1` (wrap x1..x4)
  with the existing `<=1800 Hz` reduction still applied; the final sounding frequency (after
  wrap/clamp/octave, pre-detune) is counted and every duplicate occurrence k>0 gets
  `freq *= 2^(k*6/1200)` (`partialDupDetuneCents=6.0`). High-base coincidences: a group whose
  x3/x4 exceed 1800 Hz gets reduced down to x2 and collides with the x2 slot, e.g. the 6100 MHz
  group of 4 APs -> 610.0 (x1), 1220.0 (x2), 1224.236 (x2, +6c), 1228.486 (x2, +12c). Temp
  script (`wrap_proof.dart`) for 6 APs at 2412 MHz + 2 at 5180 + 4 at 6100 printed:
  241.2 x1, 482.4 x2, 723.6 x3, 964.8 x4, 242.037 x1(+6c), 484.075 x2(+6c), 518.0, 1036.0,
  610.0, 1220.0, 1224.236, 1228.486. Per-slot golden phases stay `phi_i` fixed by slot index.
- SoLoud removal: deleted `lib/engine/soloud_engine.dart`; `AppState` is Faust-only (optional
  `_injectedEngine` kept for tests); removed the Synthesis engine switch from
  `lib/ui/home_screen.dart` (Experiments keeps Theme / Synthetic BLE / Audition). Legacy pref
  `sonnet.v1.engine=soloud` loads as Faust, logs `engineMigrated=soloud->faust`, then saves
  `faust`. `flutter_soloud` remains in `pubspec.yaml` with a reserved/unused comment. Grep of
  `lib/` for `SoLoudEngine` / `SynthesisEngine.soloud` = 0 (only migration comments/key strings).
- Cell level: pulsar strength = `((rssi+120)/60)^0.6` (`cellPulsarStrengthExponent`),
  gain = `min(1, strength * 1.4)` (`cellPulsarTrim`, was 0.5); at -105 dBm strength 0.44, gain
  0.609. Native membrane voice trim default 1.6 (`kMembraneTrimDefault` in `start()`); new
  `membranePeak_` atomic (max |membrane voice * masterGain|) exposed as stats index 11 (12
  jlongs) -> Kotlin `membranePeak` -> Dart tick `membranePeak=`. On-device (<device-serial>, pid 13103):
  pulsar `strength=0.44 gain=0.609` -> `pulsarPeak=0.244..0.245` (was 0.044); cell gain 0 ->
  `pulsarPeak=0.000`; membrane ticks `membranePeak=0.021..0.023` at strikes (trim 1.6), cell gain
  0 -> `membranePeak=0.000` while the `membrane` counter keeps rising; WiFi peak shape unchanged.
- Voicing: `SoundSettings.bleVoicing` (`strum` default) and `classicVoicing` (`chord` default),
  validated round-trip in `fromJson`/`copyWith`/`toJson`; segmented controls in the BLE and
  Classic Sound design tiles (`param source=ble|classic name=voicing`). Mapper:
  - BLE chord: every live device per beat, sorted RSSI EMA desc, capped by bar pool 8, global
    `maxTriggersPerSecond` and `bleMaxStrikesPerSec`; when capped, a rotating window from
    `(_beatIndex * take) % n` so all devices sound over beats; logs `voicing=ble:chord emitted=N
    queued=0 live=N pitches=[...]` (or `cap=hit`).
  - BLE strum: queue all live devices RSSI-desc at beat time, spacing =
    `max(beatPeriod/count, 100 ms)`; `_drainBleStrum` emits at most one due note per evaluate
    tick; a new beat clears/replaces the stale queue; cap pressure drops the lowest-priority
    (tail) note and logs `drop=lowest cap=hit`; logs `queued=N spacingMs=..` and per emission
    `emitted=1 queued=M pitchHz=.. id=#`.
  - Classic: aggregate ping replaced by per-device `EngineTrigger`s with their own idHash,
    RSSI EMA -> scale bucket / detune / octave / optional device-class bucket / velocity curve
    (`classicVelocityCurve`). Chord: all live devices together, pool cap 4 -> strongest 4 in a
    rotating window `(_classicChordIndex * 4) % n`; next interval from the existing pad interval.
    Strum: queue RSSI-desc, one emission per ~100 ms evaluate tick, next cycle scheduled from
    the last emission + interval. Logs `voicing=classic:chord|strum ...`.
  - `resetVoicing()` clears queues on stop/start. AppState logs each `takeVoicingLogs()` line as
    tagged `SonNetEngine voicing=...`; mapper ticks append `voicing=ble:<mode>,classic:<mode>`
    plus `blePitches=[...]`.
  - On-device: synthetic BLE 4 devices chord `emitted=4` per beat, strum `queued=4 spacingMs=159`
    and one emission per tick, caps drop lowest; real Classic 1 device `emitted=1` chord and
    `queued=1 spacingMs=100 intervalMs=~2100` strum; fabricated temp Dart script proved Classic
    4-device chord, 5-device rotation, 4-device strum spacing/next-cycle, BLE 10-device chord cap
    8 rotation, settings round-trip/invalid fallback. Details in `faust/INTEGRATION.md` end
    section and `LEARNINGS.md` 2026-12-25 evening entry.

## 11. classic_fm.dsp (interim Classic FM bell) + exposed cell-pulsar parameters (2026-12-25 late)

- **User ear decisions**: cell pulsar exc-c is good -> expose its parameters (Task 1); BLE Metal + Vibraphone are the wanted BLE materials (verified unchanged); Classic is undecided between soft/reso pings -> use the BLE lab's `ble2_fm.dsp` index-high example as the interim Classic sound.
- **`faust/classic_fm.dsp`** = copy of `faust/ble2_fm.dsp` (2-operator phase modulation: carrier `sin(2*PI*pc + idx*sin(2*PI*phm))`, `since` counter restarts both phases on the gate rising edge, amplitude env T60 = `decay`, index env T60 = `decay*modDecay`, Carson guard `maxIdx = min(6, 0.45*SR/fMod - 1)`, `fmLevel = 0.85`) plus a post lowpass `outLP` (hslider 1200 [300..12000]) at the output: `process = (fm * ampEnv * fmLevel * gain) : fi.lowpass(2, min(outLP, 0.45*SR))`. Comments mark it INTERIM (swap the DSP + header if the user later picks `classic2_soft`/`classic2_reso`).
- Controls 8/8 (native JSON + MCP controls diff `out/classic_fm_controls_diff.txt`, `CONTROLS_DIFF_ALL_OK=true`): `freq` 262 [80..1200], `decay` 0.9 [0.05..4], `brightness` 0.9 [0..1] (peak FM index, lab scale), `ratio` 3.5 [0.5..8] (fixed by host), `modDecay` 0.35 [0.05..1] (fixed by host), `gate` 0, `gain` 0.8, `outLP` 1200 [300..12000]. MCP compile ok=true 0 in / 1 out / 8 controls (`out/mcp_compile_classic_fm.txt`).
- Generated `faust/gen/classic_fm.cpp` + `.dsp.json` (desktop harness) and `android/app/src/main/cpp/faust_gen/ClassicFmDsp.h` (`-cn ClassicFmDsp`); Android `ClassicPingDsp.h` removed; `voice_classic.cpp` now wraps `ClassicFmDsp`. `classic_ping.dsp` + `gen/classic_ping.*` stay in `faust/` for reference only.
- **Native mapping** (`faust_engine.cpp`): kInstrClassic pool 4 voices unchanged (steal, 5 ms attack, 80 ms stop fade); cached zones for classic are now `freq`, `decay`, `brightness`, `gain`, `gate`, `outLP` (pLp), plus `ratio` and `modDecay` set to host constants 3.5 / 0.35 at start and every note. `kBaseGain[classic]` 0.6 -> 0.8 (ble2_fm lab default gain; single-strike peak ~0.675 at brightness 0.6-0.9). Voice lifetime T60 now `decay` (FM amp T60 = decay; old ping's `*1.6` decayMul dropped). `classicLp_` default 600 -> 1200; EV_SET_PARAM id 1 (classicLp) still clamps 200..5000 and feeds `outLP`.
- **App mapping**: `classicBrightness` persisted default 0.6 -> **0.9** (mapper passes it as each trigger's `brightness` -> FM peak index; lab index-high example is brightness 0.9), `classicLpHz` persisted default 600 -> **1200** (`outLP`); both fresh-defaults-only, stored JSON values are loaded untouched (fromJson preserves stored numbers). `classicDecayScale` -> pad duration/decayScale as before; ratio/modDecay are not UI. Sound design Classic tile note updated; audition gains a Classic FM 330 Hz step (brightness 0.9) between BLE bar and membrane; `state=started` timbres now `classic->fm`.
- **Renders** (`faust/harness_classic_fm.cpp` -> `out/stats_classic_fm.txt`, 2.5 s single strike, 44.1 kHz, trigger at frame 2205 / 20 ms gate, gain 0.8, decay 0.9, ratio 3.5, modDecay 0.35):

| probe (out/classic_fm_*.wav) | peak | rms dBFS | tail 0.5 s dBFS | nonfinite / over1.0 |
| :--- | ---: | ---: | ---: | :--- |
| `262_idx_high_lp1200` (app default) | 0.4836 | -24.53 | -145.24 | 0 / 0 |
| `330_idx_high_lp1200` | 0.4216 | -25.01 | -145.25 | 0 / 0 |
| `330_idx_low_lp1200` (idx 0.2) | 0.6685 | -22.56 | -145.25 | 0 / 0 |
| `330_idx_high_lp600` (old stored LP) | 0.3450 | -26.55 | -145.59 | 0 / 0 |
| `330_decay2_lp1200` | 0.4217 | -21.54 | -70.41 | 0 / 0 |
| `440_idx_high_lp1200` | 0.3736 | -25.62 | -145.30 | 0 / 0 |

- **MCP second opinion** (`out/mcp_classic_fm.txt`, aligned `--sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0 --seconds 2.5 --describe centroid,decay:30`): peak/RMS match the native harness to 4 decimals for all 5 cases; decay-windowed centroid separates brightness/index and LP at 330 Hz: idx 0.9 LP 1200 = 571.3 Hz, idx 0.2 LP 1200 = 388.5 Hz, idx 0.9 LP 600 = 383.5 Hz; 262 = 539.2 Hz; 440 = 628.6 Hz; `decay:30` 0.46-0.48 s; `clipped=0 nonFinite=0`. (Higher FM index peaks lower after the LP because sideband energy is spread/damped; RMS stays similar.)
- **Cell pulsar parameters exposed**: persisted `SoundSettings` fields with defaults == the former forced native constants: `cellPulsarExciter` 2 (0 wide pulse / 1 granular / 2 near-additive), `cellPulsarQ` 5.0 (1..40), `cellPulsarNoiseMix` 0.0 (0..1), `cellPulsarPulseWidth` 0.40 (0.05..0.60), `cellPulsarOutLpHz` 1200 (300..12000); clamped in copyWith/fromJson, serialized in toJson. UI: PULSAR subsection in Sound design > Cellular (EXCITER SegmentedButton + Q / noiseMix / Pulse width / Out LP sliders, all enabled only when Instrument = Pulsar exc-c; greyed Opacity 0.45 + IgnorePointer + note when Membrane; noiseMix label says "breath; high = static/hiss"). Plumbing: `FaustEngine.setSynthParam('pulsarExciter'|'pulsarQ'|'pulsarNoiseMix'|'pulsarPulseWidth'|'pulsarOutLP')` -> Kotlin param ids 9..13 -> EV_SET_PARAM -> native targets; the existing host one-pole glide (kPulsarSmoothTau = 1.5 s) now ramps all 13 pulsar params (f0/f1..f3/g1..g3/level + exciter/q/noiseMix/pulseWidth/outLP) and writes the zones in the sounding branch. `start()` initialises v3 defaults, nothing is forced over the pushed persisted settings. `nativeGetStats` extended to 17 jlongs (indices 12..16 = exciter/q/noiseMix/pulseWidth/outLP *1000, atomics written in EV_SET_PARAM) -> Kotlin stats keys `pulsarExciter/Q/NoiseMix/PulseWidth/OutLP` -> Dart diagnostics `pulsarCfg=exc/q/noise/pw/lp` on tick lines. `cellPulsar=active` log appends `exc=.. q=.. noise=.. pw=.. lp=..`.
- **On-device evidence** in `faust/INTEGRATION.md` end section: defaults `pulsarCfg=2/5.0/0.00/0.40/1200` / `pulsarPeak=0.242..0.244`; exciter 0 -> `pulsarCfg=0/...`, peak 0.303-0.383; sliders Q 20, noise 0.30, pw 0.50, outLP 3000 -> native readback `0/20.0/0.30/0.50/3000`, peak 0.16-0.18; persisted values reloaded and re-applied after relaunch; Classic real RF 1 device FM notes counted, brightness 0.9->0.29 and LP 1200->750 logged, audition classic 330 Hz FM; BLE Metal/Vibraphone material param logs + bar note counter; Stop clean; prefs cleared to defaults.
