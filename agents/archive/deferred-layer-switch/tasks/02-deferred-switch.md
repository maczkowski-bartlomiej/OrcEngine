# 02 · Apply a layer switch at the start of the next frame

Session: deferred-layer-switch · Effort: medium · Blocked by: 01

## Why

`setActiveLayer` switches at once, so after a switch in `onUpdate` the Scripts of the old Game Layer get `OnUpdate` and `OnRender` after `OnDetach`. Now a request is only recorded, and `Engine::run` applies it at the start of the next frame. The new name says so: `getActiveLayer` still returns another layer until then.

## Read first

- `OrcEngine/include/Orc/Engine/GameLayerManager.hpp` lines 1-32 (edit): `GameLayerManager`
- `OrcEngine/source/Orc/Engine/GameLayerManager.cpp` lines 1-61 (edit): `setActiveLayer`, `clear`
- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 102-130 (edit): `run`
- `TestProject/source/DemoUtilities.cpp` lines 14-94 (edit): four calls to rename
- `TestProject/source/main.cpp` lines 24-30 (edit): one call to rename
- `TestProject/TestProject.Scripts/SmokeTestScript.cs` lines 1-133 (edit): `OnAttach`, `OnUpdate`, `OnRender`, `Check`
- `agents/docs/engine.md` lines 21-39 (edit): "Frame", the `Ref` rule, "Switching layers"
- `agents/docs/architecture.md` lines 22-23 (edit): "Frame"
- `agents/docs/test-project.md` lines 37-41 (edit): "Smoke test"

## Callers

`setActiveLayer` is renamed. All its callers:

- `TestProject/source/main.cpp` (29): `onEngineStart`
- `TestProject/source/DemoUtilities.cpp` (29): `advanceSmokeTest`; (53): `renderNavigationMenu`; (88, 92): `handleLayerNavigation`

No C# code and no other engine code calls it.

## Change

`GameLayerManager.hpp` and `GameLayerManager.cpp`:

- Rename `setActiveLayer` to `void requestActiveLayer(std::string_view name)`. It keeps the two fatal checks with their messages (empty name, unknown name) and then only stores the name. A later request overwrites an earlier one, without a warning.
- New private member `std::string m_requestedLayer;`. Empty means that nothing is requested.
- New private function `void applyRequestedLayer()`:
  1. Return when nothing is requested.
  2. Move the name into a local and leave the member empty, before any hook runs (`std::exchange`, header `<utility>`). A request that a hook makes during the switch is then kept for the next frame.
  3. Look the layer up in `m_layers`. When it is `m_activeLayer`, log the present warning ("Requested switch to already active game layer '{}'.") and return.
  4. Otherwise the present order: old `detachScripts`, old `onDetach`, set `m_activeLayer`, `syncCameraWithWindow`, `onAttach`, `attachScripts`.
- `clear` also empties `m_requestedLayer`, after the detach calls, because `onDetach` can request a layer.

`Engine.cpp`, `run`:

- Call `m_gameLayerManager->applyRequestedLayer()` as the first statement in the loop, before `clock.restart()`. Add a short comment with the reason: the time of `onAttach` then counts into the new layer's first `onUpdate`.
- The active layer can no longer change during a frame, so hold it as `const Ref<GameLayer>&` instead of a copy.

`DemoUtilities.cpp`, `main.cpp`: rename the calls, nothing else. Task 03 changes the end of `advanceSmokeTest`.

`SmokeTestScript.cs`: see Tests.

Cards:

- `agents/docs/engine.md`, "Frame": the frame starts with the requested layer switch, then the clock, then clear and the rest as now.
- `agents/docs/engine.md`, the rule "`run` holds a `Ref` ...": remove it.
- `agents/docs/engine.md`, "Switching layers": replace the rule "Never switch inside ..." with these facts:
  - `requestActiveLayer` only records the name, and `run` applies it at the start of the next frame, so no layer or Script runs after its detach. It is not called `set...` because `getActiveLayer` returns the old, still attached layer until then; that layer also gets the events.
  - The last request wins. One made during a switch waits for the next frame, so two layers that redirect to each other cannot hang the loop.
  - A request for the active layer is found when it is applied and only logs a warning. A request that is open at shutdown is dropped.
  - The switch comes before the clock is read: `onAttach` time is part of the first `deltaTime`.
- `agents/docs/architecture.md`, "Frame": add the requested layer switch as the first step.
- `agents/docs/test-project.md`, "Smoke test": `SmokeTestScript` also checks that it is called only while attached, and that each visit to `Menu` has 5 updates and renders (the same number as `FRAMES_PER_LAYER` in `TestProject/source/DemoUtilities.cpp`).

## Tests

All in `TestProject/TestProject.Scripts/SmokeTestScript.cs`, with the existing helper `private static void Check(bool condition, string message)`, which throws and so ends the run. There is no unit test project; `scripts/smoke.py` is the runner.

Work in this order, so that the first check is seen to fail on the old code:

1. **Calls only while attached** ("`SmokeTestScript` never gets `OnUpdate`, `OnRender` or `OnDetach` while detached, and never `OnAttach` while attached"): a field `m_isAttached`. `OnAttach` checks that it is false and sets it; `OnUpdate` and `OnRender` check that it is true; a new `OnDetach` override checks that it is true and clears it. The checks come first in each method.
2. Run `build` and `test` before you touch the engine. The run must fail with a `[FATAL]` line from the check in `OnUpdate`: `Menu` requests `AnimationTest` in its fifth `onUpdate`, and the old code then still calls `updateScripts`. It can take 30 seconds, when a debug dialog waits. Put the line in the report.
3. Change the engine; the same check passes.
4. **The frame of the request is finished** ("`Menu` requests `AnimationTest` in `onUpdate`: `SmokeTestScript` still gets `OnUpdate` and `OnRender` in that frame, then `OnDetach`, and nothing after it"): count the calls of `OnUpdate` and `OnRender` since `OnAttach`; `OnDetach` checks that both are 5. Use a constant `FRAMES_PER_VISIT` with a comment that it equals `FRAMES_PER_LAYER` in `DemoUtilities.cpp`. The tour (`advanceSmokeTest`) opens `Menu` for frames 1-5, 26-30 and 71-75 and leaves it in the fifth `onUpdate` each time.

The other examples (several requests in one frame, requests during a switch, a request when the window closes) are checked by task 03.

## Done when

- A search for `setActiveLayer` outside `agents/` finds nothing.
- `applyRequestedLayer` is private, and its only caller is `Engine::run`, before `clock.restart()`.
- `requestActiveLayer` calls no hook and does not compare with the active layer.
- `verify` passes, and the report quotes the failure from step 2.

## Test filter

None: the test step takes no filter. Run the full `verify`.

## Out of scope

- An alias for the old name.
- Leaving the time of `onAttach` out of `deltaTime`.
- The smoke-only layer and the end of the tour: task 03.
- `CODING_STANDARDS.md`: its example of the "already active" warning stays true.

## Stop if

- The check from step 1 passes on the old engine code.
- `Menu` gets another number of updates per visit than 5 after the change.
- `verifyShutdown` reports a live Script or Native Wrapper.
