# Every Test Layer repeats the same code

Type: design
Modules: test-project
Found: 2026-12-24, design review

## Problem

All nine Test Layers repeat the title, the log line, the clear color, the scene, the navigation keys and the navigation menu, mostly next to empty overrides. The layer order is kept in `LAYER_NAMES` and again in the neighbour names each layer passes to `handleLayerNavigation`. A base class in the demo can do all of this and take the neighbours from `LAYER_NAMES`.

- **Grid:** `GridItem`, the item list and the draw loop exist three times. All 29 cells place their label by hand at the same offset.
- **Audio:** three bus panels differ only in title and bus, and six buttons only in label and path.

The demo also has mistakes. Decided:

- Q turns the picture counterclockwise in both demos, as `CameraTest` does today; `ScriptTestScript` does the opposite.
- `CameraTest` scales its movement, zoom and rotation by `deltaTime`, as `ScriptTestScript` does; today it moves a fixed step per frame.
- The help text of `CameraTest` names Q twice; the second is E.
- The rectangle cell "Black + Negative Border" uses a negative border, as the circle cell does; today it sets `0.05f`.

## Where

- `TestProject/source/DemoUtilities.cpp`: `LAYER_NAMES`, `handleLayerNavigation`, `renderNavigationMenu`, `createShowcaseLabel`, `drawGrid`
- `TestProject/source/Menu.cpp`: `Menu`
- `TestProject/source/CirclesTest.cpp`: `CirclesTest`
- `TestProject/source/RectanglesTest.cpp`: `RectanglesTest`
- `TestProject/source/SpritesTest.cpp`: `SpritesTest`
- `TestProject/source/AudioTest.cpp`: `onGuiRender`
- `TestProject/source/CameraTest.cpp`: `onUpdate`, `onGuiRender`
- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `OnUpdate`
- `TestProject/TestProject.Scripts/TestProject.Scripts.csproj`: `AllowUnsafeBlocks`, which no script needs

## Cost

A new Test Layer edits 4 to 5 places, and one that forgets the navigation call stops the Smoke Test's tour. About 375 lines less, with every feature still shown.

## Decide

- `ScriptTest` is outside the Left/Right ring today. May it join, so that the base class needs no exception?
- May `player.xml` in `TestProject/assets/animations/` and `copperplate.ttf` in `TestProject/assets/fonts/` be deleted? Nothing uses them, but changes to assets need the human's OK.
