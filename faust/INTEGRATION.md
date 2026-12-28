# Faust Android integration (route i) — INTEGRATION.md


**Update 2026-12-25 (evening, build 22:0x, pid 13103 then final pid 15081):** 32-partial WiFi
additive (69 controls, `kMaxZones=128`, native readback 67 floats, mapper `partialPoolMax=32`,
settings choices 8/16/24/32 default 16, spectrum panel 32 rows with a 300-logical-px internal
scroll); same-MHz collisions wrap x1..x4 and duplicate sounding frequencies get +6 cents per
duplicate; **SoLoud fallback engine removed** (`lib/engine/soloud_engine.dart` deleted, engine
switch gone from Experiments, legacy persisted `soloud` migrates to Faust with
`engineMigrated=soloud->faust`; `flutter_soloud` kept in pubspec only as reserved/unused);
Cell level staging raised (pulsar strength `((rssi+120)/60)^0.6` x trim 1.4 clamp 1; membrane
native voice trim 1.6; new `membranePeak` stat at stats index 11, 12 jlongs); per-device
BLE/Classic voicing (`strum` default for BLE, `chord` default for Classic). On-device gates
PASS - see the section "On-device gates - 2026-12-25 evening (32 partials / no SoLoud / cell
level / voicing)" at the end of this file. JNI exports unchanged: 11 symbols, all
`Java_io_github_kerianvaraine_son_1net_faust_FaustNative_*` (nm checked on the built APK .so).
Status: **implemented, built, on-device gates 1–7 PASS + SoLoud spot-regression PASS
(2026-12-25 06:07–06:17, OPPO <device-serial>, APK built 21:54:33 / installed 21:55:09, pid 17222, zero
`E/flutter`/`SonNetFaust error` lines).** Two fixes applied since the blocked 2026-12-24 run:
- **JNI underscore mangling fixed**: all 8 exports in `android/app/src/main/cpp/faust_engine.cpp`
  renamed to `Java_io_github_kerianvaraine_son_1net_faust_FaustNative_native{Init,Start,Stop,NoteOn,
  SetMasterGain,SetSourceGain,SetParam,GetStats}` (plain rename; no RegisterNatives needed).
  Pre-install `llvm-nm -D` on the APK's `lib/arm64-v8a/libfaust_engine.so` (and v7a/x86_64) shows
  all 8 `sonify_1nets` symbols and zero `son_net` symbols.
- **Bottom safe-area fixed**: `lib/ui/home_screen.dart` ListView bottom padding =
  `MediaQuery.viewPaddingOf(context).bottom + 24`. Nav bar frame on 720x1604 is `[0,1516][720,1604]`
  (88 px); at bottom scroll the last Status card ends at y=1468 and Start engine sits at
  `[32,684][688,796]`, fully tappable.
On-device result summary: Start → `SonNetFaust init ok=true`, `streamStarted sr=48000 ... voices=16
bar=8 membrane=4 classic=4`, chirp bar notes=2; synthetic BLE → bar notes rise, active ≤ 16;
Cell → `membrane` strikes rise (`cells=12 registered=1`); Classic → 1–2 devices found and
`classic` ping notes rise; WiFi under Faust → `unsupported=wifi-partials ... action=log-only`
throttled every 5 s, no crash; BLE gain 0% → `sourceGain=ble:0.00` (native mix multiplies by
sourceGain → silent; counters keep rising by design), restore 100%; Audition → bar 220/440/880 +
membrane 98/196 logged ~0.9 s apart; Stop → `streamStopped voices=0`, `state=stopped activeVoices=0`,
service/wakeLock released. SoLoud regression (switch back, Start, WiFi partials slots=6 voices=6,
Stop) PASS; phone left clean (SoLoud default, stopped, sources off). Full logcat evidence in
`LEARNINGS.md` entries dated 2026-12-25 and 2026-12-24. Remaining ear-only checks in §5 item 9.

**Update 2026-12-25 (WiFi additive under Faust, build 06:53 / installed 06:54:29, pid 27535):**
`faust/wifi_additive.dsp` (32 partials, golden-quadratic phase spread, equal-power auto-norm) is
integrated as a continuous Faust instrument; `SonNetEngine.updatePartials(wifi)` now forwards the
same `Mapper.partialTargets` list to native instead of logging unsupported. On-device PASS: Faust
Start `streamStarted sr=48000 ... wifi->additive16`; WiFi on 66 s (2 scans) -> slots 5 -> 7 stable,
native readback `freqs=[243.7,487.4,731.1,518.0,1036.0,...] gains=[0.094 x7, 0 x9]`, tick
`partials=slots=7 voices=7 sumEff=0.658 wifiGain=1.00 cap=16 peak=0.204 engine=faust`, max WiFi
output peak over 68 tick polls **0.224 < 0.95**; WiFi gain 0% -> `wifiGain=0.00`, next poll
`peak=0.000`; restore 100%; WiFi off -> `partials source=wifi engine=faust slots=0 reason=wifi-off
fadeOutMs=3000`, peak decays 0.22 -> 0.002 over ~15 s (tau 3 s), `partialSlots=0`; Stop ->
`streamStopped voices=0 partials=0`, `activeVoices=0`, `peak=0.000`; SoLoud regression Start ->
`startupChirp=played`, WiFi partials `partialSlots=1 voices=1 sumEff=0.250`, Stop `state=stopped
activeVoices=0`, WiFi off; phone left clean (SoLoud default, stopped, sources off). Zero
`E/flutter`/`FATAL`/`SonNetFaust error` lines in the final run. Earlier in the same session a
1-control native crash (ZoneMap capacity 12 < 36 wifi controls) was found and fixed (capacity 64 +
null-zone guard). Desktop proof/normalization measurements are in `faust/NOTES.md` §10.

Route i = own Oboe output stream + statically linked generated Faust C++, no flutter_soloud upgrade.

**Update 2026-12-25 (Faust is now the DEFAULT engine):** `AppState` initial selection is
`SynthesisEngine.faust` (`_synthesisEngine = SynthesisEngine.faust`, `_engine = _injectedEngine ??
_selectedEngineInstance`), so every fresh launch starts on Faust. The engine switch +
synthetic BLE + audition moved into ONE collapsed-by-default **"Experiments / debug"** section at
the bottom of `lib/ui/home_screen.dart` (Faust default / SoLoud fallback). The cell speech drone
experiment was removed completely (UI card, AppState flag/methods, `MapperSettings.cellSpeechDrone`
skip, `SoundEngine` speech methods, SoLoudEngine speech internals). SoLoud remains available as the
fallback/regression engine and its non-speech path is unchanged.

