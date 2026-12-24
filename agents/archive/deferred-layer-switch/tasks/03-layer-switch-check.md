# 03 · Check the order of layer switches in the Smoke Test

Session: deferred-layer-switch · Effort: medium · Blocked by: 02

## Why

The tour of the Smoke Test makes only plain switches: one request per frame, always from `onUpdate`. The rules for several requests in one frame, for requests during a switch and for a request when the window closes need a layer that makes such requests and notices every call it gets.

## Read first

- `TestProject/source/DemoUtilities.cpp` lines 10-43 (edit): `LAYER_NAMES`, `advanceSmokeTest`
- `TestProject/source/Menu.cpp` lines 1-30 (edit): `Menu::Menu`, where layers are registered
- `TestProject/include/AnimationTest.hpp` lines 1-20 (read): the shape of a layer class
- `OrcEngine/source/Orc/Engine/GameLayerManager.cpp` lines 1-80 (read): `requestActiveLayer`, `applyRequestedLayer`, `clear`
- `OrcEngine/source/Orc/Graphics/Window.cpp` lines 44-57 (read): `close` calls `Engine::onEvent` at once
- `scripts/smoke.py` lines 14-20 (edit): `EXPECTED`
- `agents/docs/test-project.md` lines 7-41 (edit): key types, coverage, "Adding a layer", "Smoke test"

## Callers

Nothing is removed or renamed.

## Change

New `TestProject/include/LayerSwitchCheck.hpp` and `TestProject/source/LayerSwitchCheck.cpp` (found by the glob in `CMakeLists.txt`):

- `class LayerSwitchCheck : public orc::GameLayer`, constructor `LayerSwitchCheck(orc::LayerContext& layerContext, std::string_view name)`. A comment says that it runs only in the Smoke Test and is registered three times.
- It overrides `onAttach`, `onDetach`, `onUpdate`, `onRender`, `onGuiRender` and `onEvent`. Each only calls the private `void record(std::string_view hook)`; `onEvent` does so only for `orc::Event::WindowClosed`, because a resize can come at any time. It draws nothing and does not call `demo::handleLayerNavigation`.
- The steps are one constant table in the anonymous namespace of the `.cpp` file. A step has the layer, the hook, an optional layer to request and an optional flag to close the window. The index of the next step is shared by the three instances.
- `record` does this, in this order:
  1. `ORC_FATAL_CHECK` that a step is left, and that its layer and hook are this call. The message names the number of the step, the call and the expected call.
  2. Go to the next step. This must come before the actions, because `close` calls `onEvent` at once.
  3. Request the layer of the step with `requestActiveLayer`, if it has one. Close the window, if the step says so.
  4. After the last step, log `Smoke test: layer switches in order`.

The table, with A, B, C for `LayerSwitchA`, `LayerSwitchB`, `LayerSwitchC`:

| # | Call | Action |
|---|---|---|
| 1 | A onAttach | |
| 2 | A onUpdate | request B |
| 3 | A onRender | |
| 4 | A onGuiRender | request C |
| 5 | A onDetach | |
| 6 | C onAttach | |
| 7 | C onUpdate | request B |
| 8 | C onRender | |
| 9 | C onGuiRender | request C |
| 10 | C onUpdate | request B |
| 11 | C onRender | |
| 12 | C onGuiRender | |
| 13 | C onDetach | |
| 14 | B onAttach | request C |
| 15 | B onUpdate | |
| 16 | B onRender | |
| 17 | B onGuiRender | |
| 18 | B onDetach | request B |
| 19 | C onAttach | |
| 20 | C onUpdate | |
| 21 | C onRender | |
| 22 | C onGuiRender | |
| 23 | C onDetach | |
| 24 | B onAttach | |
| 25 | B onUpdate | request A |
| 26 | B onRender | |
| 27 | B onGuiRender | close the window |
| 28 | B onEvent (WindowClosed) | |
| 29 | B onDetach | |

`TestProject/source/Menu.cpp`: in the `isSmokeTest()` block of the constructor, register the three instances under the names `LayerSwitchA`, `LayerSwitchB` and `LayerSwitchC`.

`TestProject/source/DemoUtilities.cpp`, `advanceSmokeTest`: at the end of the tour keep the log line "Smoke test: every layer opened {} times", but request `LayerSwitchA` instead of closing the window. Update the comment above the function. `LAYER_NAMES` stays as it is, so the three layers get no menu button and no visit in the tour.

`scripts/smoke.py`: add to `EXPECTED`:

- `Requested switch to already active game layer 'LayerSwitchC'.`
- `Smoke test: layer switches in order`

`agents/docs/test-project.md`:

- Key types: `LayerSwitchCheck`, what it checks, and that its table of steps is the place for a new case.
- "Not covered": `onEvent` is now covered for closing the window, not for a resize.
- "Adding a layer": a layer only for the Smoke Test is registered in the `isSmokeTest()` block of `Menu` and stays out of `LAYER_NAMES` and the ring.
- "Smoke test": `handleLayerNavigation` opens every layer in `LAYER_NAMES` twice and then requests `LayerSwitchA`; `LayerSwitchCheck` closes the window at its last frame. The rule "every layer must call it in `onUpdate`" holds for the layers in `LAYER_NAMES`.

## Tests

The table is the test; `record` is its shared helper (new, signature above). The runner is `scripts/smoke.py`. In the `.cpp` file, a comment above each group of steps names its example:

- **Two requests in one frame, the last wins** (steps 2-6): A is active; B, then C are requested in one frame, first in `onUpdate`, then in `onGuiRender`, as a key and a menu button do. C is attached next, B never is.
- **Back to the active layer in one frame** (steps 7-10): C is active; B, then C are requested in one frame. C stays active, without `onDetach` or `onAttach`; the warning is logged (first new line in `EXPECTED`).
- **A request in `onAttach`** (steps 13-19): B requests C in its `onAttach`. B gets one full frame (`onUpdate`, `onRender`, `onGuiRender`), then C is attached. B is attached once.
- **A layer requests itself in its own `onDetach`** (steps 18-24): B requests itself during the switch to C. C gets one full frame, then B is attached again.
- **A request in the frame in which the window closes** (steps 25-29): A is requested, then the window closes. The event goes to B, which is still active; A is never attached; B is detached once, by `GameLayerManager::clear`; the shutdown is clean (the present line "Scripting: shutdown verified" and exit code 0).

Any call that is missing, too much or in the wrong place ends the run with a `[FATAL]` line, or the last log line is missing.

## Done when

- `verify` passes, and the log has both new lines.
- After that run, a search for `[WARNING]` in `build/windows-debug/logs/TestProject.log` finds exactly one line, the one that names `LayerSwitchC` (steps 7-10). A second one would mean that several requests in one frame (steps 2-4) log a warning, which `spec.md` rules out. The report quotes the result.
- To see the check fail once: change one expected step, run `build` and `test`, see the `[FATAL]` line with the number of the step, and change it back. The report quotes the line.
- `LayerSwitchCheck` is registered only in a smoke run.

## Test filter

None: the test step takes no filter. Run the full `verify`.

## Out of scope

- Any change in `OrcEngine/`. The engine part is task 02.
- `SmokeTestScript.cs`: task 02.
- The rest of `advanceSmokeTest`: its number of frames and rounds. `SmokeTestScript` relies on 5 frames per visit.

## Stop if

- A step fails and the table matches `spec.md`: the engine code of task 02 is then wrong. Report the step; do not change the table to fit.
- The demo needs more than the 30 seconds of `scripts/smoke.py`.
