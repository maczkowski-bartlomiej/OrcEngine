# Left and Right move the camera in ScriptTest and also leave the layer

Type: bug
Modules: test-project
Found: 2026-12-24, session map-project

## Problem

`ScriptTestScript` moves the camera with the arrow keys. The layer it runs in also passes Left and Right to `handleLayerNavigation`, which switches to the menu. The on-screen help offers the arrows for moving.

Found by reading the code; not reproduced yet.

## Where

- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `ScriptTestScript.OnUpdate`
- `TestProject/source/ScriptTest.cpp`: `ScriptTest::onUpdate`
- `TestProject/source/DemoUtilities.cpp`: `handleLayerNavigation`

## Cost

Pressing Left or Right as the help says closes the layer.

## Decide

- Drop the arrow keys from the script, or the Left and Right navigation from this layer?
