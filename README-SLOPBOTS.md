# son-net

A single-user Android prototype that turns the radio signals around your phone
into live generative sound.

- **BLE advertisements** drive the rhythm: the aggregate BLE ad rate sets an
  internal grid pulse (`derivedPulseBpm`, shown read-only), and every live BLE
  device is voiced as its own struck bar note (`ble_bar2`) on that grid. The
  BLE **Voicing** setting picks **Strum** (default: all live devices queued
  RSSI-desc at beat time and emitted spaced across the beat, at least one per
  ~100 ms evaluate tick) or **Chord** (all live devices struck together,
  rotated subset when the bar pool / caps / max strikes per second limit).
  Per-device RSSI sets pitch over a 3-octave A-minor pentatonic (220–1568 Hz)
  and velocity (`pow(strength, 1.5)`), so near/far devices differ clearly in
  both pitch and loudness.
- **WiFi** access points form a slow evolving **triangle-pad** backdrop:
  base note quantized from the **strongest** live AP RSSI plus a continuous
  detune from the mean RSSI and AP count (so it drifts audibly as the
  environment changes); attack speed and pad length follow the WiFi scan update
  rate; pads retrigger before they fully decay so they overlap/flow.
- **Classic Bluetooth** (INTERIM sound): live devices each get their own FM
  bell note (`classic_fm`, the BLE lab's index-high FM example: 2-operator
  phase modulation with ratio 3.5 / modDecay 0.35 fixed, post lowpass
  `outLP`, 4-voice pool): own RSSI -> pitch (scale / detune / octave /
  optional device-class bucket) and own velocity (`classicVelocityCurve`);
  brightness = FM peak index 0..1 (default 0.46), LP cutoff ->
  `outLP` (default 2650 Hz), decay scale -> T60; the aggregate scan rate
  still sets the cycle interval. **Voicing** selects **Strum** (default: queued RSSI-desc, one emission per ~100 ms tick) or **Chord** (all
  live devices together; with more than 4 the strongest 4 are played and
  rotate across cycles); the Strum queue's next cycle starts from the last emission + interval.
- **Cellular** info drives the Cell Instrument selector (Sound design >
  Cellular): either the continuous **Pulsar exc-c** drone (`cell_pulsar_v3.dsp`, default) or struck circular **membrane** hits (`cell_membrane.dsp`,
  native membrane voice trim 1.6). The strongest live cell by RSSI EMA
  drives the pulsar: f0 = RAT base x cell octave (clamp 30-220 Hz), RAT-mapped
  vowel formants scaled by f0/73 (LTE->ah, NR/TD->ee, GSM/UMTS->oo,
  CDMA->uh), 1.5 s host-side parameter glides. Pulsar level =
  min(1, ((rssi+120)/60)^0.6 x 1.4) (`cellPulsarStrengthExponent` 0.6,
  `cellPulsarTrim` 1.4; a -105 dBm cell gives strength 0.44, gain 0.609).
  Pulsar parameters are exposed in the Cellular tile's **PULSAR** subsection
  (enabled while Instrument = Pulsar exc-c, greyed with a note when
  Membrane; persisted in SoundSettings; native glides them with the same
  1.5 s tau): **Exciter** 0 Wide pulse / 1 Granular / 2 Near-additive
  (default 0), **Q** 1..40 (default 30.5), **noiseMix** 0..1 (default 0.03; breath
  noise - high values = static/hiss), **pulseWidth** 0.05..0.60 (default
  0.28, exciter 0 only), **Out LP** 300..12000 Hz (default 6100). Cell gain
  0% silences both instruments. (The old "Cell speech drone" Klatt-vowel
  experiment was removed - see UI below.)

- **WiFi** in the current build is a persistent **additive spectral chord** of
  up to **32** pure sine partials (one per strongest AP, mono/centred, no
  stereo/panning): each AP's band in MHz is mapped literally to pitch
  (2412 MHz -> 241.2 Hz, 5180 -> 518 Hz, 6100 -> 610 Hz), same-MHz APs ranked
  RSSI-desc get harmonic multiples that **wrap x1..x4** (5th -> x1 again,
  clamped to <= 1800 Hz), and every extra occurrence of the same sounding
  frequency gets a **+6 cent detune** per duplicate (`partialDupDetuneCents`).
  RSSI sets a partial gain, and gains swell over the native `smooth` tau
  (default 1.5 s). The old WiFi triangle-pad triggers are skipped by the Mapper
  (`wifiPartials: true`); the additive pool IS the WiFi sound now.
- Loudness differences survive: per-voice velocity floor is only 0.05 and the
  limiter runs at 0 dB drive (ceiling -1 dB) instead of boosting/compressing.
- Total live unique device count is still computed/logged as `density` for
  future use, but it has **no audio effect**: the earlier filtered-noise
  "wash" was removed by user direction because it masked the notes.

There is **no tempo control anywhere**: the rhythm is derived from scan rates
and mapping rules. Sound controls are master **Volume** and four per-source
**Gain** sliders (BLE / WiFi / Classic / Cell, 0–150%; fresh-install defaults BLE 40% / WiFi 65% / Classic 30% / Cell 95%, persisted).
No recording or export in Phase 1.

Stack: Flutter + Kotlin platform channels + `flutter_blue_plus` + `wifi_scan` +
the native route-i Oboe/Faust engine `libfaust_engine.so` (the only synthesis
engine, see "Synthesis engine" below). The SoLoud fallback engine and the
`flutter_soloud` dependency were removed.

## UI

The main screen is deliberately clean and contains only the everyday controls:

