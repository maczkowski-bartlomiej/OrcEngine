# Opening ScriptTest twice makes the program abort when it quits

Type: bug
Modules: test-project, scripting-sdk
Found: 2026-12-24, session map-project

## Problem

`OnAttach` runs on every visit to the layer and creates a new Rectangle, Circle, Sprite, Text and Bus. `OnDestroy` disposes only the last set. The leak check at shutdown finds the earlier ones and aborts.

Found by reading the code; not reproduced yet.

## Where

- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `ScriptTestScript.OnAttach`, `ScriptTestScript.OnDestroy`
- `OrcEngine.Scripting/Internal/ScriptRuntime.cs`: `ScriptRuntime.VerifyShutdown`

## Cost

The example that shows how to write a script teaches a pattern that crashes.

## Decide

- Dispose in `OnDetach`, or create the objects once in the constructor?
