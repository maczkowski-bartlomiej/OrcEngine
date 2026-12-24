# Demo layer base

Goal: give the demo's Game Layers one base class and one grid type, fix the demo's known mistakes, and remove the `getenv` compiler warning.

Base: main
Backlog: design-demo-layer-repetition.md
Backlog: bug-getenv-warning.md
Touches: test-project, smoke-test, rendering

## Decisions

Everything below was accepted by the human on 2026-12-24.

### Base class

- The base class is `TestLayer`, in `TestProject` (not the engine). Reason: "Test Layer" is the glossary's term; "Demo" is listed there under `_Avoid_`.
- `TestLayer` does the window title, the log line, the clear color `(25, 25, 25, 255)`, the scene (begin and end), the Left/Right navigation and the navigation menu, in `final` hooks. A layer fills in only optional steps for update, drawing (inside the open scene) and GUI. Reason: a layer can then not forget the navigation call, which today stops the Smoke Test's tour. Rejected: a base whose hooks each layer calls itself.
- `Menu` derives from `TestLayer` too. `LayerSwitchCheck` does not: it tests the raw hooks.
- The layer's name is passed in once, at registration, and is used for the title, the log line and the neighbours. A `TestLayer` whose name is missing from `LAYER_NAMES` stops the demo at startup (fail-fast). Reason: today such a layer is silently left out of the menu and the tour.
- `AnimationTest` and `ScriptTest` stay classes of their own, however small. Reason: each feature keeps a findable Test Layer, and the open Animator issue will fill `AnimationTest`.

### Order of the layers

- `LAYER_NAMES` is the only order: menu buttons, Smoke Test tour and Left/Right neighbours all come from it, and the ring wraps around at both ends.
- Fact: today the two copies differ. `LAYER_NAMES` has Circles, Menu, Input; the keys go Circles, Input, Menu.
- The order of the keys wins: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest. Reason: the keys keep working as today; only two menu buttons swap places.
- `ScriptTest` joins the ring, between SpritesTest and AnimationTest. Reason: no exception in the base class; its script does not use Left/Right.
- `Menu` must never be the first name. Reason: the Smoke Test starts on Menu and first requests `LAYER_NAMES[0]`; a request for the active layer does nothing, so that visit would have 10 updates and `SmokeTestScript` fails at any number other than 5. This becomes a rule on the smoke-test card.

### Grid

- One shared grid type in `TestProject` holds the cells of `CirclesTest` (11), `RectanglesTest` (12) and `SpritesTest` (6), places each label at the shape's x and 55 px above its y, and draws shapes, labels and grid lines. Each cell still gives its own position and shape settings. Fact: all 29 labels are at that offset today, so nothing moves.
- The origins keep the values they have now: they are set after the scale and before the rotation (cells named in `notes/test-project.md`, fact 3).

### Audio

- The three bus panels (SFX, Music, Master) come from one function, the six play buttons from one table. Titles, labels, paths, order and the button "Play not existing event" stay as they are.

### Mistakes in the demo

- `CameraTest` uses the values of `ScriptTestScript`: movement 250 px/s and rotation 45 degrees (pi/4 radians) per second, both times `deltaTime`; zoom factor `1.1^scroll`, without `deltaTime`. Reason: a scroll step is a single event, so `deltaTime` would make the zoom depend on the frame rate. The backlog issue says that the script scales its zoom by `deltaTime`; it does not. The camera gets clearly slower than today, which is accepted.
- Q turns the picture counterclockwise and E clockwise in both demos. A positive camera rotation turns the picture counterclockwise (window-camera card), so `CameraTest` keeps its signs and `ScriptTestScript` swaps them.
- The help text of `CameraTest` says "E - rotate clockwise" in its second line.
- The rectangle cell "Black + Negative Border" uses `-0.2f`, as the circle cell does. It then shows no border.

### Leftovers

- Delete `TestProject/assets/animations/player.xml` and `TestProject/assets/fonts/copperplate.ttf`; the human allowed this asset change. `TestProject/assets/animations.xml` stays: the engine loads it at startup and the open Animator issue refers to it.
- Remove `AllowUnsafeBlocks` from `TestProject/TestProject.Scripts/TestProject.Scripts.csproj`. Fact: no script there uses `unsafe`.

### The `getenv` warning

- Keep `std::getenv` and silence C4996 for that one use, for MSVC only, with a comment that gives the reason. Reason: it is standard C++ and safe here, because the demo only reads the variable and never changes it. Rejected: `_dupenv_s` (two code paths and a buffer to free) and `_CRT_SECURE_NO_WARNINGS` (hides later warnings of this kind in the whole demo).
- GCC and Clang must not get a warning about an unknown pragma.

### Checking

- Every task passes `ai.py verify`. After the `getenv` task, a build that compiles `TestProject/source/DemoUtilities.cpp` again shows no C4996.
- Before the first change to a layer and after the last one, a throwaway script in `agents/scratch/` takes screenshots of the changed layers, for the human to compare. The human allowed this. An earlier script of this kind is `agents/scratch/capture_script_test.py`.
- Expected differences in the pictures, and no others: "Black + Negative Border" loses its border, the Menu and InputTest buttons swap places, the second line of the `CameraTest` help says E, and rotating shapes have another angle.
- The human tries by hand: the camera keys and the scroll wheel in `CameraTest` and `ScriptTest`, the Left/Right ring through all nine layers, and the audio buttons and panels.

### Module cards

- test-project: the base class, the grid type, the shorter steps for adding a layer, `ScriptTest` in the ring, and no more deleted assets. Its line that `player_animation` is not loaded is wrong: the engine loads it, nothing uses it.
- rendering: its line about layers that open their own scene in `onRender` cites `SpritesTest.cpp`; the scene is then opened by `TestLayer`.
- smoke-test: who drives the tour now, and the rule that `Menu` is not the first name.

## Answers to the Planner