- **Sources** — four toggle rows: BLE, WiFi, Classic BT, Cellular (all off by
  default). Toggles render as terminal-style **checkboxes** (`[X]` checked =
  accent, `[ ]` unchecked = muted) in a fixed-size box inside a comfortable
  hit area — the checkbox/row footprint is identical checked vs unchecked
  (identical bounds, no reflow). When synthetic BLE is on, the BLE row is
  relabeled `BLE — SYNTHETIC`.
- **Sound** — master **Volume** slider, the four per-source **Gain** sliders
  (BLE / WiFi / Classic / Cell, 0–150%), and the read-only derived-pulse row.
- **Start engine / Stop engine** — big primary button.
- **Status** - per-source status panel with state chip, events/sec, unique
  count, last-seen age, detail line, and (BLE/Classic/Cellular, and WiFi when
  the spectrum panel is hidden) the top-N nearest device rows (tap a row to
  manually ignore/un-ignore that device). While WiFi is enabled and the
  engine is running (partial targets present), the **WIFI SPECTRUM** panel
  nested under the WiFi row **is the WiFi detail view**: the WiFi top-N
  device rows are suppressed to avoid showing the same AP frequency/RSSI
  twice, while the WiFi summary line (state, ev/s, unique, last seen, AP
  count) stays. The panel shows one row per active WiFi additive partial (up
  to 32; the header shows the count and the row list is height-capped at
  ~300 logical px with its own vertical scroll so 32 rows never overflow the
  outer list), sorted by sounding frequency: freq label with harmonic multiple
  (e.g. `487.4 Hz ×2`), a thin level bar normalised to the strongest gain in
  the list (alternating accent/green bars), and the AP's dBm value
  right-aligned. **Tap a spectrum row to ignore/un-ignore that WiFi AP**
  (same manual-ignore as the device rows; ignored APs stay visible in the
  panel dimmed/struck-through with an `ignored` tag so they can be tapped
  again). It reads the same `PartialSpec` targets AppState pushes to the
  native Faust additive voice (no second mapping); hidden when WiFi is off / stopped (the
  WiFi top-N rows return).

