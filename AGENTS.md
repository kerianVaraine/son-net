# AGENTS.md — instructions for coding subagents (DeepSeek Flash) in this repo

- Read `PLAN.md` (your task Tn) and `LEARNINGS.md` **before** writing code.
  Do not re-research anything already answered in LEARNINGS.md.
  NOTE: `LEARNINGS.md` is **local-only by design** (gitignored, removed from
  the public repo in the 2026-12-29 security scrub). On a fresh clone it will
  be absent — that is expected, not an error: proceed from `PLAN.md` +
  `README-SLOPBOTS.md` and create the file locally when the notes protocol
  (below) requires an entry.
- Step 0 of every dispatch: run `adb devices` (full path in LEARNINGS.md; if
  LEARNINGS.md is absent, ask / use `adb` from PATH or the Android SDK
  platform-tools). The user can plug in a real Android phone for hardware
  verification on request.
- Implement only your assigned task. No side refactors, no extra features.
- **README.md is human-authored — DO NOT EDIT IT, ever.** It is the public
  front page of the repo. All agent documentation changes go in
  `README-SLOPBOTS.md` only. (Added 2026-12-29 by owner directive.)
- **Tests: none.** Single-user app. Do not create test files. Verification is
  exactly: `flutter analyze` + `flutter build apk --debug` + install/run on the
  real phone + the task's acceptance check (PLAN.md §5).
- **Proof, not ears:** you cannot hear the app, so scanner/audio success is proven
  only by the status-panel counters and tagged `SonNetScan`/`SonNetEngine` logcat
  lines from a real stimulus (PLAN.md §5). Synthetic-injector counters prove the
  pipeline only. With no device attached, report "built, unverified on hardware"
  and log the blocker — never claim on-device success without that evidence.
- **Notes protocol (mandatory):** before finishing, append/update `LEARNINGS.md`
  with every reusable discovery (command that works, gotcha, workaround) using
  its entry format. Update existing entries rather than duplicating. If stuck
  after 2 failed attempts at the same error, record the blocker there and stop —
  do not keep retrying and burning tokens.
- Token economy: edit existing files instead of creating new ones; batch shell
  commands; keep reports short (what changed, gate results + logcat evidence, learnings added).
- Keys/paths that work on this machine are in LEARNINGS.md — use them verbatim.
