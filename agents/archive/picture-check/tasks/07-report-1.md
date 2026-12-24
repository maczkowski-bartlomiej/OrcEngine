Status: done
verify: exit 0

- `docs`: exit 0. `FIXED_MOUSE_POINT` is no longer found in `TestProject/`.
- Proven by hand, then reverted: with an extra line in `EXPECTED`, `scripts/smoke.py` printed `error: the log misses "PROOF: ..."` first and the six comparison lines (`note: ... not approved yet`) after it, exit 1 (order read in `agents/scratch/logs/test.log`). Not tried with a real crash.
- Files changed: 12. Not named in the task: `TestProject/include/DemoUtilities.hpp` (declares the new helper) and `agents/docs/input.md`.
- Left on purpose, no code changed: `review-spec.md` finding 1 (`compare [preset]` and the `[preset]` argument of `approve`) and finding 2 (a request with an empty callback is fatal).
- Beyond **Done when**: nothing.
- Deviations:
  - The mouse point moved into `demo::fixMousePoint`, called by `advanceSmokeTest` and `LayerSwitchCheck::onUpdate`, so that the point is written once in C++. No check covers it in the `LayerSwitchCheck` frames.
  - `agents/docs/input.md` said "in every frame of a Test Layer"; corrected.
  - `agents/docs/test-project.md` is at 4089 of 4096 bytes after tightening.
- UI changes: none.

## Open questions

- Backlog: `scripts/ai/ailib/steps.py:176-178` prints the `notes` lines before the errors of a failed step. The output of `ai.py test` and `verify` therefore shows the "not approved yet" lines above the real problem, although `scripts/smoke.py` prints them after it. Not changed: `ai.py` is outside this task.
- `scripts/pictures.py:74`: when the smoke script kills the demo at the timeout while it saves a picture, a half-written PNG could make `compare` end with a traceback after the other problems. Seen by reading, not tried; the run fails either way.
