# son-net — Phase 1 Plan (up to first prototype)

Single-user Android prototype: listen to nearby radio signals as live generative sound.
Stack: **Flutter + Kotlin platform channels + flutter_soloud**.
Built and maintained by DeepSeek Flash subagents, one task at a time (see §6).

## 1. Goal of Phase 1

A sideloaded debug APK on the developer's own phone that:

- Scans **BLE, WiFi, Bluetooth Classic, cellular** — each independently toggleable in the UI.
- **BLE advertisements drive the rhythm** (fast events: ad rate → trigger density on a pulse grid derived from the aggregate ad rate itself — never user-set; there is no user tempo control anywhere in the app).
- **WiFi + cellular form a slow evolving backdrop** (AP count/band mix → pad/filter drift; cell radio type → sub layer). They update on Android's throttled cadence, which suits a backdrop.
- Sound is simple by design in Phase 1: a few timbres (one per source type), density/swarm layering, master volume (level only; no tempo control). All rhythmic
elements come from scan results / BLE ad rates and the mapper's sound choices.
Per-device "what plays what" configurability is Future Work (§8).
- Plays live through phone speaker/headphones. No recording/export in Phase 1.

## 2. Architecture

```
Scanner (per source, toggleable)
  BLE      flutter_blue_plus          → ad events, RSSI, manufacturer/service data
  WiFi     wifi_scan                  → AP list snapshots (throttled by Android)
  Classic  Kotlin channel (own code)  → ACTION_FOUND discoveries, 12s cycles
  Cellular Kotlin channel (own code)  → TelephonyManager cell info / signal levels
        │
        ▼
SignalEvent (unified)
  { source: ble|wifi|classic|cell, idHash, rssi, band/channel,
    deviceClass/manufacturer?, timestamp }
        │  (EventChannel, batched/throttled — never raw per-packet spam to Dart)
        ▼
Aggregator (Dart)
  per-device tracker: lastSeen, RSSI EMA, rate EMA (events/sec), expiry
  per-source density: live device count
        │
        ▼
Mapper (Dart, rules as data — editable classes, not magic numbers scattered)
  BLE rate → rhythm density; BLE RSSI → pitch/velocity; source → timbre bus
  WiFi count/band → backdrop pad chord + filter drift (slow, smoothed)
  Cellular RAT/signal → sub-bass layer (slow)
        │
        ▼
SoundEngine (abstract interface)  ←── Phase 2+ may swap implementation
  └─ SoLoudEngine (flutter_soloud): voice cap, quantized scheduling,
     oscillator/noise voices, per-bus filters, master gain
        │
        ▼
UI (Flutter): source toggle switches, volume slider (level only, no tempo control),
  per-source status panel (state / events-per-sec / unique count / last-seen age),
  live device/event count, engine start/stop
```

Key principle: **scanners, aggregator, mapper, engine are separable.** Nothing in a
scanner knows about audio; nothing in the engine knows about radios. The mapper is
the only place that decides what plays what.

## 3. Hard platform constraints (do not rediscover these — they are in LEARNINGS.md)

- WiFi `startScan()` throttled to **4 scans / 2 min foreground**; also listen to
  `SCAN_RESULTS_AVAILABLE_ACTION` passively. Developer option "Wi-Fi scan throttling"
  can be switched off on the dev phone — note it in the UI/README, don't rely on it.
- WiFi results need location-class permission: `NEARBY_WIFI_DEVICES` with
  `usesPermissionFlags="neverForLocation"` on API 33+, `ACCESS_FINE_LOCATION`
  (maxSdk 32) below that. Location services must be ON for scan results.
- BLE/Classic need `BLUETOOTH_SCAN`/`BLUETOOTH_CONNECT` on API 31+ (nearby-devices
  group); Classic discovery is a heavyweight ~12s cycle and only finds discoverable
  devices — it is a sparse texture, not a rhythm source.
- Cellular via `TelephonyManager.getAllCellInfo()` needs location permission and
  updates infrequently; treat as backdrop data, handle empty/restricted results gracefully.
- A single phone gets **RSSI only, no bearing**. No direction/pan-from-position in
  Phase 1 (see Future Work).
- `flutter_blue_plus` has a bespoke license (free for personal/nonprofit use).
  Fine for this single-user prototype; revisit before any public release.