## 1. What was added

```
android/app/src/main/cpp/CMakeLists.txt          faust_engine shared lib (Oboe via add_subdirectory)
android/app/src/main/cpp/faust_engine.cpp        Oboe callback, voice pools, SPSC event ring, JNI exports
android/app/src/main/cpp/faust_dsp_shims.h       minimal dsp/UI/Meta + ZoneMap (harness pattern)
android/app/src/main/cpp/faust_voice.h           FaustVoice interface + 3 factories
android/app/src/main/cpp/voice_ble_bar.cpp       includes faust_gen/BleBarDsp.h
android/app/src/main/cpp/voice_membrane.cpp      includes faust_gen/MembraneDsp.h
android/app/src/main/cpp/voice_classic.cpp       includes faust_gen/ClassicPingDsp.h
android/app/src/main/cpp/voice_wifi_additive.cpp includes faust_gen/WifiAdditiveDsp.h (continuous chord)
android/app/src/main/cpp/voice_cell_pulsar.cpp   includes faust_gen/CellPulsarDsp.h (continuous exc-c drone)
android/app/src/main/cpp/faust_gen/*.h           generated with faust -lang cpp -cn <Name>
faust/cell_pulsar_v3.dsp                         cell pulsar exc-c continuous drone source (v3)
faust/wifi_additive.dsp                         32-partial (69 controls) WiFi additive chord (desktop + Android source)
android/app/src/main/cpp/oboe/                   vendored Oboe from Faust install (include/, src/, LICENSE, NOTICE)
android/app/src/main/kotlin/io/github/kerianvaraine/son_net/faust/FaustPlugin.kt   method channel + JNI object
android/app/src/main/kotlin/io/github/kerianvaraine/son_net/MainActivity.kt         registers FaustPlugin
android/app/build.gradle.kts                    externalNativeBuild cmake path/version 3.22.1, c++_static
faust/wifi_additive.dsp                         32-partial (69 controls) WiFi additive chord (desktop + Android source)
lib/engine/faust_engine.dart                    FaustEngine implements SoundEngine
lib/app_state.dart                              SynthesisEngine selection, switch effective on next Start
lib/ui/home_screen.dart                         collapsed "Experiments / debug" section (engine switch etc.)
```

Instruments compiled into the lib (from the current `faust/*.dsp`):
`ble_bar2.dsp` (material control; marimba = previous v1 behaviour, bar pool 8),
`cell_membrane.dsp` (membrane pool 4), `classic_fm.dsp` (INTERIM FM bell pool 4,
replacing classic_ping which stays in `faust/` and `faust/gen/` for reference),
`wifi_additive.dsp` (continuous 32-partial (69 controls) chord), `cell_pulsar_v3.dsp`
(continuous exc-c cell drone; exciter/q/noiseMix/pulseWidth/outLP are
settings-driven, defaults 2/5/0/0.40/1200). Total 16 note voices + two
continuous voices (WiFi additive + cell pulsar). `CellPulsarDsp.h` is generated
with `faust -lang cpp -cn CellPulsarDsp -o
android/app/src/main/cpp/faust_gen/CellPulsarDsp.h faust/cell_pulsar_v3.dsp`;
`ClassicFmDsp.h` with `-cn ClassicFmDsp` from `faust/classic_fm.dsp` (the
Android `ClassicPingDsp.h` was removed). The Cell Instrument selector (Sound
design > Cellular) is live: Membrane (default) or Pulsar exc-c; both persisted
in `cellInstrument`.

## 2. Native architecture

