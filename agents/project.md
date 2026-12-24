# Project

The facts of this project that the agents need. `/setup-workflow` fills this file in; after that, change it by hand. `None.` means there is nothing to say. The project's commands are in `agents/workflow.toml`, not here.

## What this project is

OrcEngine is a reusable 2D game engine: batched rendering, text, input, FMOD audio, game layers and C# scripts. `TestProject` is its demo and its only automated check. The next goal is to build a game in a separate repository and let that game's needs drive the engine.

## Stack

- C++20 with CMake presets and Ninja; packages from vcpkg (`vcpkg.json`). The FMOD Engine SDK is installed by hand and found through `FMOD_ROOT`.
- C# on .NET 10 (`OrcEngine.Scripting`, `TestProject.Scripts`). CMake builds both C# projects into the folder of the demo.
- OpenGL 4.6 core profile.
- The scripts are Python and run with `uv`. `scripts/pictures.py` and `scripts/smoke.py` need Pillow, which `uv` downloads the first time.
- Supported: Windows x64 (MSVC) and Linux x86_64 (GCC or Clang). This checkout is developed on Windows 11 with PowerShell 7 and Visual Studio 18.

## UI language

English, for the demo, the log and error messages.

## Never do

- Never install, move or update FMOD, vcpkg, Visual Studio or .NET. When something is missing, say what and stop.
- Never copy headers, libraries or DLLs of the FMOD SDK into the repository: its licence does not allow it.
- Never change the files in `TestProject/assets` (audio banks, fonts, textures) unless the task asks for it.
- Never run `scripts/pictures.py approve`, and never add, change or delete a PNG in `TestProject/reference` in any other way. Only the human approves a Reference Picture: an agent could otherwise hide its own bug.

## Never read

- `build/`, `cmake-build-debug/`, `.idea/`
- `TestProject/assets/audio/*.bank`, `TestProject/assets/fonts/*.ttf`
- `OrcEngine/source/Orc/Script/Scripting.cpp` as a whole: it has about 1000 lines, most of them glue functions. Search it, then read the range.

## Tests

- There are no unit tests. The test step runs `scripts/smoke.py`: it starts the built demo, which opens every layer twice and closes itself, and fails on a crash, an `ERROR` or `FATAL` log line, a timeout, a missing expected log line, or a picture that is missing or differs from its Reference Picture.
- `TestProject/TestProject.Scripts/SmokeTestScript.cs` calls the script bindings during that run. A new binding is called there.
- Each engine feature has a Test Layer in `TestProject/source`, opened from `Menu.cpp`. The smoke run opens every layer and, on Windows, compares the pictures of six of them with the Reference Pictures. What AnimationTest, AudioTest, Menu and ImGui show is still checked by the human. A new layer that draws something is added to `PICTURE_LAYERS` (`TestProject/source/DemoUtilities.cpp`) and `LAYERS` (`scripts/pictures.py`).

## Schema and data changes

There is no stored data. The memory layout between C++ and C# is a contract: `OrcEngine/source/Orc/Script/ScriptInterop.hpp` and `OrcEngine.Scripting/Internal` change together, with the `static_assert` sizes.

## Large data

None.

## While the app runs

- An agent never starts `TestProject.exe` directly: its window and crash dialogs disturb the human. A script starts it with `start` from `scripts/demo.py`, and calls `show_off_screen` from there before it takes pictures.
- A running `TestProject.exe` locks its files in `build/<preset>`, so a build fails until it is closed.
- The log is `build/<preset>/logs/TestProject.log`; each start replaces it.
- The demo uses no ports. It loads `assets/` and `shaders/` relative to the folder it is started in, which must be `build/<preset>`.

## Other rules

The former decision records (`docs/adr`, 0001 to 0012) and the old scripts were removed. When the reason for a design is needed, read one with `git show 5fcf8f1:docs/adr/<file>`; `git ls-tree --name-only 5fcf8f1 docs/adr/` lists them. Rules that still hold belong in a module card.
