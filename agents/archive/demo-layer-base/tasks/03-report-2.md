Status: done
verify: exit 0

- Attempt 1 left the tree complete; the wrong name of its negative check was already undone. All changes were checked against the task, and all runs were repeated.
- `Smoke Test`: passes, exit 0, so every visit to `Menu` had 5 updates.
- `tour in LAYER_NAMES order`: the log has Menu, then twice AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest, each with a ".".
- `ring wraps around`: `capture_layers.py after` exit 0; the Right and Left walks are exactly the two lists in the task.
- `missing name is fatal`: `build` exit 0, `test` exit 1 with `[FATAL] Layer AudioTestX is missing from LAYER_NAMES.` Undone before the final `verify`.
- docs: exit 0. The searches in **Done when** give the expected results; `LayerSwitchCheck` and `scripts/smoke.py` are unchanged.
- Files changed: 26 (23 in `TestProject`, 2 of them new; 3 cards); none outside **Read first**, **Callers** and **Change**.
- Work beyond **Done when**: none.
- Deviations: the loop variable in the smoke block of `Menu.cpp` is now `checkName`, because the constructor has a parameter `name`. The behaviour is the same.
- UI changes to look at: `InputTest` now comes before `Menu` in the navigation menu; Left/Right follows the button order and includes ScriptTest. The pictures are in `agents/scratch/demo-layer-base/after`. Only CameraTest was compared by eye with `base`: just the button order differs. All nine files differ from `base`, as expected from the menu; the other eight were not looked at.

## Open questions

None.