- Oboe stream: output, **PerformanceMode::None**, **SharingMode::Shared**, float stereo (mono mix
  duplicated to both channels), requested 48 kHz (uses stream's actual rate), 256 frames per data
  callback, 2048-frame capacity → conservative, like SoLoudEngine's non-low-latency profile.
- Voices: fixed arrays of generated DSP objects created once; `init(sr)` + `instanceClear()` run on
  the JNI thread only while the stream is stopped; `compute()` runs only in `onAudioReady`.
- Note trigger: `noteOn` event sets `freq`, `decay`, `brightness`, `gain` (DSP defaults), optional
  `lp` (classic), then raises `gate` to 1 for the first compute block and drops it to 0 after that
  block (rising-edge trigger protocol of the .dsp files). Every note starts a 5 ms linear attack
  envelope from zero; voice steal = oldest active voice of that instrument's pool (pop-safe attack).
  Voice lifetime = estimated T60 × 2.4 + 0.2 s (clamped 0.6..8 s).
- Mix: mono sum per voice × velocity × sourceGain[source] × instrument trim × attack env; then
  masterGain; hard safety clamp ±0.95. `stop()` fades master to zero over 80 ms in the callback, then
  requests stop and closes the stream (JNI waits up to 200 ms for the fade before closing).
- Threading: JNI/MethodChannel callers are the single ring producer; the Oboe callback is the single
  consumer. No allocation, locks, logging or JNI in the callback. `start()/stop()` are serialized by
  a mutex on the JNI thread (never taken in the callback).

### SPSC event ring (`SpscRing`, capacity 256, POD `Event`)

| type | fields | effect |
| :--- | :--- | :--- |
| `EV_NOTE_ON` (1) | instrument, source, freq, velocity, decayScale, brightness | pick/steal voice, set DSP zones, gate pulse, count note |
| `EV_SET_MASTER_GAIN` (2) | value | master gain clamp 0..2 |
| `EV_SET_SOURCE_GAIN` (3) | source 0..4, value | per-source gain clamp 0..2 (0 = silent, >1 boost up to 2) |
| `EV_SET_PARAM` (4) | paramId, value | 0 brightness, 1 classicLp (= classic FM outLP, 200..5000), 2 decayScale, 3/4/5 trim bar/membrane/classic, 6 barMaterial (0..2), 7 wifiHeadroom (0.1..1), 8 wifiBrightness (100..20000 Hz), 9 pulsarExciter (0..2), 10 pulsarQ (1..40), 11 pulsarNoiseMix (0..1), 12 pulsarPulseWidth (0.05..0.60), 13 pulsarOutLP (300..12000 Hz) |
| `EV_ALL_NOTES_OFF` (5) | — | deactivate voices (available in native, not used by Dart yet) |

### Per-source instrument assignment (explicit table)

Single table in Dart: `FaustEngine.sourceInstrument` in `lib/engine/faust_engine.dart`.
Native `noteOn` receives the instrument id + source id (0..3 = ble/wifi/classic/cell, 4 = neutral).

| source | Dart `SourceId` index | Faust instrument | instrument id | note |
| :--- | ---: | :--- | ---: | :--- |
| BLE | 0 | bar (`ble_bar.dsp`) | 0 | 8-voice pool; pitch Hz, velocity, duration→decayScale (ref 180 ms) |
| WiFi | 1 | additive (`wifi_additive.dsp`) | continuous (no note pool) | 32-partial (69 controls) equal-power chord driven by `updatePartials`; same Mapper targets as SoLoud |
| Classic BT | 2 | classic FM bell (`classic_fm.dsp`, INTERIM; was classic_ping) | 2 | 4-voice pool; ref duration 900 ms; brightness = FM peak index (default 0.90), ratio 3.5 / modDecay 0.35 fixed host constants, zone `outLP` driven by classicLp, gain 0.8, T60 = decay |
| Cellular | 3 | membrane (`cell_membrane.dsp`) **or** pulsar exc-c (`cell_pulsar_v3.dsp`) | 1 (membrane) / continuous (pulsar) | Membrane: 4-voice pool, ref duration 2500 ms. Pulsar: continuous formant drone driven by `setCellPulsar`; mapper cell strikes suppressed while pulsar is selected (Faust only) |
| neutral | null (4) | bar | 0 | test/chirp/audition reference |

Mapping an `EngineTrigger`: `pitchHz → freq` (clamped 20..8000), `velocity → velocity`, `duration →
decayScale` (bar `dur/180` clamp 0.5..2.0; classic `dur/900` clamp 0.5..1.8; membrane `dur/2500`
clamp 0.4..1.8), brightness = `FaustEngine._synthParams['brightness']` default 0.6.
`setPulseBpm` is store-only; `setDensity` is a no-op. `auditionTimbres()` plays bar 220/440/880 Hz +
membrane 98/196 Hz at velocity 0.9, 900 ms apart, reporting each via `onBus`.
Unsupported-trigger paths (e.g. a WiFi pad trigger under `wifiPartials=false`) only log
`SonNetEngine unsupported=... engine=faust ...` (throttled 5 s) - never error. The former SoLoud-only
cell speech methods were removed with the experiment. WiFi additive is
supported under both engines (`updatePartials` -> native `updateWifiPartials`); pad triggers for
WiFi are no-ops because the Mapper replaces WiFi pads with partials when `wifiPartials` is true.

### Kotlin channel `sonnet/faust` → JNI (`io.github.kerianvaraine.son_net.faust.FaustNative`)

| method | args | result |
| :--- | :--- | :--- |
| `init` | — | bool |
| `start` | — | bool (native logs `SonNetFaust streamStarted sr=...`) |
| `stop` | — | bool (native logs `SonNetFaust streamStopped voices=0`) |
| `noteOn` | instrument, source, freq, velocity, decayScale, brightness | bool |
| `setParam` | name (masterGain, brightness, classicLp, decayScale, trim.bar/membrane/classic, barMaterial, wifiHeadroom, wifiBrightness, pulsarExciter, pulsarQ, pulsarNoiseMix, pulsarPulseWidth, pulsarOutLP), value | bool |
| `setSourceGain` | source, gain | bool (source 1 = wifi gates the additive chord live) |
| `updateWifiPartials` | freqs[32], gains[32], smooth | bool (plain zone stores from JNI thread; in-DSP si.smooth glides) |
| `wifiState` | - | map: slots, sumGain, smooth, freqs[32], gains[32] (native readback 67 floats: [0] active slots, [1] sumGain, [2] smooth, [3..34] freqs, [35..66] gains) |
| `setCellPulsar` | active, f0, f1..f3, g1..g3, level | bool (enqueues `EV_CELL_PULSAR`; native 1.5 s one-pole glide of all params; active=false fades level to 0) |
| `stats` | - | map: running, sampleRate, activeVoices, notesPlayed, notesBar, notesMembrane, notesClassic, stolen, ringDropped, wifiPeak, pulsarPeak, membranePeak, pulsarExciter, pulsarQ, pulsarNoiseMix, pulsarPulseWidth, pulsarOutLP (native readback of last applied pulsar targets, indices 12..16 *1000 in the 17-jlong array), wifiSlots, wifiSumGain, wifiSmooth |

All failures are caught/logged `SonNetFaust error=...` (Log.i tag `SonNetFaust` on the Kotlin/native side,
`debugPrint` on Dart); missing library (`System.loadLibrary` failure) degrades to all-false/empty stats,
never crashes. Dart polls `stats` every 500 ms while running to feed `SoundEngine.stats`.
Native logs tag `SonNetFaust`: `init ok=true`, `streamStarted sr=.. framesPerCallback=256 ...`,
`streamStopped voices=0`, `error=...`. Dart also logs tagged `SonNetEngine state=started engine=faust ...`
/ tick line with `engine=faust ...` and `SonNetEngine faustStarted ...`.

## 3. Build from scratch (PowerShell 7, from repo root `<home>\aiShit\son-net`)

Environment: native Faust `%LOCALAPPDATA%\Programs\faust\bin\faust.exe` 2.95.5, NDK 28.2.13676358,
CMake 3.22.1 in `<home>\SDK\Android\Sdk`, Flutter 3.44.6. Oboe is already vendored in
`android/app/src/main/cpp/oboe/` (Apache-2.0, LICENSE + NOTICE inside) and `faust_gen/*.h` are already
generated; the commands below regenerate them if needed:

```powershell
$faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
$gen = "android\app\src\main\cpp\faust_gen"
& $faust -lang cpp -cn BleBarDsp     -o "$gen\BleBarDsp.h"     faust\ble_bar.dsp
& $faust -lang cpp -cn MembraneDsp   -o "$gen\MembraneDsp.h"   faust\cell_membrane.dsp
& $faust -lang cpp -cn ClassicFmDsp  -o "$gen\ClassicFmDsp.h"  faust\classic_fm.dsp

flutter analyze
flutter build apk --debug
# APK: build\app\outputs\flutter-apk\app-debug.apk
```

CMake params (already in `android/app/build.gradle.kts`): `externalNativeBuild.cmake.path =
src/main/cpp/CMakeLists.txt`, CMake `3.22.1`, `-DANDROID_STL=c++_static`; CMake links `oboe`, `android`,
`log`. Note: AGP/Gradle built `libfaust_engine.so` for all three Flutter default ABIs (arm64-v8a,
armeabi-v7a, x86_64; the Flutter prebuilt libs are also multi-ABI); the arm64-v8a stripped size is
~1.15 MB (debug unstripped ~9.4 MB; debug build). Restricting ABIs (if ever wanted) would be
`abiFilters` in `defaultConfig.ndk` plus the same on the Flutter build — not needed for the single
user.

Proof the lib is in the APK (no device needed):

```powershell
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip=[System.IO.Compression.ZipFile]::OpenRead((Resolve-Path 'build\app\outputs\flutter-apk\app-debug.apk'))
$zip.Entries | Where-Object { $_.FullName -like 'lib/*faust*' } | ForEach-Object { "$($_.FullName) $($_.Length)" }
$zip.Dispose()
# -> lib/arm64-v8a/libfaust_engine.so 1148008 (stripped debug); armeabi-v7a 744576, x86_64 1128968
```

## 4. Sound-design iteration loop

1. Edit a `.dsp` in `faust/` (e.g. `ble_bar.dsp`, `cell_membrane.dsp`, `classic_ping.dsp`).
   Desktop A/B first if you want renders/stats: see `faust/NOTES.md` §3/§7/§8
   (`faust -lang cpp -json`, `harness.cpp`, or MCP `node ...\faust-mcp\src\cli.js render ...`).
2. Regenerate the Android header for that instrument (class name is unique per file; `-cn` also
   changes the include guard, so one TU per instrument stays safe):
   ```powershell
   $faust = "$env:LOCALAPPDATA\Programs\faust\bin\faust.exe"
   & $faust -lang cpp -cn BleBarDsp     -o android\app\src\main\cpp\faust_gen\BleBarDsp.h     faust\ble_bar2.dsp
   & $faust -lang cpp -cn MembraneDsp   -o android\app\src\main\cpp\faust_gen\MembraneDsp.h   faust\cell_membrane.dsp
   & $faust -lang cpp -cn ClassicFmDsp  -o android\app\src\main\cpp\faust_gen\ClassicFmDsp.h  faust\classic_fm.dsp
   & $faust -lang cpp -cn WifiAdditiveDsp -o android\app\src\main\cpp\faust_gen\WifiAdditiveDsp.h faust\wifi_additive.dsp
   & $faust -lang cpp -cn CellPulsarDsp -o android\app\src\main\cpp\faust_gen\CellPulsarDsp.h faust\cell_pulsar_v3.dsp
   ```
   WiFi DSP controls: 5 globals (`smooth`, `brightness`, `headroom`, `norm`, `gain`) + 32 partial
   controls (`p1f..p16f`, `p1g..p16g`) = 37. `FaustEngine.wifiPartialSmoothSeconds` = 3.0 (native
   `smooth` control); `headroom` stays at DSP default 0.5, `norm` at 1.0. `ZoneMap` holds 64 zones
   (`faust_dsp_shims.h`); if you add controls past 64 or rename a partial label, update the zone
   caching in `allocateVoices()` (native logs `error=wifiZonesMissing` and disables WiFi safely).
   If the control labels change, update the cached zone lookups/param ids in
   `android/app/src/main/cpp/faust_engine.cpp` (`pFreq/pDecay/pBright/pGain/pGate/pLp` + `handleNoteOn`).
   If you add a new instrument: add a `create*Voice()` factory + `voice_*.cpp` (+ CMakeLists source),
   extend `kVoicesPerInstr`/factory switch, add ids in `faust_engine.cpp` and `faust_engine.dart`, and
   edit the `sourceInstrument` table.
3. Swap instruments per source without restructuring: edit `FaustEngine.sourceInstrument` in
   `lib/engine/faust_engine.dart` (e.g. classic -> `kInstrumentMembrane`).
4. Runtime tunables without rebuilding: `FaustEngine.setSynthParam('brightness'|'classicLp'|'decayScale'|
   'trim.bar'|'trim.membrane'|'trim.classic', value)`, `setVolume` (masterGain), `setSourceGain`.
   These go through the same ring (`EV_SET_PARAM`/gain events); brightness/classicLp apply to the next
   note, trims/source gains/master apply live. Decay scale is folded into `decay` at noteOn.
5. Rebuild + install + listen:
   ```powershell
   flutter analyze
   flutter build apk --debug
   $adb = '<home>\SDK\Android\Sdk\platform-tools\adb.exe'
   & $adb devices          # expect <device-serial> (phone must be plugged in)
   & $adb install -r build\app\outputs\flutter-apk\app-debug.apk
   & $adb shell am start -n io.github.kerianvaraine.son_net/.MainActivity
   ```
6. In the app (debug build): scroll to the bottom, expand **Experiments / debug** and check that
   **Faust (default)** is selected (fresh launches default to Faust; select it only if SoLoud was
   chosen), then Start engine. Logcat proof lines:
   ```powershell
   & $adb logcat -c
   # ... toggle synthetic BLE on, engine Start, wait, toggle Cell on, Classic on, WiFi on, Stop ...
   & $adb logcat -d -v time | Select-String 'SonNetScan|SonNetEngine|SonNetFaust'
   ```
   Expected: `SonNetFaust init ok=true`, `SonNetFaust start ok=true`, `SonNetFaust streamStarted sr=...`,
   `SonNetEngine faustStarted engine=faust ...`, `SonNetEngine state=started engine=faust ...`,
   ticks with `engine=faust sr=... active=.. nativeNotes=..` and `activeVoices>0` after synthetic BLE
   on (BLE→bar noteOns counted), `nativeNotes` membrane rising with Cell on, `SonNetFaust error=`
   absent; WiFi under Faust logs `SonNetEngine partials source=wifi engine=faust slots=N targets=[...]`,
   `partialsReadback engine=faust slots=N sumEff=.. smooth=3.00 freqs=[...] gains=[...]`, and ticks
   with `partials=slots=N voices=N sumEff=.. peak=0.xxx engine=faust`; Stop logs
   `SonNetFaust streamStopped voices=0 partials=0`, `activeVoices=0`, `peak=0.000`. Switch back to
   SoLoud, Start -> WiFi additive partials work again (old code path untouched).

## 5. On-device gates — 2026-12-25 run results (OPPO <device-serial>)

1. PASS — APK installed/launched, 0 crashes/0 `SonNetFaust error=` lines.
2. PASS — Faust selected + Start → `SonNetFaust streamStarted sr=48000 framesPerCallback=256
   bufferCapacity=2048 voices=16 bar=8 membrane=4 classic=4`, `state=started engine=faust`,
   startup chirp `bar=2` (`chirpNotes=2x300ms`). (Audible chirp: user ears still needed.)
3. PASS — synthetic BLE on → `bar` noteOns rising (12→18), `active=6..8` ≤ 16, `stolen=0`.
4. PASS — Cell on → `source=cell ... cells=12 registered=1`, `busCell=1`, `membrane` rising
   (2→3→12→13), active ≤ 16.
5. PASS — Classic on → 1–2 devices discovered (`cycle N discovering selfFiltered=0`), `classic`
   ping notes rising (7→8); 0-discovery is honest in quiet RF.
6. PASS (structural) - BLE gain slider 0% -> `SonNetEngine sourceGain=ble:0.00,...`, UI `BLE 0%`;
   native mix multiplies `velocity * sourceGain_[source] * trim_` so bar voices are silent while
   mapper counters keep rising by design; restore 100% -> `sourceGain=ble:1.00,...`. Silent/audible
   still needs user ears.
7. PASS (updated 2026-12-25 06:55-06:59, final WiFi build install 06:54:29, pid 27535) - WiFi on
   under Faust 66 s (2 scans): `partialsState source=wifi engine=faust slots=5` (0.112 x5) then
   slots=7 (0.094 x7), native readback freqs=[243.7,487.4,731.1,518.0,1036.0,242.7,485.4] gains
   match; ticks `partialSlots=7 ... sumEff=0.658 wifiGain=1.00 cap=16 peak=0.203 engine=faust`;
   68 tick polls max WiFi peak **0.224 < 0.95**; WiFi gain 0% -> `wifiGain=0.00`, next tick
   `peak=0.000`; restore 100% -> `wifiGain=1.00`; WiFi off -> slots=0 readback zeros, peak decays
   0.22 -> 0.002 over ~15 s (tau 3 s), `partialSlots=0`; Stop -> `streamStopped voices=0 partials=0`,
   `activeVoices=0`, `peak=0.000`; SoLoud regression Start + WiFi -> `partialSlots=1 voices=1
   sumEff=0.250`, Stop `activeVoices=0`; zero errors/FATAL. Phone left clean.
8. PASS - Stop under Faust -> `SonNetFaust streamStopped voices=0 partials=0`, `SonNetEngine state=stopped
   activeVoices=0`, service destroyed/wakeLock released; SoLoud Stop likewise `activeVoices=0`.
9. STILL OPEN — Ear checks (user): bar character on device speaker, membrane at higher pitches,
   classic_ping acceptability, absence of pops on note start/steal/stop, engine-switch feel.
10. Follow-up: integrate cell pulsar exc-c (v3 lower-pitch renders in `faust/NOTES.md` §8) as a
    continuous instrument pool after user ear feedback; API already separates source->instrument
    mapping and uses one ring, so it is a new instrument id + pool + continuous-tone event type.

### 5b. WiFi additive under Faust — normalization, phase spread, peak meter (2026-12-25)

- Mapper math unchanged: `Mapper.partialTargets` (MHz/10 freqs, same-MHz ×1..×4 harmonic collisions,
  RSSI gain curve, 0.25/sqrt(count) trim) feeds both engines identically. Only the global scalar is
  replaced inside the DSP: equal-power auto-norm `autoNorm = min(headroom*levelTrim /
  sqrt(sum(smoothed_gain_i^2)+eps), 4)` with `levelTrim=0.25`, `headroom` 0.5 default; `scale =
  autoNorm * norm_manual`; no in-DSP softclip (native ±0.95 clamp is final safety).
- Phase spread: `os.oscp(p_i_f, phi_i)`, `phi_i = 2*PI * frac(i*i * 0.6180339887498949)` (quadratic
  golden-ratio, i=1..16) so same-MHz harmonic stacks are not time-shifted copies of phase 0.
- Level match to SoLoud: SoLoud's sine source is ±0.5 amplitude and its per-partial volume is the
  mapper gain; with equal-raw mapper targets SoLoud RMS = 0.5*0.25/sqrt(2) = 0.0884 pre-master
  (-21.1 dBFS; ×master 0.8 = -23.0 dBFS). Effective H = headroom*levelTrim = 0.125 = 0.5*0.25, so
  auto-norm gives the same 0.0884 RMS; non-uniform RSSI snapshot differs about +0.9 dB (auto-norm
  holds power constant). Peak bound at defaults: H*sqrt(16) = 0.5 worst coherent for any gains ≤1;
  phase spread gives observed desktop peaks 0.20-0.30 and on-device peak ≤0.224.
- Native peak metering: `onAudioReady` tracks max |wifi_output * sourceGain_wifi * masterGain|
  (WiFi's contribution before the ±0.95 clamp) since the last stats poll; `nativeGetStats` returns
  it scaled ×1e6 and resets the atomic; Kotlin `stats` maps it to `wifiPeak`; Dart exposes it in
  `partialsDiagnostics` as `peak=0.xxx` in the 1 Hz tick line.
- A/B procedure (same WiFi environment): (1) SoLoud (fallback) selected, Start, WiFi on,
  listen ~60 s (two scan cycles) noting partial purity/level/swell; (2) Stop, switch to Faust
  (default), Start, WiFi on, listen ~60 s; compare same APs (freqs/gains appear in ticks/readbacks);
  (3) optionally drag WiFi source gain 0% and back to test live gating; (4) Stop, switch back to
  SoLoud, Start to confirm regression. Listen for: partial purity (pure tones vs beating), swell
  smoothness on scan updates (tau 3 s vs SoLoud 8 s linear), level balance vs SoLoud, pops/clicks
  on retune or slot add/remove, and absence of clipping on harmonic stacks.

## 6. Known limits / notes

- Only one continuous engine can run at a time: engine selection takes effect on the next Start
  (Stop first if running). Persisted via SharedPreferences (`sonnet.v1.engine`); fresh install
  defaults to Faust.

### Sound-design param surface (2026-12-25)

Persisted settings live in `lib/core/sound_settings.dart` (`SoundSettings`, keys
`sonnet.v1.*` via SharedPreferences, debounced 300 ms, tolerant load); per-source
UI is `lib/ui/sound_design_section.dart` (SOUND DESIGN section below Status).
Plumbing:

- **Mapper-side** (`MapperSettings.sound`): octaves for all 4 sources (BLE pitch,
  WiFi partial freqs incl. spectrum display, Classic/Cell pads); BLE pitch-range
  octaves, velocity curve, max strikes/s cap; WiFi max partials (8/12/16),
  min-RSSI floor, gain-curve exponent; Classic device-class pitch mapping
  (Bluetooth Class-of-Device major class -> Classic scale bucket) and velocity
  curve. Applies under both engines. `AppState._mapperTick` logs
  `blePitchHz=..` on the throttled mapper line for octave proof.
- **Per-note** (`EngineTrigger.brightness` / `decayScale`): BLE brightness +
  decay scale; Classic brightness + decay scale; Cell brightness + decay scale.
  FaustEngine folds decayScale into `_decayScaleFor(...)` and passes brightness
  to noteOn (Faust only; SoLoud ignores these fields).
- **Faust native** via `FaustEngine.setSynthParam` -> `setParam`:
  `barMaterial` (0 marimba / 1 vibraphone / 2 metal, applied to BLE-source bar
  notes only; neutral chirp stays marimba), `classicLp`, `wifiHeadroom`,
  `wifiBrightness`; `wifiSmooth` is sent with `updatePartials(smooth)`.
  `BleBarDsp.h` is now generated from `faust/ble_bar2.dsp` (regenerate:
  `faust -lang cpp -cn BleBarDsp -o android/app/src/main/cpp/faust_gen/BleBarDsp.h faust/ble_bar2.dsp`).
  Every change logs compact `SonNetEngine param source=.. name=.. value=..`;
  load/start logs `SonNetEngine settingsLoaded ...` and
  `SonNetEngine paramsApplied sound={...}`.
- **Cell pulsar exc-c (integrated 2026-12-25; tone params exposed later that day)**:
  continuous `pulsarDsp_` instance (`CellPulsarDsp.h`; start() initialises the
  v3 defaults exciter 2 / q 5 / noiseMix 0 / pulseWidth 0.40 / outLP 1200 and
  the Dart side immediately pushes persisted settings via EV_SET_PARAM ids
  9..13, so nothing is silently forced) mixed x `sourceGain_[cell]` x master;
  computed only while
  active or the smoothed level > 0 (CPU skip otherwise). Host-side parameter
  smoothing in native (one-pole tau `kPulsarSmoothTau=1.5 s`, applied per
  callback chunk to f0/f1..f3/g1..g3/level) — chosen over editing the v3
  .dsp so desktop v3 renders stay byte-identical. `EV_CELL_PULSAR` payload:
  [f0,f1,f2,f3,g1,g2,g3,level]. Peak meter `pulsarPeak` mirrors wifiPeak
  (index 10 of nativeGetStats, shown as `pulsarPeak=` in Faust tick lines).
  AppState `_updateCellPulsar` (1 Hz tick + parameter changes): strongest
  live cell by rssiEma; RAT preset table:
  LTE(13) -> ah F 730/1090/2440 G 1/.55/.25, base f0 65;
  NR(20) -> ee F 270/2290/3010 G 1/.50/.35, base f0 73;
  TDSCDMA(17) -> ee (same gains), base f0 61;
  GSM(16) -> oo F 300/870/2240 G 1/.45/.22, base f0 55;
  UMTS(3) -> oo, base f0 61; CDMA(4) -> 'uh' F 600/1000/2300 G 1/.50/.22,
  base f0 49; unknown -> ah, base f0 65. f0 = base * 2^cellOctave clamp
  30..220; formants scaled by f0/73 (clamped F1 100..3000, F2 300..8000,
  F3 800..12000); strength = (rssiEma+120)/60 clamp; gain = strength *
  `FaustEngine.cellPulsarTrim` (0.5); no cells / cell off / membrane selected
  / engine stopped -> level 0 (1.5 s fade). Mapper `cellPulsarActive` flag
  suppresses cell pad/strike triggers while Faust + pulsar selected. Under
  SoLoud the selector is inactive (UI note says unsupported) and the square
  pad path is unchanged. Log line each tick while active:
  `SonNetEngine cellPulsar=active rat=LTE(13) f0=65.0 F=[650.0,970.5,2172.6]
  G=[1.00,0.55,0.25] strength=0.25 gain=0.125 oct=0`; transitions log
  `cellPulsar=inactive reason=instrument-membrane|cell-off|engine-stopped|no-cells`.
  **Carrier frequency finding**: ClassicCellPlugin.kt emits only identity,
  rssi, rat, level — no earfcn/nrarfcn/uarfcn; proper ARFCN->MHz needs band
  tables for LTE/UMTS/GSM and there is no defined carrier-MHz -> f0 musical
  mapping, so no carrier freq was fabricated; RAT base f0 + octave is used
  (NR ARFCN is global-formula but alone not enough). On-device (<device-serial>,
  2026-12-25, build install 08:54:59, pid 28390): Cell ON (cells=13
  registered=1, strongest LTE rssi ~-105 dBm) + selector pulsar -> cellPulsar
  active lines f0=65.0 F scaled, gain=0.125, tick `pulsarPeak=0.044..0.049`,
  `bar` notes + WiFi partialSlots 5-10 sounding concurrently, membrane=0
  (strikes suppressed); cell octave +1 -> oct=1 f0=130.0 F=[1300.0,1941.1,
  4345.2] in logs; selector membrane -> `cellPulsar=inactive
  reason=instrument-membrane`, `mapped=1 sources=cell`, membrane=1 strike
  resumed, pulsarPeak decayed 0.044->0.027->0.014->0.007; cell gain 0% ->
  `pulsarPeak=0.000` (silent), restore 100% -> 0.044; Stop while pulsar
  active -> `SonNetFaust streamStopped voices=0 partials=0 pulsar=0`,
  `state=stopped activeVoices=0`, tick peak=0.000 pulsarPeak=0.000
  pulsarActive=0; SoLoud fallback regression -> `state=started`, partials
  slots=8-9, `mapped=1 sources=cell` pad triggers, Stop clean. Selector reset
  to membrane and cell octave 0, sources off, engine Faust persisted; final
  relaunch settingsLoaded shows engine=faust theme=emerald
  cellInstrument=membrane cellOctave=0.
- Oboe is vendored unmodified from Faust 2.95.5 install; Apache-2.0 license texts are in
  `android/app/src/main/cpp/oboe/LICENSE` and `NOTICE`.
- The audio callback never allocates/locks/logs. Voice objects + DSP state are allocated in `start()`
  before the stream starts.

## On-device gates - 2026-12-25 evening (32 partials / no SoLoud / cell level / voicing)

Device OPPO <device-serial>, APK debug built 21:5x (native 32-partial `WifiAdditiveDsp.h` regenerated),
installed with `adb install -r`.

- **Symbols**: `llvm-nm -D --defined-only libfaust_engine.so` -> 11 exports, all under
  `Java_io_github_kerianvaraine_son_1net_faust_FaustNative_native{Init,Start,Stop,NoteOn,SetMasterGain,
  SetSourceGain,SetParam,GetStats,UpdateWifiPartials,GetWifiPartials,SetCellPulsar}`; no new export
  added (membranePeak rides the existing `nativeGetStats`, now 12 jlongs).
- **Fresh launch (prefs cleared)**: `settingsLoaded theme=emerald engine=faust volume=0.80
  gains=ble:1.00,... sound={"bleVoicing":"strum",...,"wifiMaxPartials":16,...,"classicVoicing":"chord",
  ...,"cellInstrument":"membrane"}`; Experiments dump shows THEME (Emerald/Nord), SYNTHETIC BLE,
  AUDITION TIMBRES only - no Synthesis engine switch.
- **Legacy soloud pref migration**: injected `sonnet.v1.engine=soloud` in the prefs XML, relaunch
  -> `settingsLoaded theme=emerald engine=faust engineMigrated=soloud->faust volume=0.80 ...`,
  prefs rewritten `sonnet.v1.engine=faust`; Start runs Faust (`SonNetFaust init ok=true`).
- **WiFi 32 partials**: WiFi max partials set to 32 (`param source=wifi name=maxPartials value=32`),
  floor -110 dBm (lowest); real RF snapshot varied 5-14 APs per scan (`detail="14 APs"`), aggregator
  up to 44 live wifi tracks; Start with WiFi on -> `partialSlots=32 partials=slots=32 voices=32
  sumEff=1.408 wifiGain=1.00 cap=32 peak=0.237` (`peak` 0.221-0.279 over >30 one-second ticks,
  max 0.384/0.391 only while WiFi gain was 150%), never near 0.9; readback 32/32 freqs & gains,
  spectrum header `WIFI SPECTRUM | 32 partials` with rows e.g. `550.0 Hz ×1 | -71 dBm`,
  `723.6 Hz ×3`, `735.6 Hz ×3`, `980.8 Hz ×4`; inner panel scroll works, zero RenderFlex/overflow
  errors in logcat. WiFi gain 0% -> `wifiGain=0.00 ... peak=0.000` while slots stay 32; restored.
- **Stop**: `SonNetFaust streamStopped voices=0 partials=0 pulsar=0`, `SonNetEngine state=stopped
  activeVoices=0`, `SonNetBackground service=destroyed wakeLock=released notification=removed`,
  next tick `partialSlots=0 voices=0 sumEff=0.000 peak=0.000`, zero `E/flutter`/FATAL.
- **Cell levels**: Cell ON (`cells=6 registered=1`, strongest LTE rssi -105 dBm) + Pulsar ->
  `cellPulsar=active rat=LTE(13) f0=65.0 F=[650.0,970.5,2172.6] G=[1.00,0.55,0.25] rssi=-105
  strength=0.44 gain=0.609 oct=0` (was gain 0.125); ticks `pulsarPeak=0.244..0.245
  pulsarActive=1` (target band 0.15-0.30; old 0.044). Cell gain 0% -> `sourceGain=...cell:0.00`,
  ticks `pulsarPeak=0.000` while pulsar active; restored 100% -> gain 0.609. Switch to Membrane ->
  `param source=cell name=cellInstrument value=membrane`, `cellPulsar=inactive
  reason=instrument-membrane`, `mapped=1 sources=cell`; ticks `membrane=9..19`,
  `membranePeak=0.021..0.023` at strikes (trim 1.6 -> ~+4.1 dB; old trim 1.0), 0.001-0.010 between;
  Cell gain 0% -> `membranePeak=0.000` while `membrane` counter keeps rising (18 -> 19); restored.
  WiFi contribution concurrently unchanged in shape (`partials slots=11..14 peak 0.29-0.39` at
  wifiGain 1.50).
- **BLE voicing (synthetic 4 devices, `unique=4`)**: Chord -> `voicing=ble:chord emitted=4
  queued=0 live=4 pitches=[784.0,659.3,659.3,523.3]`, mapped lines `blePitches=[...] voice
  chord`; beats where the 8/s strike cap is already full log `emitted=0 queued=0 ... cap=hit
  live=4`. Switch to Strum -> `param source=ble name=voicing value=strum`,
  `voicing=ble:strum queued=4 spacingMs=159 beat=151` then `emitted=1 queued=3 pitchHz=880.0
  id=#0de1f5`, `emitted=1 queued=2 pitchHz=784.0 id=#0de062`, `emitted=1 queued=1
  pitchHz=523.3 id=#0ddecf`, next beat replaces the stale queue; cap pressure logs
  `emitted=0 queued=N drop=lowest cap=hit`; next beat `pitchHz=880.0`, `784.0`...
- **Classic voicing (1 real device found `id=#6162a6`)**: Chord -> `voicing=classic:chord
  emitted=1 queued=0 live=1 pitches=[278.8]`; Strum -> `param source=classic name=voicing
  value=strum`, `voicing=classic:strum queued=1 spacingMs=100 intervalMs=2109` then `emitted=1
  queued=0 pitchHz=280.2`, next cycle ~2.1-2.5 s `queued=1 spacingMs=100 intervalMs=2048/-1937`.
  Fabricated multi-device proof (temp Dart script, not in repo): Classic chord 4 devices ->
  one trigger per device with own pitch/velocity (`340.2/286.1/270.0/240.5 Hz`,
  vels 0.71/0.58/0.45/0.34); 5 devices -> strongest 4 then rotation cycle0 a,b,c,d -> cycle1
  e,a,b,c -> cycle2 d,e,a,b; Classic strum 4 devices -> 1 emission per 100 ms tick (4 total in
  0..300 ms, RSSI-desc 340.2/326.7/277.9/247.6 Hz), next cycle at 1800 ms (last emission
  300 ms + interval 1500 ms); BLE chord 10 devices -> 8 per beat (bar pool cap), rotated subset
  across beats; settings round-trip defaults strum/chord, invalid values fall back.
- **Voicing persistence**: set BLE chord + Classic strum -> prefs `bleVoicing":"chord"`,
  `classicVoicing":"strum"`; force-stop + relaunch -> `loaded bleVoicing=chord
  wifiMaxPartials=32 classicVoicing=strum`; collapsed subtitles show `8/s chord`, `vel 1.3 strum`,
  `max 32`.
- **Final clean state**: `run-as ... rm -f shared_prefs/FlutterSharedPreferences.xml`, relaunch ->
  `settingsLoaded theme=emerald engine=faust volume=0.80 gains=ble:1.00,wifi:1.00,classic:1.00,
  cell:1.00 ... bleVoicing":"strum" ... wifiMaxPartials":16 ... classicVoicing":"chord" ...
  cellInstrument":"membrane"`, running=false, liveDevices=0 (sources off), app foreground;
  `accelerometer_rotation 1`, `user_rotation 0`, `svc power stayon false` restored.
## On-device gates - 2026-12-25 late (pulsar params exposed, Classic FM interim, BLE materials)

Device OPPO <device-serial>, APK debug built 22:37 (native ClassicFmDsp + pulsar param ids),
`adb install -r` ok; `llvm-nm` on libfaust_engine.so: 11 exports unchanged (all
`Java_io_github_kerianvaraine_son_1net_faust_FaustNative_*`; nativeGetStats now returns 17 jlongs).

- **Desktop classic_fm.dsp**: native compile exit 0; MCP compile ok=true 0 in / 1 out /
  8 controls; controls diff native + MCP 8/8 (`out/classic_fm_controls_diff.txt`,
  `CONTROLS_DIFF_ALL_OK=true`). Renders (`out/stats_classic_fm.txt`, 2.5 s single strike,
  gain 0.8, decay 0.9, ratio 3.5, modDecay 0.35): 262 Hz idx 0.9 LP 1200 (app default)
  peak 0.4836 rms -24.53 dBFS; 330 idx 0.9 LP 1200 peak 0.4216 rms -25.01; 330 idx 0.2
  LP 1200 peak 0.6685 rms -22.56; 330 idx 0.9 LP 600 peak 0.3450 rms -26.55; 330 decay
  2.0 LP 1200 peak 0.4217 rms -21.54; 440 idx 0.9 LP 1200 peak 0.3736 rms -25.62; all
  nonfinite=0, over1.0=0. MCP aligned renders (`out/mcp_classic_fm.txt`) match peak/rms
  to 4 decimals; decay-windowed centroid separates index and LP at 330 Hz: idx 0.9 LP
  1200 = 571.3 Hz, idx 0.2 = 388.5 Hz, idx 0.9 LP 600 = 383.5 Hz; clip 0, nonFinite 0.
- **Fresh launch defaults**: `settingsLoaded theme=emerald engine=faust volume=0.80
  gains=... classicLpHz":1200.0 ... classicBrightness":0.9 ... cellInstrument":"membrane"
  ... cellPulsarExciter":2,"cellPulsarQ":5.0,"cellPulsarNoiseMix":0.0,
  "cellPulsarPulseWidth":0.4,"cellPulsarOutLpHz":1200.0`.
- **Pulsar subsection UI**: Cellular tile expanded with Membrane shows PULSAR / EXCITER
  (Wide pulse | Granular | Near-additive) + Q / noiseMix (label "breath; high =
  static/hiss") / Pulse width / Out LP greyed (Opacity 0.45 + IgnorePointer) with note
  "Pulsar parameters are disabled while Instrument is Membrane."; selecting Pulsar
  exc-c logs `param source=cell name=cellInstrument value=pulsar` and enables them.
- **Pulsar defaults run** (Cell on, cells=6 registered=1, strongest LTE -105 dBm, Start):
  `cellPulsar=active ... strength=0.44 gain=0.609 oct=0 exc=2 q=5.0 noise=0.00 pw=0.40
  lp=1200`; ticks `pulsarPeak=0.242..0.244 pulsarActive=1 pulsarCfg=2/5.0/0.00/0.40/1200`
  (native readback).
- **Pulsar param changes**: tap Wide pulse -> `param source=cell name=pulsarExciter
  value=0`, ticks `pulsarCfg=0/5.0/0.00/0.40/1200`, `pulsarPeak` changed from 0.242 to
  0.303-0.383. Slider drags -> logs `pulsarQ` (to 20.0), `pulsarNoiseMix` (0.30),
  `pulsarPulseWidth` (0.50), `pulsarOutLP` (3000) and native readback
  `pulsarCfg=0/20.0/0.30/0.50/3000` with `pulsarPeak=0.159..0.185`.
- **Pulsar persistence**: force-stop + relaunch -> `settingsLoaded ... pulsar=exc:0
  q:20.0 noise:0.3 pw:0.49999999999999994 lp:3000.0`; after enabling Cell + Start, tick
  `pulsarCfg=0/20.0/0.30/0.50/3000` and `pulsarPeak=0.161..0.181`.
- **Classic FM on real RF**: Classic source on -> 1 live device (`unique=1 cycle N
  discovering selfFiltered=0`); notes fire as `voicing=classic:chord emitted=1 queued=0
  live=1 pitches=[243.3]` / `[245.6]`, `mapped=1 sources=classic`, tick `classic=1..`
  (notesClassic counter rises), zero `SonNetFaust error`. Brightness drag 0.90 -> 0.29
  logs `param source=classic name=brightness value=0.86...0.29`; LP cutoff drag 1200 ->
  750 logs `param source=classic name=lpHz value=1050...750`; chord notes keep firing
  (`emitted=1 pitches=[263.4]`). Audition button: `audition=ble 220.0/440.0/880.0`,
  `audition=classic pitchHz=330.0 velocity=0.9` (FM voice, notesClassic rises),
  `audition=cell 98.0/196.0`; state started line shows
  `timbres=faust:ble->bar,classic->fm,cell->membrane/pulsar,wifi->additive32`.
- **BLE material spot-check** (synthetic 4 devices, engine running): tap Metal ->
  `param source=ble name=material value=metal`, BLE strum notes continue
  (`voicing=ble:strum emitted=1 ... pitchHz=880.0`, `mapped=1 sources=ble`), tick
  `bar=151` (rising); tap Vibraphone -> `param source=ble name=material value=vibraphone`,
  subtitle `vibraphone`, tick `bar=198`; no errors.
- **Stop**: `streamStopped voices=0 partials=0 pulsar=0`, `state=stopped
  activeVoices=0 triggersTotal=457`, `service=destroyed wakeLock=released
  notification=removed`; next idle tick `liveDevices=0 partialSlots=0 peak=0.000
  pulsarCfg=2/5.0/0.00/0.40/1200`.
- **Final clean state**: prefs cleared (`run-as ... rm -f
  shared_prefs/FlutterSharedPreferences.xml`), relaunch -> defaults (see Fresh launch
  above, gains all 1.00), sources off, engine stopped, Emerald/Faust, app foreground;
  `accelerometer_rotation 1`, `user_rotation 0`, stayon off. (Gotcha: while scrolling
  the page with swipe gestures crossing a Slider row, Flutter's Slider captured the drag
  and persisted `gain.cell=0.5`; the prefs file was cleared again and the app relaunched
  without further swipes.)