**Sound design** — a dedicated section directly below **Status** (separate
from Experiments/debug), with one collapsed-by-default dropdown per source:
**BLE**, **WiFi**, **Classic BT**, **Cellular** (see "Sound design & persisted
settings" below).

Everything test/experimental lives in **one section at the very bottom**:
**"Experiments / debug"** - a collapsed card on every launch. Expanding it
reveals:

1. **Theme** segmented switch - **Emerald (dark)** (default) / **Nord
   (light)**. Persisted; the whole app rebuilds immediately on toggle. Both
   themes are monospace Iosevka throughout; see "Themes" below.
2. **SYNTHETIC BLE (debug only)** - fake advertiser injector (terminal-style
   checkbox), no radio.
3. **AUDITION TIMBRES (debug only)** - plays the Faust audition sequence.

(The former **Synthesis engine** switch was removed together with the SoLoud
fallback engine; a legacy persisted `soloud` value loads as Faust.)

### Themes

Themes live in `lib/ui/theme.dart` (`SonNetPalette` ThemeExtension +
`sonNetTheme(choice)`); widgets read palette/`ColorScheme` tokens instead of
hard-coded colours. The toggle is **Experiments / debug > THEME**. The bundled
**Iosevka** font (`assets/fonts/iosevka.ttf`, declared in `pubspec.yaml`) is
the primary typeface for all text in both themes (fallbacks: monospace,
RobotoMono, Courier New). It is a single static Regular 400 face (no separate
bold face is bundled), so bold-styled text uses that face.

- **Emerald CRT (dark, default)** - bg `#04120C`, panel `#071F13`/`#0A1F16`,
  borders `#14532D`/`#166534`, accent `#34D399`, secondary `#10B981`, text
  `#B7FFD2`/headings `#ECFDF5`, warn `#FBBF24`; square corners (card/control
  radius 4, chip 3), monospace (`fontFamily: monospace`, fallbacks
  `RobotoMono`/`Courier New`), thin rectangular slider tracks (7 px) with
  square thumbs. The Experiments card uses a solid `#166534` border (dashed
  would need a CustomPaint wrapper around ExpansionTile; solid chosen as the
  clean simplification).
- **Nord (light)** - bg `#2E3440`, panel `#3B4252`/`#434C5E`, border `#4C566A`,
  text `#D8DEE9`/headings `#ECEFF4`, frost accent `#88C0D0`, green `#A3BE8C`,
  rounded radii 12 (cards) / 10 (controls), same monospace type.

Theme choice is persisted: toggling rebuilds `MaterialApp` immediately and the
choice is restored on the next launch (fresh installs default to Emerald).

## Sound design & persisted settings

**Persistence** (SharedPreferences, version-prefixed keys `sonnet.v1.*`,
debounced ~300 ms saves, tolerant load with safe defaults on missing/corrupt
values): theme choice, master volume, all four source gains, and every
sound-design parameter below. The legacy `sonnet.v1.engine` key is still
read/written as `faust`; a persisted `soloud` value loads as Faust and logs
`engineMigrated=soloud->faust` before rewriting the key. Force-stop + relaunch
restores all of them. Fresh-install defaults are the owner's on-device tuned
values baked into the code on 2026-12-29 (pulled from the phone's
SharedPreferences): volume 0.8, gains BLE 40% / WiFi 65% / Classic 30% /
Cell 95%, and the sound-design table below. Toggles that remain session-only:
source on/off, synthetic BLE, manual ignore marks (unchanged).

**SOUND DESIGN** sits below the Status panel (collapsed by default per
source; each row summarizes its current values and expands to sliders /
segmented buttons / checkboxes). Changes apply live and log
`SonNetEngine param source=.. name=.. value=..` (compact, on change only).

**Octave shifter (all four sources, −2…+2, default 0)** — applied in the
Mapper / target generation, NOT playback speed: BLE pitch ×2^n, WiFi partial
frequencies ×2^n (the WiFi spectrum panel shows the sounding frequency),
Classic ping pitch ×2^n, Cell membrane fundamental ×2^n, pulsar f0 ×2^n.
Applied in the mapper / target generation so the native voices receive the
shifted pitch directly.

| Source | Control | Range / default | Built in | Layer |
| :--- | :--- | :--- | :--- | :--- |
| BLE | Octave | −2…+2 / 0 | Mapper (`blePitchHz`) | Mapper |
| BLE | Material | Marimba / Vibraphone / Metal / Marimba | `ble_bar2` material control (`barMaterial`), BLE notes only | **Faust DSP** |
| BLE | Brightness | 0…1 / 0.07 | per-trigger brightness | **Faust DSP** |
| BLE | Decay scale | 0.5…2.0 / 1.85 | per-trigger decay multiplier | **Faust DSP** |
| BLE | Pitch range | 1…5 oct / 2 | Mapper pentatonic scale span | Mapper |
| BLE | Velocity curve | 0.5…3.0 / 1.5 | Mapper `strength^curve` | Mapper |
| BLE | Max strikes/s | 1…16 / 16 | Mapper BLE strike cap per trailing second | Mapper |
| BLE | Voicing | Strum (default) / Chord | Mapper: Strum queues all live BLE devices RSSI-desc and emits spaced across the beat (spacing = beatPeriod/count, min ~100 ms tick; stale queue replaced on each new beat/caps drop lowest priority); Chord strikes all together (bar pool 8, strongest/rotating subset when exceeded) | Mapper + Faust bar pool |
| WiFi | Octave | −2…+2 / 0 | Mapper partial freqs ×2^n (spectrum shows sounding Hz) | Mapper |
| WiFi | Smooth tau | 0.1…10 s / 1.5 | `wifi_additive` `smooth` (partial glide/crossfade) | **Faust DSP** |
| WiFi | Headroom | 0.1…1.0 / 0.5 | `wifi_additive` equal-power `headroom` | **Faust DSP** |
| WiFi | Max partials | 8 / 16 / 24 / 32 / 32 | Mapper pool cap (default 32, native/DSP supports 32) | Mapper + Faust additive32 |
| WiFi | Min RSSI floor | −110…−50 dBm / −110 | Mapper excludes weaker APs | Mapper |
| WiFi | Brightness LP | 500…20000 Hz / 7200 | `wifi_additive` post lowpass | **Faust DSP** |
| WiFi | Gain curve exp | 0.3…3.0 / 2.0 | Mapper `rawGain^exp` | Mapper |
| Classic BT | Octave | −2…+2 / 0 | Mapper pad pitch ×2^n | Mapper |
| Classic BT | LP cutoff | 200…5000 Hz / 2650 | `classic_fm` `outLP` (`classicLp`, FM post lowpass) | **Faust DSP** |
| Classic BT | Decay scale | 0.5…2.0 / 1.75 | per-trigger decay multiplier (FM T60) | **Faust DSP** |
| Classic BT | Brightness | 0…1 / 0.46 | per-trigger FM peak index (lab scale 0..1; default 0.46) | Mapper → **Faust DSP** |
| Classic BT | Device-class pitch | off / on / off | Mapper maps Bluetooth major device class to Classic scale bucket (phone→high, peripheral→low; unknown falls back to RSSI) | Mapper |
| Classic BT | Velocity curve | 0.5…3.0 / 1.8 | Mapper per-device velocity curve | Mapper |
| Classic BT | Voicing | Strum (default) / Chord | Mapper: Chord strikes all live Classic devices together (pool 4 -> strongest 4 rotated across cycles); Strum queues them RSSI-desc one per ~100 ms evaluate tick, next interval from last emission + interval | Mapper + Faust classic pool |
| Cellular | Octave | -2..+2 / 0 | Mapper fundamental x2^n (membrane pads) / pulsar f0 x2^n (AppState target) | Mapper |
| Cellular | Instrument | Pulsar exc-c (default) / Membrane | Membrane = struck hits (pool 4, native voice trim 1.6); Pulsar exc-c = continuous formant drone driven from the strongest cell (`setCellPulsar`, 1.5 s native glides, strength = ((rssi+120)/60)^0.6, gain = min(1, strength x 1.4); mapper cell strikes suppressed) | **Faust DSP** |
| Cellular | Pulsar Exciter | 0 Wide pulse / 1 Granular / 2 Near-additive (default 0) | Pulsar `exciter` via `setSynthParam('pulsarExciter')` (glided 1.5 s) | **Faust DSP** |
| Cellular | Pulsar Q | 1…40 / 30.5 | Pulsar formant Q `pulsarQ` | **Faust DSP** |
| Cellular | Pulsar noiseMix | 0…1 / 0.03 (high = static/hiss) | Pulsar breath noise `pulsarNoiseMix` | **Faust DSP** |
| Cellular | Pulsar pulse width | 0.05…0.60 / 0.28 | Pulsar `pulseWidth` (exciter 0 only) `pulsarPulseWidth` | **Faust DSP** |
| Cellular | Pulsar Out LP | 300…12000 Hz / 6100 | Pulsar post lowpass `pulsarOutLP` | **Faust DSP** |
| Cellular | Decay scale | 0.5…2.0 / 1.70 | per-trigger decay multiplier | **Faust DSP** |
| Cellular | Brightness | 0…1 / 0.78 | per-trigger brightness | **Faust DSP** |

"Faust DSP" controls shape the native Faust voices via `setSynthParam`;
"Mapper" controls shape the triggers/targets before they reach the engine.
The Voicing controls (BLE and Classic) select per-device chord vs strum
gestures and are persisted with the other sound settings. All defaults in
the table above are the owner's on-device tuned values (pulled from the
phone's SharedPreferences and baked into `SoundSettings` / gain defaults on
2026-12-29); already-stored values keep loading untouched (fromJson
preserves stored numbers).

