# Faust Android integration — handoff stub (dispatch stood down)

- Status: this dispatch was stood down before any integration code was written; no files were created,
  edited, or deleted, and no builds/installs were run. Integration routes to the Faust lineage agent.
- **Superseded**: route-i integration landed afterwards — see `faust/INTEGRATION.md` (built only,
  on-device gates pending the phone being reattached at that time).
- Context read only: PLAN.md, AGENTS.md, LEARNINGS.md (through self-filter entry), faust/NOTES.md
  §§1–7 (+ §8 file list), lib/core/sound_engine.dart, lib/engine/soloud_engine.dart, lib/app_state.dart.
- Environment facts observed (read-only, at dispatch start): `adb devices` shows phone `<device-serial>` attached;
  NDK 28.2.13676358 and CMake 3.22.1 are present in `<home>\SDK\Android\Sdk`;
  Oboe source tree (Apache-2.0) exists at `%LOCALAPPDATA%\Programs\faust\share\faust\android\app\oboe`
  (include/, src/, CMakeLists.txt, LICENSE/NOTICE).
- Not yet checked: faust/NOTES.md §8 may later receive v3 cell defaults; no faust/*.dsp or NOTES.md edits by
  this dispatch.
