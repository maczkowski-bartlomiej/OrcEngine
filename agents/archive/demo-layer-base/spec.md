# Demo layer base

## Problem

All nine Test Layers repeat the same title, log line, clear color, scene, navigation keys and navigation menu. The order of the layers is written down twice, and the two copies differ. A layer that forgets the navigation call stops the Smoke Test's tour. The three grid layers repeat the same item list and draw loop, and `AudioTest` has three copies of one panel. The demo also has small mistakes (camera speed tied to the frame rate, opposite Q/E in the two camera demos, a wrong help line, a "negative" border that is positive), and MSVC reports C4996 for `getenv` in every full build.

## Solution

- `TestLayer`, a base class in `TestProject`, does everything the layers share in `final` hooks. A layer fills in only `update`, `draw` and `renderGui`.
- `LAYER_NAMES` is the only order: menu buttons, tour and Left/Right ring come from it.
- `demo::LabeledGrid<T>` holds the cells of the three grid layers.
- `AudioTest` gets one panel function and one button table.
- The mistakes are fixed, two unused assets and one unused project setting go away, and the `getenv` warning is silenced for its one use.

## Decisions

Backlog: design-demo-layer-repetition.md
Backlog: bug-getenv-warning.md

Base class
- The base class is `TestLayer`, in `TestProject`, not in the engine.
- Its `final` hooks do the window title, the log line, the clear color `(25, 25, 25, 255)`, the scene (begin and end), the Left/Right navigation and the navigation menu. A layer fills in only optional steps: update, drawing inside the open scene, GUI.
- `Menu` derives from `TestLayer`. `LayerSwitchCheck` does not: it tests the raw hooks.
- The layer's name is passed in once, at registration, and is used for title, log line and neighbours. A name missing from `LAYER_NAMES` stops the demo at startup.
- `AnimationTest` and `ScriptTest` stay classes of their own.

Order
- `LAYER_NAMES` is the only order; the ring wraps around at both ends.
- The order: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest.
- `ScriptTest` joins the ring, between SpritesTest and AnimationTest.
- `Menu` is never the first name (rule on the smoke-test card).

Grid
- One shared grid type in `TestProject` holds the cells of `CirclesTest` (11), `RectanglesTest` (12) and `SpritesTest` (6), places each label at the shape's x and 55 px above its y, and draws shapes, labels and grid lines. Each cell gives its own position and shape settings.
- The origins keep their values: set after the scale and before the rotation.

Audio
- The three bus panels come from one function, the six play buttons from one table. Titles, labels, paths, order and "Play not existing event" stay.

Mistakes
- `CameraTest` moves 250 px/s and rotates pi/4 radians/s, both times `deltaTime`; its zoom factor is `1.1^scroll`, without `deltaTime`.
- Q turns the picture counterclockwise and E clockwise in both demos: `CameraTest` keeps its signs, `ScriptTestScript` swaps them.
- The second help line of `CameraTest` is "E - rotate clockwise".
- The rectangle cell "Black + Negative Border" uses `-0.2f` and shows no border.

Leftovers
- `TestProject/assets/animations/player.xml` and `TestProject/assets/fonts/copperplate.ttf` are deleted (the human allowed it). `TestProject/assets/animations.xml` stays.
- `AllowUnsafeBlocks` leaves `TestProject.Scripts.csproj`.

`getenv`
- `std::getenv` stays; C4996 is silenced for that one use, for MSVC only, with a comment that gives the reason. GCC and Clang get no unknown-pragma warning.

Design choices of the plan (not from the human, free to change in review)
- The steps are named `update(float)`, `draw()` and `renderGui()`.
- `LabeledGrid::add` sets the origin to half the global size, so no cell repeats it. A cell scales before `add` and rotates after it.
- `createShowcaseLabel` becomes `createGridLabel`: "Showcase" is a term to avoid, and only the grid calls it.

## Test seams

- The Smoke Test (`ai.py test`, part of `verify`) is the only automated seam. It constructs, attaches, updates and draws every layer twice.
- The log of that run, `build/windows-debug/logs/TestProject.log`: the `Switching to <name>.` lines show the order of the tour.
- `agents/scratch/capture_layers.py` (throwaway, not committed): pictures of all nine layers before and after, and the order of the Left/Right ring. The pictures are for the human.

No new automated test and no change to `scripts/smoke.py`.

## Out of scope

- Playing an Animation in `AnimationTest`, and `TestProject/assets/animations.xml`.
- `LayerSwitchCheck`, `scripts/smoke.py`, and everything in `OrcEngine/` and `OrcEngine.Scripting/`.
- The map of buses in `AudioTest` (it belongs to `design-bus-ownership.md`).
- The rotation unit of `Camera` and drawables.

## Tasks

| NN | Title | Effort | Blocked by |
| :--- | :--- | :--- | :--- |
| 01 | Take the base pictures and silence the getenv warning | medium | none |
| 02 | Delete the unused assets and the unsafe setting | low | none |
| 03 | Give all Test Layers one base class and one order | medium | 01 |
| 04 | Put the three grids on one LabeledGrid | medium | 03 |
| 05 | Build the audio panels and buttons from one function and one table | low | 03 |
| 06 | Fix the camera controls and take the final pictures | medium | 03, 04, 05 |

## Click-through checklist

Start `build/windows-debug/TestProject.exe` from its own folder. Pictures: `agents/scratch/demo-layer-base/base/` and `agents/scratch/demo-layer-base/after/`, one `<layer>.png` each.

- Pictures of AnimationTest, AudioTest, CirclesTest, SpritesTest, ScriptTest: as the base, except the two swapped menu buttons and the angle of rotating shapes.
- Picture of RectanglesTest: as the base, except that "Black + Negative Border" has no border, the two swapped menu buttons and the angle of the rotating cell.
- Picture of CameraTest: as the base, except the second help line "E - rotate clockwise" and the two swapped menu buttons.
- Picture of InputTest: as the base, except the two swapped menu buttons (the soldier's angle and the mouse values differ only if the mouse was over the window).
- Picture of Menu: the button InputTest is now above the button Menu; the rest as the base.
- Any layer, Right key nine times: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest, and around again; Left goes the other way.
- Menu > CameraTest, W/A/S/D: the camera moves 250 px per second, clearly slower than the base.
- Menu > CameraTest, hold Q, then E: Q turns the picture counterclockwise, E clockwise, 45 degrees per second.
- Menu > CameraTest, scroll one step up from the start: "Camera info" shows zoom = 1.100000; one step down brings back 1.000000.
- Menu > ScriptTest, hold Q, then E: Q turns the picture counterclockwise, E clockwise (the base does the opposite).
- Menu > ScriptTest, W/A/S/D and scroll: as the base.
- Menu > AudioTest, the buttons SFX 1 to 3 and Music 1 to 3: each plays its own sound, as the base.
- Menu > AudioTest, the panels "SFX bus control", "Music bus control", "Master bus control": Pause, Resume, Stop and the Volume slider change only their own bus, as the base.
- Menu > AudioTest, "Play not existing event": the demo aborts, as the base.
