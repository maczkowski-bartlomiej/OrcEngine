# 02 · Make the smoke run repeatable

Session: picture-check · Effort: medium · Blocked by: none

## Why

Two runs can only give the same picture when nothing in it depends on real time or on the real mouse. CirclesTest, RectanglesTest, SpritesTest and ScriptTest rotate by the frame time, and the player in InputTest turns towards the mouse.

## Read first

- `OrcEngine/include/Orc/Engine/Config.hpp` lines 1-31 (edit): `Config`
- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 24-27, 102-133 (edit): constructor, `Engine::run`
- `OrcEngine/include/Orc/Engine/Engine.hpp` lines 1-50 (edit): members
- `TestProject/source/main.cpp` lines 6-29 (edit): `getEngineConfig`
- `TestProject/source/DemoUtilities.cpp` lines 23-46 (edit): `advanceSmokeTest`
- `TestProject/TestProject.Scripts/SmokeTestScript.cs` lines 6-15, 60-83, 153-159 (edit): constants, `OnUpdate`, `Check`
- `OrcEngine/source/Orc/Input/Input.cpp` lines 146-150 (read): `setMousePosition` sets the current and the previous position
- `agents/backlog/design-input-state.md` lines 9-15 (edit): the plan to give layers a read-only `Input`

## Callers

Nothing is removed or renamed.

## Change

- `OrcEngine/include/Orc/Engine/Config.hpp`: `std::optional<float> fixedFrameTime;` with a comment: seconds that every frame counts as, instead of the measured time; empty means the measured time. Include `<optional>`.
- `OrcEngine/include/Orc/Engine/Engine.hpp`, `OrcEngine/source/Orc/Engine/Engine.cpp`: a member `std::optional<float> m_fixedFrameTime`, set in the constructor (`Engine` does not keep the `Config`). In `run`, `elapsed` is `m_fixedFrameTime.value_or(clock.restart())`, so the clock still restarts each frame.
- `TestProject/source/main.cpp`: when `demo::isSmokeTest()`, set `config.fixedFrameTime = 1.0f / 60.0f`. `isHiddenRun()` is not the condition: a picture script that starts the demo without the smoke test keeps real time.
- `TestProject/source/DemoUtilities.cpp`, `advanceSmokeTest`: as its first statement, before the early return, call `layerContext.input.setMousePosition(600.0f, 100.0f)`. A comment says why it is every frame: the poll at the end of a frame can overwrite it. The function runs in `TestLayer::onUpdate` before the layer's own `update`, and nothing polls between that and the scripts, so layer and scripts read this point. Task 03 adds the picture request to the same function, below.
- `TestProject/TestProject.Scripts/SmokeTestScript.cs`, `OnUpdate`: two calls of `Check`, see Tests. The constants name the C++ files that hold the same values, as `FRAMES_PER_VISIT` does.
- `agents/docs/engine.md`: `Config::fixedFrameTime` in the "Frame" rule: it replaces the clock for `onUpdate` and `updateScripts` only; `Animator` (`OrcEngine/source/Orc/Graphics/Animator.cpp`) and audio keep real time.
- `agents/docs/input.md`: "Only `Window` writes state" becomes untrue. Name the exception: in the Smoke Test the demo sets the mouse point every frame. The card has 3810 of 4096 bytes.
- `agents/docs/smoke-test.md`: one rule: fixed frame time and mouse point, where they are set, and that `SmokeTestScript` checks both.
- `agents/backlog/design-input-state.md`: one sentence at "Open feed": the Smoke Test sets the mouse point through `LayerContext`, so a `const Input` there needs another way for it.

## Tests

In the demo run (`ai.py test`), in `TestProject/TestProject.Scripts/SmokeTestScript.cs`, `OnUpdate`. The helper is the existing `private static void Check(bool condition, string message)`; a failed check ends the run with a `[FATAL]` line. The script grows by a few lines, so it needs no new file.

- **Fixed frame time:** `deltaTime == 1f / 60f` in every update of both visits to `Menu`. The message contains the value it got.
- **Fixed mouse point:** `Context.Input.MousePosition == new Vector2f(600f, 100f)` in every update. `Vector2f` has `==`.

Prove once that each check works: set `fixedFrameTime` to `1.0f / 30.0f`, build, and see `ai.py test` fail with the message; the same with another mouse point. Revert both.

## Done when

- `ai.py verify` exits 0, and both checks failed when their value was wrong.
- A search for `fixedFrameTime` finds `Config.hpp`, `Engine.cpp`, `Engine.hpp`, `main.cpp` and the cards, nothing else outside `agents/sessions/`.
- Without `ORC_SMOKE_TEST`, `fixedFrameTime` stays empty and `setMousePosition` is not called by the demo.

## Test filter

None: no step has a filter.

## Out of scope

- The capture (task 03).
- Changing `Input` or `LayerContext::input`.
- A fixed time for `Animator`: no captured layer uses it.

## Stop if

- `SmokeTestScript` gets a mouse point other than the fixed one although it is set every frame.
