Status: done
verify: exit 0

- Other checks: none. `verify` ran the full suite; its Smoke Test opens `AudioTest` twice.
- Files changed: 1 (`TestProject/source/AudioTest.cpp`); none outside **Read first** and **Callers**. The header did not need a change.
- Work beyond **Done when**: none.
- Deviations: none. No module card became untrue.

UI changes for the human to look at (nothing should look or sound different; not checked by the Smoke Test):

- `AudioTest`, window "Audio testing": SFX 1 to 3 and Music 1 to 3 each play their own sound. "Play not existing event" still aborts the app.
- Windows "SFX bus control", "Music bus control", "Master bus control": Pause, Resume, Stop and the "Volume" slider act only on the window's own bus (Master acts on everything), and the two texts follow.

## Open questions

None.
