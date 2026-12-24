# engine-deployment

Goal: a game in its own repository can use the engine and get everything it needs at run time from one CMake function; the leftovers in the build files, Core and Config are gone.

Base: main

Backlog: design-dotnet-host-pack.md
Backlog: design-cmake-leftovers.md
Backlog: design-runtime-deployment.md
Backlog: design-core-leftovers.md

Touches: build, core, engine, rendering, scripting-interop, test-project, smoke-test, architecture, drawables, scripting-sdk, audio

## Decided before the session (from the issues)

- Finding the .NET that comes with Rider or CLion stays.
- The vcpkg fallback for a configure without a preset stays.
- On Windows only MSVC is supported; the README changes to say so.
- Changed shaders and assets are copied by every build, not only when the executable relinks.
- The engine's shaders move from the demo into the engine; one CMake function deploys what the engine needs for a given target. The demo keeps only its own assets and scripts.
- `Random` and `ShaderResources` stay.
- Custom meshes with custom shaders stay a feature. `design-single-mesh-class.md` is a later session; its demo needs a shader of its own.

## Facts

- This machine has the .NET SDK 11.0.101 only, with the host packs 10.0.16 and 11.0.1 and the runtimes 10.0.16 and 11.0.1. Both C# projects target `net10.0`.
- `find_path`, `find_library` and `find_file` keep their result in the CMake cache. An existing `build/<preset>` has `DOTNET_HOST_INC`, `NETHOST_LIB` and `NETHOST_DLL` set to the 11.0.1 pack, and a new search under the same names does not run. `NO_CACHE` does not help while the old cache entry exists.
- `scripts/build.py` configures only when `build.ninja` is missing; otherwise CMake reconfigures by itself when a CMake file changed.
- Tried with CMake 4.3.1: a game that includes the engine with `add_subdirectory` links, although the imported targets are private to the engine's folder. A function that the game calls and that uses `$<TARGET_FILE:FMOD::Core>` fails with `No target`. Such a function also sees the variables of its caller, not those of the engine's folder, unless they are in the cache.
- vcpkg in manifest mode reads only the `vcpkg.json` of the top-level project.
- `CMAKE_CXX_STANDARD` holds only for the engine's folder and below; a game does not get C++20 from it.
- `copy_directory_if_different` needs CMake 3.26; the project's minimum is 3.25.
- No header under `OrcEngine/include` and no file of the demo includes an FMOD header. `Gui.hpp` includes `imgui.h`.
- The error handler of `Logger` logs through the logger that has just failed, so a disk error in the file sink calls the handler again.
- Used vector aliases: `Vector2` (in `Rect.hpp`), `Vector2f`, `Vector2u`, `Vector3f`, `Vector4f`.

## Decisions
- A game uses the engine as a subfolder with `add_subdirectory` (for example a git submodule): it compiles the engine itself and can debug and change it. No install or export rules.
- For that: `ORC_BUILD_TEST_PROJECT` is on by default only when the engine is the top-level project; the `OrcEngine` target passes C++20 on to the game; the README gets a section on the game's setup, which says that vcpkg reads only the game's own `vcpkg.json`, so the game lists the engine's packages or points vcpkg to the engine's file.
- No .NET 10 host pack: the configure step stops, and the message names the folder that was searched, the versions found and what to install. Reason: fail fast; the projects target .NET 10. Among several 10.x packs the highest version wins, compared as versions and not as text (10.0.16 is higher than 10.0.9). An existing build folder must also move from the 11.0.1 pack to the 10.x pack, although the old paths are in its cache.
- The list of folders where `dotnet` may be exists once; the packs are searched in the folder of the `dotnet` that was found.
- `Config::shadersPath` is empty by default, like `scriptAssemblyPath`. When a game sets it, `Engine` loads the Manifest, and a missing file is fatal. Layers get the shaders through a new `shaderResources` in `LayerContext`. Reason: the custom mesh demo and games get their shaders like any other resource, and a game without shaders needs no empty file. Not "load it when the file exists": a wrong path would go unnoticed.
- One CMake function `orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])`. Always: the engine's shaders, the FMOD libraries, `nethost.dll` (Windows) and the C# SDK, and on Linux the RPATH "$ORIGIN". Optional: it builds the game's scripts project and copies its assets. It runs on every build. The demo uses the same function. Reason: every game needs all of it.
- Each build makes the deployed `assets/` and `shaders/` equal to their source folders: a file deleted or renamed in the source is gone from the build folder too. Reason: otherwise the Smoke Test passes with a file that the repository no longer has. Rule for the build card: a game never saves its own files in `assets/` or `shaders/`, and its own shaders live under `assets/`, because `shaders/` belongs to the engine.
- `Config` loses `majorVersion`, `minorVersion`, `patchVersion` and `gameName`; the title is in `videoSettings.title`.
- The error handler of `Logger` goes; spdlog's own handler prints to stderr and the game keeps running. Reason: a log that cannot be written should not end the game, and the old handler could call itself again and again.
- All vector aliases in `Types.hpp` stay, used or not. Rule for `CODING_STANDARDS.md` or the core card: the set of vector aliases is complete on purpose, for games; an unused one is not dead code.
- The other points of the four issues are done as the issues describe them.
- Proof that a game can include the engine: one trial in the session, not committed. A tiny game project in `agents/scratch/` includes the engine with `add_subdirectory`, builds with `orc_deploy`, and every deployed file is checked next to its executable. No permanent mini game: the human's real game in its own repository becomes the lasting check.
- Proof of `shadersPath`: the demo gets `TestProject/assets/shaders.xml` with one shader and its vertex and fragment file under `TestProject/assets/shaders/`, for a mesh with a position and a color, and sets `config.shadersPath`. `EXPECTED` in `scripts/smoke.py` requires the log to say that one shader was loaded, which also proves that it compiles and links. The human allowed these three new files in `TestProject/assets`; no other file there changes. Nothing draws with the shader yet: `agents/backlog/design-single-mesh-class.md` gets a line that its demo can use this shader and adapt it.
- An open backlog file that names `TestProject/shaders/` (`design-batcher-copies.md`) gets the new path in the commit that moves the shaders.
- `Random`: seed and generator move into `Random.cpp` and are created on the first call (function-local static), so another static initializer can use it. The functions without a range call the ranged ones (`nextInt()` with the full `int32_t` range, `nextFloat()` and `nextDouble()` with 0 to 1); the three stored distributions go. The public functions and their results stay. Checked by the build and the review only: nothing calls `Random` yet, and the human does not want a test for it now.

## Answers to the Planner
