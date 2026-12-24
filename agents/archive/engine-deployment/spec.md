# engine-deployment

## Problem

A game in its own repository cannot use the engine without copying about 35 lines of CMake and the shaders out of the demo. Even in the demo, a changed shader or asset reaches the build folder only when the executable relinks, so the Smoke Test can pass with an old file. The build uses the .NET host pack of whatever version sorts last, not the one the projects target. The build files, `Core` and `Config` also hold settings, macros and branches that do nothing.

## Solution

- `add_subdirectory(engine)` and one call, `orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])`, give a game everything it needs next to its executable, on every build. The demo uses the same call.
- The engine owns its shaders (`OrcEngine/shaders/`). A game loads its own shaders through `Config::shadersPath` and gets them from `LayerContext::shaderResources`.
- The configure step takes the newest .NET 10 host pack and stops with a clear message when there is none.
- The leftovers named in the four backlog issues go.

## Decisions

Backlog: design-dotnet-host-pack.md
Backlog: design-cmake-leftovers.md
Backlog: design-runtime-deployment.md
Backlog: design-core-leftovers.md

- A game uses the engine as a subfolder with `add_subdirectory`; no install or export rules.
- `ORC_BUILD_TEST_PROJECT` is on by default only when the engine is the top-level project; `OrcEngine` passes C++20 on to the game.
- The README explains the game's setup, including that vcpkg reads only the game's `vcpkg.json`: the game lists the engine's packages or points vcpkg to the engine's file.
- No .NET 10 host pack: the configure step stops; the message names the folder searched, the versions found and what to install. Among several 10.x packs the highest version wins, compared as versions (10.0.16 over 10.0.9).
- An existing build folder moves from the 11.0.1 pack to the 10.x pack although its cache has the old paths.
- The list of folders where `dotnet` may be exists once; the packs are searched in the folder of the `dotnet` that was found. Finding the .NET of Rider or CLion stays.
- `orc_deploy` always deploys the engine's shaders, the FMOD libraries, `nethost.dll` (Windows) and the C# SDK, and sets the RPATH "$ORIGIN" on Linux. Optional: the game's scripts project and assets. It runs on every build.
- Each build makes the deployed `assets/` and `shaders/` equal to their source: deleted and renamed files go. A game never saves files there, and its own shaders live under `assets/`.
- `Config::shadersPath` is empty by default. When it is set, `Engine` loads the Manifest and a missing file is fatal. Layers get the shaders through `shaderResources` in `LayerContext`.
- Proof of `shadersPath`: three new files in `TestProject/assets` (`shaders.xml` and one shader pair), and an entry in `EXPECTED` of `scripts/smoke.py`. Nothing draws with the shader yet.
- `Config` loses `majorVersion`, `minorVersion`, `patchVersion` and `gameName`; the const `Engine::getLayerContext` goes.
- The error handler and `flush` of `Logger` go; `logImpl` becomes private. spdlog's own handler prints to stderr and the game keeps running.
- `Random` keeps its public functions; seed and generator are created on the first call. No test, by decision of the human.
- `ORC_RELEASE`, `ORC_DEBUG_ASSERTS` and the platform macros from CMake go; `Platform.hpp` alone detects the platform.
- All vector aliases in `Types.hpp` stay; the rule goes into `CODING_STANDARDS.md`.
- `imgui` is linked `PUBLIC`, FMOD `PRIVATE`. `FindFMOD.cmake` loses the 32-bit branches and the repeated blocks; the presets share one hidden base.
- On Windows only MSVC is supported. The vcpkg fallback for a configure without a preset stays.
- `design-batcher-copies.md` gets the new shader path; `design-single-mesh-class.md` gets a line about the new shader.
- Proof that a game can include the engine: one trial in `agents/scratch/`, not committed.

## Test seams

- The Smoke Test (`ai.py test`, part of `verify`) is the only automated test. It covers the deployed files of the demo, because the demo stops without its shaders, FMOD, `nethost.dll`, SDK, scripts or assets.
- `EXPECTED` in `scripts/smoke.py` gets one entry (task 06).
- What the Smoke Test cannot see is checked with trials in `agents/scratch/`, which Git ignores: the choice of the host pack (03), the mirror of a folder (04), the tiny game (07). The task report lists each named check with its result.
- Nothing here can be run on Linux on this machine. The Linux branches are checked by reading; the Reviewer looks at them with care.

## Out of scope

- Install, export or package rules; a permanent mini game.
- Drawing with a custom mesh, and `design-single-mesh-class.md` itself.
- Changes to the content of the engine's shaders (`design-batcher-copies.md`).
- Several deployed targets that build at the same time: two `dotnet build` runs would share the `obj/` folder of the SDK. A comment at `orc_deploy` says how to order them.
- Raising the CMake minimum of 3.25.

## Tasks

| NN | Title | Effort | Blocked by |
| :--- | :--- | :--- | :--- |
| 01 | Random, Logger and StringViewHash without leftovers | low | none |
| 02 | Build and platform macros live only in Platform.hpp | medium | none |
| 03 | Build against the newest .NET 10 host pack | medium | 02 |
| 04 | Shaders in the engine and orc_deploy on every build | high | 03 |
| 05 | FindFMOD, presets, link visibility and README requirements | medium | 04 |
| 06 | Config cleanup and shader Manifest for games | medium | 04 |
| 07 | A game includes the engine as a subfolder | medium | 05, 06 |