---

The **Cell speech drone experiment has been removed** from the app: its card,
"Preview vowels" button, AppState experiment flag, the Mapper's
`cellSpeechDrone` pad skip, and the engine Klatt speech-drone code are all
gone. Cell sound now comes from the Faust membrane or the Faust Pulsar exc-c
continuous drone (selector in Sound design > Cellular).

---

## Build

Requirements on the dev machine: Flutter 3.44+ (Dart 3.12+), Android SDK at
`<home>\SDK\Android\Sdk`, phone plugged in with USB debugging on.

```powershell
flutter analyze
flutter build apk --debug
```

The first debug build compiles the native Faust/Oboe/NDK pieces and can take
~10–15 minutes; incremental builds are ~1 minute. Output APK:
`build\app\outputs\flutter-apk\app-debug.apk`.

## Install & run

```powershell
& '<home>\SDK\Android\Sdk\platform-tools\adb.exe' devices
& '<home>\SDK\Android\Sdk\platform-tools\adb.exe' install -r build\app\outputs\flutter-apk\app-debug.apk
& '<home>\SDK\Android\Sdk\platform-tools\adb.exe' shell am start -n io.github.kerianvaraine.son_net/.MainActivity
```

Proof / debug logs (tagged lines, at most ~1/sec per tag):

```powershell
& '<home>\SDK\Android\Sdk\platform-tools\adb.exe' logcat -c
# ...use the app...
& '<home>\SDK\Android\Sdk\platform-tools\adb.exe' logcat -d -v time |
  Select-String 'SonNetScan|SonNetEngine'
```

`SonNetScan` lines carry per-source state/counters; `SonNetEngine` lines carry
engine activity (`activeVoices`, `triggersPerSec`, bus counts, `density`,
`derivedPulseBpm`). There is no noise bed (`noiseBed=none`); density is logged
only. `SonNetEngine audition=<bus>` lines appear once per bus when the debug
audition button runs.

## Background mode (screen locked)

While the engine is running the app starts a foreground service
(`SonNetService`) with an ongoing low-importance notification
**"son-net listening"** in the `sonnet_background` channel (tap it to
reopen the app) and holds a partial wake lock. Scanners, mapper and audio
stay in the Flutter process — the service only keeps the process alive and
the CPU awake. It is started/stopped in lockstep with the engine: **Stop
engine** removes the notification, releases the wake lock and stops the
service.

- Android 13+ asks for **notification permission** on the first engine
  start. If denied, the service still runs; only the shade notification is
  hidden.
- **Lock-screen behaviour:** with the screen locked the engine keeps
  playing and counters keep advancing (`SonNetScan`/`SonNetEngine` lines
  continue every second). Unlocking returns to the same UI state.
- **WiFi in the background:** Android tightens the WiFi scan quota for
  background apps (1 scan per 30 min combined), so requested scans are
  refused and the row shows `throttled` (the scanner backs off 60 s → 120 s)
  instead of erroring. Passive `SCAN_RESULTS_AVAILABLE` listening still
  costs no quota and is the primary WiFi path there; WiFi simply becomes a
  very slow backdrop until the app returns to the foreground. BLE/Classic/
  Cellular (and the debug Synthetic BLE) are unaffected.
- If an OEM battery manager kills the process anyway, the notification and
  audio stop with it — apply the OEM settings below.

## Dev-phone settings

- **Developer Options → USB debugging ON** (for `adb install` / logcat).
- **Location services ON** — required by Android for WiFi scan results and for
  cellular info.
- **Precise location granted** to son-net ("While using the app", and choose
  **Precise**, not Approximate — `wifi_scan` requires fine location even on
  Android 13+). On OPPO/ColorOS the location permission dialog is the only way
  to grant it (`adb shell pm grant` is blocked by the OS); the app asks when
  you toggle WiFi on.
- **Bluetooth ON** for BLE / Classic sources.
- **Optional:** Developer Options → **Wi-Fi scan throttling → OFF** gives
  faster WiFi updates while testing. The app is designed for throttling ON too:
  Android caps foreground WiFi scans at 4 per 2 minutes, so the scanner requests
  them at that cadence, listens for passive result broadcasts, and shows
  `throttled` instead of erroring.
- On OPPO/ColorOS, `BLUETOOTH_SCAN`/`BLUETOOTH_CONNECT` and
  `NEARBY_WIFI_DEVICES` are usually auto-granted on first toggle.
- **OPPO / ColorOS: keep it alive in the background** — ColorOS aggressively
  kills background apps unless allowed. Set all of:
  - **Allow notifications** for son-net (Android 13+ prompt on first Start),
    so the ongoing "son-net listening" notification is visible.
  - **Settings → Battery → son-net → Allow background activity** (or
    Battery usage → **Unrestricted** / "Don't optimize").
  - **Settings → Apps → son-net → Auto-launch / Startup manager → allow**
    (also called "Allow auto launch" / "Allow background running").
  - Optionally lock the app in the recents view (menu → Lock) to stop the
    "Clear all" action from killing it.
  Without these, ColorOS may kill the process shortly after the screen locks
  even with the foreground service + wake lock running.

