# The test scripts pass degrees and pixels where radians and fractions are expected

Type: bug
Modules: test-project, drawables, window-camera
Found: 2026-12-24, session map-project

## Problem

`ScriptTestScript` rotates the camera by 45 per second, meant as degrees, but the camera uses radians. It sets border thicknesses of 3 and 4 and an inner radius of 20, but the shader reads these as fractions of the shape. The rectangle is then drawn completely in its border colour, and the circle is not visible. `SmokeTestScript` uses values like these too.

Found by reading the code; not reproduced yet.

## Where

- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `ScriptTestScript.OnAttach`, `ScriptTestScript.OnUpdate`
- `TestProject/TestProject.Scripts/SmokeTestScript.cs`: `SmokeTestScript.OnRender`
- `OrcEngine/source/Orc/Graphics/Camera.cpp`: `Camera::rotate`
- `TestProject/shaders/composite2d.frag.glsl`: `main`, shape types 1 and 2

## Cost

ScriptTest does not show what it should, so it cannot be used to check the bindings by eye.

## Decide

- Correct only the scripts, or also make the units the same: camera angles in degrees like drawables, and thickness in pixels?
- Should out-of-range fractions be clamped or fatal?