## 4. Tasks (in order; each is one subagent dispatch)

### T0 — Scaffold + shell (no radios yet)
- `flutter create` in project root; app name `son-net`.
- Android manifest: permissions above (with `neverForLocation`), minSdk 26, target latest.
- UI shell: four source toggle switches (all off initially), volume slider (level
  only — **no tempo slider or any user tempo control**; a read-only derived-pulse
  readout is acceptable later, a control is not), big Start/Stop engine button.
- **Per-source status panel from day one** (this is the agents' proof surface, §5):
  one row per source showing state (off / no-permission / radio-off / scanning /
  throttled), events/sec, unique device count, last-seen age. Values are 0/— until
  that source's task lands, but the widgets and their data plumbing must exist in T0.
- Tagged log lines (`SonNetScan`, `SonNetEngine`) at ~1/sec max, including the
  per-source counters — so agents can verify behaviour from logcat without ears.
- `SoundEngine` abstract class + SoLoud implementation that plays a test tone on
  Start (proves audio path end-to-end on device).
- Acceptance: `flutter analyze` clean, debug APK builds and installs, Start button beeps,
  status panel shows all four sources as off/no-permission correctly.

### T1 — BLE scanner → events → rhythm
- Wire `flutter_blue_plus` continuous scan (with scan filters to limit channel spam
  if needed); convert results to `SignalEvent`s; batch to Dart at ~10–20 Hz max.
- Aggregator per-device rate EMA; mapper: each device's rate modulates trigger
  probability/volume on a pulse grid derived from the aggregate BLE ad rate EMA
  (internal to Aggregator/Mapper, never user-set); RSSI → pitch (quantized to a
  scale) + velocity.
- **Debug-only synthetic injector**: a hidden/debug toggle that emits fake BLE
  `SignalEvent`s (random-walk RSSI, configurable rate) so the pipeline can be
  verified with no radios at all. Must be clearly labeled synthetic in logs/UI.
  This proves aggregator→mapper→engine only — never claim it proves the radio path.
- Acceptance: with the real phone present, logcat shows `SonNetScan` BLE lines with
  events/sec > 0 and unique count > 0 from a real nearby advertiser, status panel
  agrees, and toggling BLE off returns counters to 0. Synthetic mode additionally
  verified via logcat counters (engine trigger count rising).

### T2 — Timbre separation + density/swarm
- One timbre/bus per source (BLE first; others get placeholder bus): waveform type,
  filter cutoff, envelope differ per bus.
- Density layer: total live-device count → noise/swarm bed level + rhythmic subdivision.
- Voice cap + voice stealing in SoLoudEngine so a device-crowded room can't clip/explode CPU.
- Acceptance: master limiter behavior sane at a busy location; no crackling with 30+ devices;
  logcat engine line shows active voice count staying under the cap.

### T3 — WiFi backdrop
- `wifi_scan` plugin: periodic requested scans respecting throttle (check
  `canStartScan`, back off on `notAvailable`), plus passive result listener.
- Mapper: AP count → pad chord root/density; band mix (2.4/5/6 GHz proportions) →
  filter brightness / octave; changes smoothed over ≥10 s (it's a backdrop, not events).
- Acceptance: WiFi toggle on → logcat/UI show AP count > 0 including the user's own
  hotspot/router SSID (hashed in logs), band mix updating, throttled state surfaced
  in the status panel instead of errors; no scan-throttle exception spam.

### T4 — Kotlin channel: Classic Bluetooth + cellular
- Small EventChannel in Kotlin: Classic `startDiscovery()` receiver
  (`ACTION_FOUND`, RSSI + device class → timbre hint), restarted per cycle;
  cellular listener (`TelephonyDisplayInfo`/`getAllCellInfo` + signal strength levels).
- Same unified `SignalEvent` shape. Classic discoveries = sparse plucks on their own
  bus; cellular = slow sub layer (RAT → base note, signal level → level).
- Acceptance: both toggles produce `SonNetScan` counter movement on the real phone
  (Classic may legitimately stay at 0 in a quiet RF environment — agent reports the
  discovery-cycle state lines as proof the scanner ran); airplane-mode/no-permission
  states degrade to silence + a status line, never crashes.

### T5 — Prototype polish (still Phase 1)
- Top-N nearest device list per source (expands the T0 status panel) so the user can
  see *why* it's playing what it plays.
- Graceful permission-denied / radio-off states per source (status text, not crashes).
- README in repo: build command, install command, dev-phone settings (WiFi throttle
  developer option, location on), permission explanations, and the manual test
  checklist (§5) for the user to tick off by ear.
- Acceptance: full manual checklist (§5) passes on a real phone; APK sideloaded.

## 5. Verification — manual by design (single-user app)

**Do not write test suites.** No unit/widget/integration test files beyond what
`flutter create` generates by default (delete the default widget test if it gets in
the way). DeepSeek subagents over-test; this project explicitly forbids it.

Every task ends with exactly these gates:

1. `flutter analyze` — clean.
2. `flutter build apk --debug` — succeeds.
3. Install + run on the real phone (adb path in LEARNINGS.md; the user plugs the
   phone in for dispatches that need hardware verification — see §6 step 0).
4. The task's Acceptance line, checked via the proof surface below.
5. Logcat skim for `SonNetScan`/`SonNetEngine` — no exception spam.

Only exception: pure-Dart aggregator/mapper math may get *one* tiny throwaway
script run manually if a formula is being tuned — not a maintained test file.

### Proof a scanner works (agents have no ears)

Agents never claim a scanner or the audio "works" from listening. Proof is:

- **Status panel counters** moving (events/sec, unique count, last-seen age, state),
  read on-device and/or via a pulled screenshot.
- **Tagged logcat lines** (`adb logcat`, grep `SonNetScan`): non-zero counters from a
  *real* stimulus — the user's own hotspot SSID for WiFi, a nearby advertiser for BLE,
  discovery-cycle state lines for Classic. For WiFi, use the phone's own hotspot as
  the known source so the agent doesn't depend on the building's RF environment.
- **Engine counters** in `SonNetEngine` lines (triggers/sec, active voices) proving
  the mapper/engine reacted — for the synthetic injector and for real events alike.
- **Honest fallback**: if no device is attached (`adb devices` empty), the agent
  reports "built, unverified on hardware," records the blocker in LEARNINGS.md, and
  stops. An emulator run proves launch only; its radios are simulated and prove
  nothing about scanning. The user then runs the T5 manual checklist by ear.

## 6. Subagent operating protocol (DeepSeek Flash)

Dispatch in parallel batches wherever file boundaries allow (user directive;
T0 must freeze the core contracts first so parallel agents never edit the same file):

- **Batch 0:** T0 alone — scaffold + frozen `SignalEvent` / `SoundEngine` /
  Aggregator / Mapper interfaces in `lib/core/`, per-source stubs in
  `lib/scanners/`. Everything else depends on these, so this one stays sequential.
- **Batch 1 (parallel):** T1 (BLE + synthetic injector), T3 (WiFi), T4 (Classic +
  cellular Kotlin channel) run concurrently against the frozen contracts. Each owns
  only its own scanner file(s); none may edit `lib/core/` — interface problems are
  reported back, not silently changed. One short integration dispatch afterwards
  wires the three into Aggregator/Mapper/UI and runs the full §5 gates.
- **Batch 2:** T2 (timbre buses + density + voice cap) — needs T1's engine path;
  sequential by nature, but WiFi/Classic/cellular bus placeholders from Batch 1
  plug straight in.
- **Batch 3:** T5 polish/acceptance, sequential, last.

Every dispatch prompt must include:

0. **Device check first**: run `adb devices` (full path in LEARNINGS.md). If a
   phone is attached, hardware gates (§5) apply. If not, do the build/logic work,
   try the synthetic injector path, and report the rest as unverified-on-hardware
   (the user plugs the phone in on request).
1. "Read `PLAN.md` task Tn and `LEARNINGS.md` **before** writing any code. If
   LEARNINGS.md already answers a problem you're about to hit, use it — do not
   re-research from scratch."
2. Scope lock: implement only that task; no refactors of earlier tasks, no extra
   features, no test files (§5).
3. On finishing: run the §5 gates that apply, report results **with the logcat /
   counter evidence**, and **append/update LEARNINGS.md** with anything reusable
   (see `AGENTS.md` for the entry format — repeat offenders get updated, not duplicated).
4. Token economy: prefer editing existing files over creating new ones; batch
   shell commands; don't paste large file dumps back in the report — summarize diffs.
   If stuck >2 attempts on the same error, stop and write the blocker into
   LEARNINGS.md instead of burning tokens on retries.

Reference apps to *read for patterns only* (do not fork — GPL): `Pappet/Isochron`
(Kotlin all-in-one scanner), `fareza777/signalscope-android` (cellular handling),
`CIS-C0/RFSentinel` (BLE/WiFi scanning notes/limits).

## 6b. Phase 1.5 — Background / lockscreen running + WiFi throttle handling

Alpha-tested in a signal-heavy environment; prototype approved. Remaining
Phase-1 issues, in order:

1. **Keep running with screen locked.** Add a Kotlin foreground service
   (`SonNetService`, type mediaPlayback, ongoing notification, partial wake lock)
   started/stopped in lockstep with the Dart engine. No architecture change:
   scanners/engine stay in the Flutter process; the service only keeps the
   process alive and CPU awake. Must declare Android 14+ FGS permissions/types
   (`FOREGROUND_SERVICE`, `FOREGROUND_SERVICE_MEDIA_PLAYBACK`,
   `foregroundServiceType`), request `POST_NOTIFICATIONS` (API 33+), and document
   the OEM battery settings (on the OPPO test phone: Battery = Unrestricted +
   allow background activity/autolaunch) needed for ColorOS not to kill it.
   Acceptance: lock screen for 60 s with sources + engine on → `SonNetScan`/
   `SonNetEngine` log lines keep advancing; unlock → UI state intact; Stop
   releases service + wake lock.
2. **WiFi throttling — mitigate, don't fight.** No public bypass exists (only
   system/privileged apps are exempt). Mitigation stack, already mostly in place:
   (a) respect the quota by design — request scans no oftener than ~32 s
   (4 per 2 min foreground cap) with local rolling-window guard + backoff;
   (b) passive listening via `SCAN_RESULTS_AVAILABLE`/plugin stream costs zero
   quota and picks up system/other-app scans — in busy RF areas this alone often
   keeps the backdrop fresh; (c) surface `throttled` in the status panel instead
   of erroring (done); (d) on the dev phone, Developer Options → "Wi-Fi scan
   throttling" OFF removes the foreground cap for testing. In background, quota
   tightens to 1 scan/30 min for background apps combined, so the passive path
   is primary there and WiFi simply becomes a very slow backdrop — acceptable
   by design (BLE carries the foreground rhythm).

## 7. Out of scope for Phase 1

Recording/export, background service, direction/panning by position, per-device
melodies, mapping UI, presets, iOS, app-store release, analytics/accounts (none, ever).

## 8. Future Work (notes, deliberately not designed yet)

- **Direction via multi-sensor fusion**: single-phone RSSI has no bearing. Possible
  paths: several phones/sensors at known positions feeding one engine → RSSI-discrepancy
  triangulation heating a stereo/spatial field; or walking-SLAM style estimation.
  Needs its own research spike before any code.
- **Per-signal instrument control ("what is played by what")**: mapping matrix in the
  UI — source × device class/manufacturer → instrument, with per-field routings
  (RSSI→pitch, rate→derived pulse/density, band→filter…). Mapper rules already exist as data (§2)
  precisely so this becomes config, not surgery. Includes the pad tunables (pitch↔RSSI
  scale, attack/decay↔scan-rate coefficients, pad durations/velocities), currently
  grouped constants in `mapper.dart` to be tuned once the system is running by ear.
  (Noise-wash density bed was removed by user direction during audibility fixes —
  pads carry the backdrop instead. Density is still computed/logged for future use.)
- **Sound engine upgrades**: swap `SoundEngine` implementation — Csound 7 (official
  Android SDK; `csounddart` plugin is rough) or libpd via own Kotlin channel, or
  bespoke FAUST DSP compiled to native. Decide only when SoLoud timbres are outgrown.
- **Stable per-device sonic identity**: consistent motif per (hashed) device so
  individuals are recognisable over time — watch BLE MAC randomization.
- **Session capture**: record events (and/or rendered audio) to a file for offline
  replay/composition; reuse signal log format from T5 debug list.
- **Background listening**: foreground service + battery-aware scan duty cycling;
  Android 12+ restrictions apply.
- **License pass** before sharing the APK/repo publicly (`flutter_blue_plus` terms).