## Permissions explained

| Source | Android permission | Why |
| --- | --- | --- |
| BLE, Classic BT | Nearby devices (`BLUETOOTH_SCAN`, `BLUETOOTH_CONNECT`) on Android 12+ (location below that) | Discovering BLE advertisers / Classic discovery |
| WiFi | Nearby Wi-Fi devices + precise location (`ACCESS_FINE_LOCATION`/`ACCESS_COARSE_LOCATION`); location service ON | Android requires fine location for WiFi scan results on every API level; results are empty without location ON |
| Cellular | Location while using the app | `TelephonyManager` cell info is location-gated |
| Background listening | `FOREGROUND_SERVICE` + `FOREGROUND_SERVICE_MEDIA_PLAYBACK` + `FOREGROUND_SERVICE_CONNECTED_DEVICE`, `WAKE_LOCK`, `POST_NOTIFICATIONS` (Android 13+) | Foreground service + ongoing notification + partial wake lock keep the process/CPU alive while the screen is locked; notification permission is optional (service still runs if denied) |

Privacy: raw MAC addresses / BSSIDs / SSIDs are **never** shown in the UI or
written to logs. Devices appear only as a short hash id (first 6 hex digits of
an internal FNV-1a hash). Note on terminology (security review 2026-12-29):
those ids are *pseudonymised, not anonymous* — FNV-1a is a fast non-cryptographic
hash, the ids are stable for a given device on this install, and the 24-bit
display prefix is linkable across sessions on the same phone. Treat the ids
in the UI/logs as device pseudonyms, not as anonymised data. Status panel states:

- `off` — source toggle is off.
- `ready` — source is starting / idle.
- `scanning` — scanner is running.
- `throttled` — scan requests are throttled/backing off (e.g. Android WiFi limit).
- `radio-off` — radio/location service is off or unavailable (detail says which).
- `no-permission` — a required permission was denied (detail says which).

Each source row shows events/sec, unique count, last-seen age, a detail line,
and up to **5 nearest live devices**: short hash id, RSSI (dBm), rate EMA for
event-driven sources (BLE/Classic) or frequency for WiFi, and last-seen age.
Exception: while the **WIFI SPECTRUM** panel is visible it replaces the WiFi
top-N device rows (see UI above); the WiFi summary line stays.

## Self-filtering and manual ignore

**Automatic self-filter** — the phone's own radio signal should not count as a
nearby device:

- **BLE**: scan results are dropped before they reach the Aggregator when the
  advertised name equals the phone's own adapter name (`adapterName`, fetched
  once and cached; errors/empty are tolerated and the raw name is never logged)
  or the remote id is Android's placeholder `02:00:00:00:00:00`. Dropped
  results are counted and logged throttled (~1 Hz max, aggregate only):
  `SonNetScan selfFiltered=ble count=N`. The scanner also logs once at start
  `SonNetScan selfFilter=ble ownName=ok|empty|error placeholder=02:00:00:00:00:00`.
- **Classic BT**: each `ACTION_FOUND` device is compared by address to
  `BluetoothAdapter.address` (when obtainable) and by name to
  `BluetoothAdapter.name` (when obtainable); matches are dropped safely (all
  errors caught). The count is shown in the scanning detail
  (`cycle N discovering selfFiltered=M`) and refreshed at most ~1 Hz when a
  drop happens. Identifier availability is logged once with the API that
  returned null/threw, never the raw value, e.g.
  `SonNetScan selfFilter=classic addr=placeholder(getAddress) name=ok(getName)`
  (Android 12+ normally returns the placeholder address to apps).
- **Own hotspot**: there is **no automatic hotspot detection** (no
  reflection/SSID-based hacks). Your hotspot shows up as a normal WiFi AP;
  ignore it manually (below) by tapping its row in the **WIFI SPECTRUM**
  panel while it is visible, or its WiFi top-N row when the panel is hidden
  (WiFi off/engine stopped).

