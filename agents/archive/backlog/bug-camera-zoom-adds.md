# ApplyZoom adds to the zoom, but its parameter is called factor

Type: bug
Modules: window-camera, scripting-sdk, test-project
Found: 2026-12-24, session map-project

## Problem

`Camera::zoom` adds its argument to the zoom. The C# method calls the argument `factor`, so a script author expects it to multiply. Both test scripts made that mistake; they are corrected, and `ScriptTestScript` now sets `Zoom` with its own lower limit. `CameraTest` uses the method as an addition.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Graphics/Camera.cpp`: `Camera::zoom`
- `OrcEngine.Scripting/Orc/Camera.cs`: `Camera.ApplyZoom`
- `TestProject/source/CameraTest.cpp`: `CameraTest::onUpdate`

## Cost

Every script author can make the same mistake.

## Decide

- Should the zoom be multiplied, or should the C# name and parameter say that it adds?
- Should the zoom have a lower limit? 0 and negative values are accepted now.
