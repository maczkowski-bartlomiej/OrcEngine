# test-project

## Purpose

The demo and integration harness: a `Menu` Game Layer and one `*Test` layer per feature. The only check of engine behaviour; there is no unit test project, so a change is tried by building and running it (`CMakeLists.txt`).

## Key types

- `Menu` (`TestProject/source/Menu.cpp`): constructs and registers every other layer.
- `demo::` helpers (`TestProject/source/DemoUtilities.cpp`): `renderNavigationMenu` (ImGui buttons, every layer calls it in `onGuiRender`), `handleLayerNavigation` (Left/Right, in `onUpdate`), `drawGrid` (fixed 800x600), `createShowcaseLabel` (quarter-scale, top-centred).
- `SmokeTestScript`, `ScriptTestScript` (`TestProject/TestProject.Scripts/`): attached to `Menu` and `ScriptTest`.
- `LayerSwitchCheck` (`TestProject/source/LayerSwitchCheck.cpp`): only in the smoke run, registered three times (`LayerSwitchA`, `LayerSwitchB`, `LayerSwitchC`). Checks every hook call of the three against one table of steps, some of which request a layer or close the window: several requests in one frame, requests in `onAttach` and `onDetach`, and one when the window closes. A new case for layer switches goes into that table.

## Relationships

- `TestProject/source/main.cpp` defines the config and start hook. Banks are listed there; the Master banks are defaults in `OrcEngine/include/Orc/Audio/Audio.hpp`.
- Coverage: Sprites, Rectangles, Circles (with textures, Text), Camera, Input, Audio and buses, Script (`TestProject/source/`).
- Not covered: Animation (`TestProject/source/AnimationTest.cpp` is an empty screen), texture rects, custom meshes, 3D lines, `onEvent` for a resize (closing the window is covered by `LayerSwitchCheck`).

## Rules

Adding a layer:
- Header in `TestProject/include/`, source in `TestProject/source/` (globbed by `CMakeLists.txt`).
- Include and `addLayer` in `TestProject/source/Menu.cpp`; name in `LAYER_NAMES` in `TestProject/source/DemoUtilities.cpp`, which drives the menu buttons and the smoke test.
- Splice the Left/Right ring by editing both neighbours' `handleLayerNavigation` arguments (`TestProject/source/`). `ScriptTest` is outside the ring.
- A layer only for the Smoke Test is registered in the `isSmokeTest()` block of `Menu` and stays out of `LAYER_NAMES` and the ring.

Names, all fatal if wrong:
- Script classes are found by full name, e.g. `TestProject.Scripts.SmokeTestScript` (`TestProject/source/Menu.cpp`, `TestProject/source/ScriptTest.cpp`). Both are created at startup (the smoke script only in a smoke run), so a rename of class or namespace aborts there. The DLL name is repeated in `TestProject/source/main.cpp`.
- Keys `arial_font`, `soldier_texture`, `zombie_texture`, `gradient_texture` (`TestProject/assets/fonts.xml`, `TestProject/assets/textures.xml`) are used from C++ and partly C#; `small_texture` only from `TestProject/TestProject.Scripts/SmokeTestScript.cs`.
- Audio paths "bus:/", "bus:/SFX", "bus:/Music", "event:/SFX/sfx1" to 3, "event:/Music/music1" to 3 (`TestProject/source/AudioTest.cpp`). "Play not existing event" aborts the app.
- Not loaded or used: `TestProject/assets/animations/player.xml`, `TestProject/assets/fonts/copperplate.ttf`, `player_animation` in `TestProject/assets/animations.xml`.
- Binaries: `TestProject/assets/audio/` (Master, Master.strings, Music, SFX banks), `TestProject/assets/textures/` (gradient, small, soldier, zombie), `TestProject/assets/fonts/` (arial, copperplate).

Running:
- Working directory must be the executable's, the preset build folder (build/<preset>): assets, shaders, script DLLs and logs/TestProject.log are relative (`TestProject/source/main.cpp`, `CMakeLists.txt`, `CMakePresets.json`).
- Assets are copied only when the executable relinks (`CMakeLists.txt`).

Smoke test:
- `Menu` attaches `SmokeTestScript` only in a smoke run; every frame it calls input, bus, camera and drawing bindings. Its `OnAttach` checks values with `Check`, which aborts the run.
- `SmokeTestScript` also checks that it is called only while attached, and that each visit to `Menu` has 5 updates and renders (the same number as `FRAMES_PER_LAYER` in `TestProject/source/DemoUtilities.cpp`).
- With `ORC_SMOKE_TEST` set, `handleLayerNavigation` opens every layer in `LAYER_NAMES` twice for a few frames each, ignores Left/Right and then requests `LayerSwitchA`. So every layer in `LAYER_NAMES` must call it in `onUpdate`, or the tour stops there (`TestProject/source/DemoUtilities.cpp`). `LayerSwitchCheck` closes the window at its last frame.
- Pass: exit code 0, no ERROR or FATAL line, and the log has the lines in `EXPECTED` (`scripts/smoke.py`). What a layer draws is not checked.
- `scripts/smoke.py` runs it and checks this. It is the `[[test]]` step in `agents/workflow.toml`, so `ai.py verify` includes it.
