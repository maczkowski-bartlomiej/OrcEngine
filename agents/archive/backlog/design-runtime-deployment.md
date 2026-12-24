# Only the demo deploys the files the engine needs at run time

Type: design
Modules: build, rendering, scripting-interop
Found: 2026-12-24, design review

## Problem

The engine needs its shaders, the FMOD libraries, `nethost.dll` and the C# SDK next to the executable. The shaders live in the demo, and only the CMake code of the demo copies or builds these files. A game has to repeat about 35 lines of CMake and take the shaders from the demo's folder.

The copy is a post-build step, so it runs only when the executable relinks. The README says "after each build". Decided: the README is right, and changed shaders and assets are copied by every build.

Chosen direction: the shaders move into the engine, and one CMake function deploys everything the engine needs for a given target. The demo keeps only its own assets and scripts.

## Where

- `./CMakeLists.txt`: `TestProjectScripts` and the post-build step of `TestProject`
- `TestProject/shaders/`: the engine's shaders
- `OrcEngine/source/Orc/Graphics/Renderer.cpp`: the constructor, which loads the shaders
- `./README.md`: the section on running the demo
- `agents/docs/build.md`: the rule about post-build copies

## Cost

After an edit to a shader or an asset alone, the demo and the Smoke Test run the old file. The game's repository would start with a copy of the demo's build code. The number of lines stays about the same.

## Decide

- How does the game use the engine: as a subfolder with `add_subdirectory`, or in another way? The FMOD targets are visible only in the folder that finds them, so the function depends on this.