**Manual ignore** — tap any device row in a source's top-N list, or any row
in the **WIFI SPECTRUM** panel (toggles ignore for that AP's hashed id), to
toggle ignore for that `(source, hashed id)`:

- Ignored events are dropped in the Aggregator, so unique counts, events/sec,
  density and the WiFi partial pool never include the device.
- The tapped row stays visible (dimmed, struck through, labeled `ignored`) from
  the last snapshot so it can be tapped again to restore; once untapped it
  tracks live events again.
- Each toggle logs `SonNetScan ignore source=<ble|wifi|classic|cell>
  id=#<6 hex> on|off` (hashed id only).
- Session-only: ignore marks are cleared when that source's toggle is switched
  off or the app restarts (no persistence yet; see LEARNINGS).

## Synthetic BLE (debug-only)

Debug builds include a switch **"SYNTHETIC BLE (debug only)"** inside the
collapsed **Experiments / debug** section at the bottom of the screen. When on,
the BLE source uses a fake advertiser injector (4
fake devices, random-walk RSSI) instead of the real radio: it needs no BLE
permission and touches no Bluetooth hardware. The BLE toggle is relabeled
`BLE — SYNTHETIC`, the row chip/state reads `SYNTHETIC fake BLE (not a radio)`,
and log lines are tagged synthetic.

It proves the Aggregator → Mapper → SoundEngine pipeline only - **it is not a
radio test**. Real BLE scanning is verified separately via `SonNetScan` lines.

## Audition timbres + pitch ladder (debug-only)

Debug builds include **"AUDITION TIMBRES (debug only)"** with a button
**"Audition timbres"** inside the collapsed **Experiments / debug** section.
With the engine started it plays ~0.9 s apart: bar 220 / 440 / 880 Hz,
Classic FM 330 Hz (brightness/index 0.9), then membrane 98 / 196 Hz
(`SonNetEngine audition=ble|classic|cell pitchHz=.. velocity=0.9`).
The card text shows the current bus and pitch while playing. BLE pluck and pad
mapping tunables live in the "TUNABLE BLE PLUCK PARAMETERS" and "TUNABLE PAD
PARAMETERS" blocks in `lib/core/mapper.dart`.

## Synthesis engine — Faust only

The SoLoud fallback engine and the Experiments engine switch were removed; the
app always uses the native Faust engine (route i: our own Oboe output stream
plus statically compiled generated Faust C++ in `libfaust_engine.so`, built from
`android/app/src/main/cpp/` by CMake; sources + render presets in `faust/`).
A legacy persisted `soloud` engine pref loads as Faust and logs
`engineMigrated=soloud->faust`.

Per-source routing (explicit table `FaustEngine.sourceInstrument` in
`lib/engine/faust_engine.dart`):

- **BLE** -> bar (`faust/ble_bar2.dsp`, 8-voice pool, material control) — every
  live device gets its own trigger from the Mapper (Strum or Chord voicing);
  pitch/velocity are per device, duration -> decay scale.
- **Classic BT** -> INTERIM FM bell (`faust/classic_fm.dsp`, 4-voice pool:
  2-op phase modulation from the BLE lab index-high example, ratio 3.5 /
  modDecay 0.35 fixed, post lowpass `outLP`; replaces classic_ping, which
  stays in `faust/` for reference) — one trigger per live device (Chord or
  Strum voicing), brightness = FM peak index (default 0.46), LP cutoff ->
  outLP (default 2650 Hz).
- **Cellular** -> struck circular membrane (`faust/cell_membrane.dsp`,
  4-voice pool, native voice trim 1.6) or the continuous Pulsar exc-c drone
  (`faust/cell_pulsar_v3.dsp`; exciter/q/noiseMix/pulseWidth/outLP are
  persisted settings pushed via `setSynthParam('pulsar*')` and glided
  natively with tau 1.5 s).
- **Neutral** (test/chirp/audition) -> bar.
- **WiFi** -> 32-partial additive chord (`faust/wifi_additive.dsp`, 69
  controls = 5 globals + 32 x (freq, gain), continuous; same
  `Mapper.partialTargets` freqs/gains, smoothed in-DSP with `smooth` tau 3 s,
  golden-quadratic phase spread `phi_i = 2*PI*frac(i*i*0.6180339887498949)`
  and equal-power auto-normalisation so peaks stay bounded; max 32 active
  slots, `partialPoolMax = 32`).

Startup chirp: bar E5 then A5 (2 x 300 ms, 200 ms gap); startup log lines:
native `SonNetFaust init ok=true` / `start ok=true` / `streamStarted sr=...`,
Dart `SonNetEngine state=started engine=faust ... timbres=faust:ble->bar,classic->fm,cell->membrane/pulsar,wifi->additive32`;
tick logs include `engine=faust sr=... active=.. nativeNotes=.. bar=.. membrane=.. classic=..`
plus `pulsarPeak=.. pulsarActive=.. membranePeak=.. pulsarCfg=exc/q/noise/pw/lp`
(native readback of the last applied pulsar tone targets). Stop fades out 80 ms
then logs `SonNetFaust streamStopped voices=0` and `state=stopped activeVoices=0`,
and the background service/wakelock is released.

Sound-design iteration: edit a `faust/*.dsp`, regenerate the matching
`android/app/src/main/cpp/faust_gen/*.h` with `faust -lang cpp -cn <Class>`,
rebuild (`flutter build apk --debug`); runtime tweaks via
`FaustEngine.setSynthParam('brightness'|'classicLp'|'decayScale'|'trim.*'|'pulsarExciter'|'pulsarQ'|'pulsarNoiseMix'|'pulsarPulseWidth'|'pulsarOutLP', v)`.
Exact commands, event protocol, tuning loop and the on-device test gates are in
`faust/INTEGRATION.md`. Runtime treats the 4-source sliders and master Volume
as native gains (0% = silent, >100% boosts); density is a no-op.

## WiFi additive spectral chord

The WiFi backdrop is a **persistent partial pool** (mapper `partialPoolMax =
32`; Sound design **Max partials** choices 8 / 16 / 24 / 32, default 32) of
continuous pure-sine partials in the native `wifi_additive.dsp` voice - all
partials are **mono/centred** (no stereo or panning). Targets are computed by
`Mapper.partialTargets` from the strongest <= poolMax live APs by RSSI EMA and
pushed from `AppState`'s 1 Hz tick (`SoundEngine.updatePartials`, native
`nativeUpdateWifiPartials(32 freqs, 32 gains, smooth)`), logging `SonNetEngine
partials source=wifi ... slots=N targets=[#hash:freqHz:gain,...]` on material
changes and `partialsReadback ... freqs=[...] gains=[...]` after each push:

- **Frequency**: `bandOrChannel` is MHz -> `freqHz = MHz x 0.1` (literal RF
  scaled 1/10: 2412 MHz -> 241.2 Hz, 5180 -> 518 Hz, 6100 -> 610 Hz).
- **Collision harmonics + wrap + detune**: APs sharing the exact same MHz,
  ranked RSSI desc (rank i), get multipliers `(i % 4) + 1` (x1, x2, x3, x4,
  then wrap x1 again; clamped so the sounding frequency stays <= 1800 Hz
  before octave). The final sounding frequency (after wrap/clamp/octave) is
  counted; every extra occurrence k (0-based) of the same sounding frequency
  is detuned by `+k x 6 cents` (`partialDupDetuneCents = 6.0`) so duplicates
  never phase-lock; the spectrum label shows the detuned sounding frequency.
  High-base coincidences can occur when two different MHz bases land on the
  same sounding frequency; the duplicate counter keys on the final frequency
  so they are detuned too.
