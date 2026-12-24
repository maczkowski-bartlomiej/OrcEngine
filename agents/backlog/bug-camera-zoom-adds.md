# ApplyZoom adds to the zoom, but the scripts use it as a factor

Type: bug
Modules: window-camera, scripting-sdk, test-project
Found: 2026-12-24, session map-project

## Problem

`Camera::zoom` adds its argument to the zoom. The C# method calls the argument `factor`, and `ScriptTestScript` passes `1 + scroll * 0.1`. Every scroll step then adds about 1, so scrolling down zooms in too. `SmokeTestScript` passes 1.1 with the same idea, but restores the zoom afterwards. `CameraTest` uses the method as an addition.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Graphics/Camera.cpp`: `Camera::zoom`
- `OrcEngine.Scripting/Orc/Camera.cs`: `Camera.ApplyZoom`
- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `ScriptTestScript.OnUpdate`
- `TestProject/TestProject.Scripts/SmokeTestScript.cs`: `SmokeTestScript.OnRender`
- `TestProject/source/CameraTest.cpp`: `CameraTest::onUpdate`

## Cost

Zooming out by scrolling is impossible in ScriptTest, and every script author can make the same mistake.

## Decide

- Should the zoom be multiplied, or should the C# name and parameter say that it adds?
- Should the zoom have a lower limit? 0 and negative values are accepted now.
