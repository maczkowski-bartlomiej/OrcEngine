# Architecture

## Purpose

How the parts of OrcEngine fit together: what starts what, who owns what, and where a frame and a script call go.

## Key types

- `Engine` (`OrcEngine/include/Orc/Engine/Engine.hpp`): owns every subsystem and runs the frame loop
- `LayerContext` (`OrcEngine/include/Orc/Engine/LayerContext.hpp`): references to the subsystems, handed to each layer
- `GameLayer` (`OrcEngine/include/Orc/Engine/GameLayer.hpp`): one screen of a game; owns its camera and its scripts
- `GameLayerManager` (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`): the layers by name; one is active
- `Renderer` (`OrcEngine/include/Orc/Graphics/Renderer.hpp`): one dynamic quad batch for all 2D drawing
- `Resources` (`OrcEngine/include/Orc/Engine/ResourceHolder.hpp`): fonts, shaders, textures and animations, loaded from XML manifests
- `Scripting` (`OrcEngine/include/Orc/Script/Scripting.hpp`): hosts .NET and creates scripts
- Tests: `scripts/smoke.py`, which runs `TestProject/source/Menu.cpp` with `TestProject/TestProject.Scripts/SmokeTestScript.cs`

## Relationships

- **Entry:** `main` is in the engine (`OrcEngine/source/Orc/Engine/EntryPoint.cpp`). A game supplies `getEngineConfig` and `onEngineStart`, as `TestProject/source/main.cpp` does.
- **Layers of code:** `Core` is the lowest. `Events`, `Input`, `Graphics`, `Audio` and `Script` build on it, and `Engine` on all of them. Only `OrcEngine/source/Orc/Script/Scripting.cpp` includes `Engine` headers from below.
- **Start** (`OrcEngine/source/Orc/Engine/Engine.cpp`): logger, scripting, layer manager, input, window, renderer, picture capture, GUI, audio, resources, `LayerContext`.
- **Frame** (same file): the requested layer switch, clear, update the active layer and then its scripts, render the layer and then its scripts (into a framebuffer object when a picture is requested), GUI, audio, window. A resize sets the viewport and the camera of the active layer; another layer gets the size when it becomes active.
- **C++ to C#:** the engine is a static library, so there is no P/Invoke. `Scripting` loads `OrcEngine.Scripting.dll` through `hostfxr` and swaps two tables of function pointers with it (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`, `OrcEngine.Scripting/Internal/ScriptRuntime.cs`). The game's script assembly is loaded into the same load context.
- **Data:** nothing is stored. Input data is `TestProject/assets` and `OrcEngine/shaders`, which every build copies next to the program (`cmake/OrcDeploy.cmake`); the only output is the log and, in a smoke run, the pictures.

## Rules

- **Fail fast:** an invalid state ends the process in Debug and Release (`OrcEngine/include/Orc/Core/Debug.hpp`). No function reports an error with `false` or `nullptr`.
- **Draw order is submission order:** there is no z-index. Drawing happens between `beginScene` and `endScene`, and scenes do not nest.
- **Shutdown order matters** (`OrcEngine/source/Orc/Engine/Engine.cpp`): layers go first, because they own scripts; then `verifyShutdown` ends the process if a script or native wrapper is still alive; resources go after that, because C# holds plain pointers into them.
- **Main thread only:** a call from C# on another thread ends the process.
- **Two sides, one layout:** the tables and structs of `OrcEngine/source/Orc/Script/ScriptInterop.hpp` are mirrored in `OrcEngine.Scripting/Internal`; sizes are checked at start.