- **Gain**: `gain = clamp(10^((rssiEma + 90) / 40), 0.02 .. 1.0)`, then
  normalized by `trim / sqrt(partialCount)` (trim 0.25) so a busy environment
  sums without clipping before the master limiter; the **WiFi gain slider**
  multiplies every partial live (0% = silence, native `peak=0.000`); engine
  stop and WiFi toggle-off fade all partials out.
- **Smoothing**: the native `wifi_additive` DSP applies `smooth` (Sound
  design **Smooth tau**, 0.1-10 s, default 1.5 s) to gains/frequencies and cross-
  fades partial slots; `_partialSlots` keeps missing slots for **2 consecutive
  missing snapshots** (hysteresis) before removal.
- Partials are tracked **separately from the trigger-voice pools** (stats/log
  show `partialSlots=` and `partials=slots=.. voices=.. sumEff=.. wifiGain=..
  cap=32 peak=..`; native readback is 67 floats: 3 header + 32 freqs + 32
  gains). All tunables live in the "TUNABLE WIFI ADDITIVE PARTIAL PARAMETERS"
  block of `lib/core/mapper.dart`.
- Desktop proof (32-partial render, 4 s; render artifacts under `faust/out/`
  were removed from the repo as regenerable — see `faust/NOTES.md` section
  10.6 for the numbers): static32 smooth 0.2 s peak 0.3309, extreme32
  all-gains-1 phase-spread peak 0.3295 (< 0.9), no non-finite/clipping; MCP
  second opinion agreed (69 controls, peaks match desktop).
## Manual listen-test checklist (by ear)

Phone speaker or headphones on, media volume up, location/Bluetooth
permissions granted where needed. **There is no noise bed at all** — you should
hear pitches, plucks and pads only, never a constant hiss/wash. Pitch/volume
variety, timbre distinctness and pop-freedom can only be confirmed by ear
(counters prove the events fired, not what they sound like).

- [ ] **Audition timbres (Experiments / debug, collapsed at the bottom)** —
      expand **Experiments / debug**, press **Start engine**, then
      **Audition timbres**. The Faust audition plays bar 220 / 440 / 880 Hz,
      Classic FM 330 Hz (index-high), then membrane 98 / 196 Hz (~0.9 s apart;
      logs `SonNetEngine audition=ble|classic|cell pitchHz=.. velocity=0.9`).
      Requirements:
      - each note is clearly audible and the **pitches step audibly**
        (220 -> 440 -> 880 Hz, then 98 -> 196 Hz); the Classic 330 Hz FM bell
        should sound like a bright metallic bell;
      - **no pop/click** on the start or end of any note.
      The card names the current bus and pitch; logcat shows
      `SonNetEngine audition=<bus> pitchHz=<hz>`. Report which step fails.
- [ ] **WiFi additive partial chord** (WiFi ON, engine running): a sustained
      **chord of pure sine partials** (not pads, no noise) starts within a few
      seconds; each AP adds a partial whose pitch follows its band
      (2.4 GHz APs ≈ 240–248 Hz, 5 GHz ≈ 518–580 Hz, 6 GHz ≈ 595–710 Hz).
      - [ ] After each scan (~32 s) partials **swell/settle slowly** (~8 s),
            with no clicks or pops; repeated same-channel APs show up as
            harmonics (octave/fifth/octave+fifth above) rather than piling on
            one pitch. With only one AP per channel you just hear one partial
            per AP — that is expected.
      - [ ] Drag the **WiFi gain** slider: the whole partial chord scales
            smoothly; **0%** is silent; back up restores it. Toggle WiFi OFF:
            the chord fades out (~8 s). **Stop engine**: all partial voices
            disappear quickly and `activeVoices=0` / `partials slots=0`.
      - [ ] No stereo movement (all partials mono/centred) — by design.
- [ ] **Start engine** -> a two-tone startup chirp on the neutral sine voice:
      E5 then A5, each ~300 ms, 200 ms gap, loud (velocity 1.0), smooth attack
      (no pop), clean gap between notes, no click at the end.
- [ ] **Synthetic BLE** -> expand **Experiments / debug**, turn on
      "SYNTHETIC BLE (debug only)", then toggle **BLE** on -> repeating
      **pitched sine plucks** (musical notes, 220–1568
      Hz) at the read-only pulse rhythm (~90 BPM). The 4 fake devices have
      different RSSIs, so you should hear **pitch variety** (different notes)
      and **volume variety** (near/strong devices noticeably louder than
      far/weak ones), and **no pop** on pluck start/end. Not noise clicks.
      Status row shows `scanning`, 4 unique devices, nearest-device list.
- [ ] **WiFi** -> toggle WiFi on -> within a few seconds a **soft triangle
      pad** starts (220–520 Hz): clearly pitched, slow swell (attack up to
      ~0.9 s), longer than BLE plucks, overlapping/flowing; pitch drifts as
      AP RSSI/count changes. Clearly distinct from BLE sines and never
      static/noise. (Row shows AP count > 0; `throttled` between scans is
      normal.)
- [ ] **Classic BT / Cellular** (when devices/cells present) -> Classic = a
      shorter reedy **sawtooth** mid pluck (~196–392 Hz); Cell = a lower
      **square** pad (~196–262 Hz). They must be distinguishable from WiFi's
      triangle and from BLE's sine. Pads retrigger before fully decaying so
      they overlap and flow. In a quiet RF environment Classic can stay at
      0/silent — check the status row instead of expecting sound.
