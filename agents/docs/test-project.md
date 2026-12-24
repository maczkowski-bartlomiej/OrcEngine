# test-project

## Purpose

The demo and integration harness: a `Menu` Game Layer and one `*Test` layer per feature. Building and running it is the only check of engine behaviour: no unit tests (`CMakeLists.txt`).

## Key types

- `Menu` (`TestProject/source/Menu.cpp`): constructs and registers every other layer.
- `TestLayer` (`TestProject/include/TestLayer.hpp`): base of `Menu` and every `*Test` layer. Its hooks are `final` and do the log line, title, navigation, clear color and scene; a layer overrides only the steps it needs: `update`, `draw` (inside the open scene) and `renderGui` (before the navigation menu). `addTestLayer` registers a layer and gives it the same name.
- `demo::` helpers (`TestProject/source/DemoUtilities.cpp`): `renderNavigationMenu` (ImGui buttons) and `handleLayerNavigation` (Left/Right), both called by `TestLayer`, not by each layer; `getLayerNeighbours` (previous and next name in `LAYER_NAMES`), `drawGrid` (fixed 800x600) and `createGridLabel` (quarter-scale, top-centred), both called only by `LabeledGrid` (`TestProject/include/LabeledGrid.hpp`): the labelled cells of `CirclesTest`, `RectanglesTest` and `SpritesTest`. Its `add` centres the origin and places the label: scale a drawable before `add` and rotate it after, or its origin is wrong.
- `ScriptTestScript` (`TestProject/TestProject.Scripts/`): attached to `ScriptTest`.
- `SmokeTestScript` and `LayerSwitchCheck` run only in the Smoke Test: see [smoke-test](smoke-test.md).

## Relationships

- `TestProject/source/main.cpp` defines the config and start hook. Banks are listed there; the Master banks are defaults in `OrcEngine/include/Orc/Audio/Audio.hpp`.
- Coverage: Sprites, Rectangles, Circles (with textures, Text), Camera, Input, Audio and buses, Script (`TestProject/source/`).
- Not covered: Animation (`TestProject/source/AnimationTest.cpp` is an empty screen), texture rects, custom meshes, 3D lines, `onEvent` for a resize (closing the window is covered by `LayerSwitchCheck`).

## Rules

Adding a layer:
- Header in `TestProject/include/`, source in `TestProject/source/` (globbed by `CMakeLists.txt`).
- Derive from `TestLayer`; the constructor passes on the layer context and the name.
- Include and `addTestLayer` in `TestProject/source/Menu.cpp`.
- Name in `LAYER_NAMES` in `TestProject/source/DemoUtilities.cpp`; without it, the demo stops at startup with a FATAL line. This list orders the menu buttons, the smoke test's tour and the Left/Right ring; `ScriptTest` is in the ring.
- A layer that draws also goes into two lists: see [reference-pictures](reference-pictures.md).
- A layer only for the Smoke Test is registered differently: see [smoke-test](smoke-test.md).

Names, all fatal if wrong:
- Script classes are found by full name, e.g. `TestProject.Scripts.SmokeTestScript` (`TestProject/source/Menu.cpp`, `TestProject/source/ScriptTest.cpp`). Both are created at startup (the smoke script only in a smoke run), so a rename of class or namespace aborts there. The DLL name is repeated in `TestProject/source/main.cpp`.
- Keys `arial_font`, `soldier_texture`, `zombie_texture`, `gradient_texture` (`TestProject/assets/fonts.xml`, `TestProject/assets/textures.xml`) are used from C++ and partly C#; `small_texture` only from `TestProject/TestProject.Scripts/SmokeTestScript.cs`.
- Audio paths "bus:/", "bus:/SFX", "bus:/Music", "event:/SFX/sfx1" to 3, "event:/Music/music1" to 3 (`TestProject/source/AudioTest.cpp`). "Play not existing event" aborts the app.
- `player_animation` (`TestProject/assets/animations.xml`) and `colored_mesh_shader` (`TestProject/assets/shaders.xml`) are loaded at startup, but nothing draws with them yet.
- Binaries: `TestProject/assets/audio/` (Master, Master.strings, Music, SFX banks), `TestProject/assets/textures/` (gradient, small, soldier, zombie), `TestProject/assets/fonts/` (arial).

Running:
- Working directory must be the executable's, the preset build folder (build/<preset>): assets, shaders, script DLLs and logs/TestProject.log are relative (`TestProject/source/main.cpp`, `CMakeLists.txt`, `CMakePresets.json`).
- Every build deploys the assets (`cmake/OrcDeploy.cmake`).