- [ ] **Loudness contrast**: a strong/near source (higher RSSI) is clearly
      **louder** than a weak/far one (roughly 10 dB+); quiet notes are still
      audible but noticeably quieter. There is no "everything at the same
      volume" effect.
- [ ] **No pops anywhere**: note starts/ends, pad retriggers, engine
      Start/Stop, and toggling sources off are all click-free (smooth fades).
- [ ] **No noise bed anywhere**: with all sources ON, the background between
      notes is silent (no wash/hiss). The started log line says `noiseBed=none`.
- [ ] **All source toggles OFF** -> plucks/pads stop; after the last note
      decays, complete silence (counters return to 0, pulse readout returns to
      `—`).
- [ ] **Stop engine** -> fades out smoothly (no pop/cut), startup chirp does
      not repeat, active voice count returns to 0.
- [ ] **Lock-screen check**: start engine with sources on, lock the phone for
      60 s -> audio continues (no gap/cut), unlock -> UI state intact. Stop
      engine -> the "son-net listening" notification disappears and no
      audio remains. WiFi may show `throttled` while locked (background
      quota); BLE keeps playing. See Background mode above and apply the
      OPPO/ColorOS settings if the app gets killed.
- [ ] **Manual ignore** (any source with devices listed in the status panel,
      or any row in the WIFI SPECTRUM panel for WiFi):
      tap a device/spectrum row -> `SonNetScan ignore source=.. id=#.. on` is
      logged, the source's `unique` count drops by one (and WiFi
      partials/density follow), and the row stays visible dimmed/struck-through
      with an `ignored` label. Tap it again -> `... off`, the row restores and
      tracks live events again (unique recovers on the next scan/ad).
      Session-only.
- [ ] **Own hotspot**: leave it un-ignored to hear its WiFi partial, or tap its
      WIFI SPECTRUM row (or WiFi top-N row when the panel is hidden) to ignore
      it (no automatic hotspot filter exists).
- [ ] **Volume slider** changes loudness only. There is no tempo control.
- [ ] **Per-source gain sliders** (BLE, WiFi, Classic, Cell; 0–150%, fresh-install
      defaults BLE 40% / WiFi 65% / Classic 30% / Cell 95%, next to master Volume in the Sound card): each slider scales that
      source's live triggers AND its audition bus tone (chirp/neutral tone is
      unaffected). 0% silences that source completely; 150% visibly boosts a
      quiet source (cell/classic pads) until the limiter guards peaks. Each
      change logs `SonNetEngine sourceGain=ble:..,wifi:..,classic:..,cell:..`
      and the value is shown as a % next to the slider. Persisted across
      launches (along with master Volume, theme, engine and Sound design).

Tunables are code constants, no UI sliders by design (no user tempo/controls):
- BLE pluck: pitch scale/octaves/RSSI window/velocity range+curve/activity
  floor in the "TUNABLE BLE PLUCK PARAMETERS" block of `lib/core/mapper.dart`.
- Pads: pitch scales, RSSI window, continuous detune semitones, count detune,
  pitch clamp, rate window/smoothing, attack/length mapping, per-source
  attack/length scales, retrigger overlap, velocity range/curve in the
  "TUNABLE PAD PARAMETERS" block of `lib/core/mapper.dart` (WiFi pad entries
  remain for reference but WiFi pads are skipped by default — see
  `MapperSettings.wifiPartials`).
- WiFi additive partials: pool size (`partialPoolMax = 32`), MHz→Hz scale,
  harmonic cap, freq cap, duplicate detune (`partialDupDetuneCents = 6.0`),
  RSSI/gain curve, sqrt normalization + trim, absent-snapshot hysteresis in
  the "TUNABLE WIFI ADDITIVE PARTIAL PARAMETERS" block of
  `lib/core/mapper.dart`; in-DSP crossfade/smooth and the voice pools live in
  `android/app/src/main/cpp/faust_engine.cpp`.
- Engine: native voice pools, trims (membrane default 1.6), cell pulsar
  strength/trim, audition sequence in `lib/engine/faust_engine.dart` and
  `android/app/src/main/cpp/faust_engine.cpp`.

## Real-BLE note

Real BLE scanning requires an advertiser nearby (a beacon, fitness band, or a
phone/peripheral in advertising/pairing mode). The BLE scanner lifecycle
(adapter state → continuous low-latency scan → result batching) has been
verified on device via status panel and `SonNetScan` lines, but a real
advertiser proving live BLE counters depends on one being in range — in a quiet
RF environment the scanner stays at `scanning` with 0 devices, which is
correct. Classic discovery only finds *discoverable* devices and runs in
~12 s cycles; cellular depends on SIM/network and cell info availability.

## Notes

- This is a personal sideloaded debug build (release APKs since 0.1 are
  signed with a private key held outside the repo; see LICENSE and
  THIRD_PARTY_NOTICES.md). `flutter_blue_plus` has a bespoke license (free
  for personal/nonprofit use; for-profit use requires a commercial license,
  and the package may send a build-time license ping — see
  THIRD_PARTY_NOTICES.md). Resolved in the 2026-12-29 pre-public security
  review: son-net is non-commercial, and the full FlutterBluePlus
  licence text is reproduced in THIRD_PARTY_NOTICES.md.
- WiFi scans are throttled by Android (4 per 2 min foreground); cellular and
  WiFi are intentionally slow backdrop layers, not rhythm sources.
- Single phone = RSSI only, no direction/bearing in Phase 1.
