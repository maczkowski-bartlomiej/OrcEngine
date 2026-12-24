# 07 · A game includes the engine as a subfolder

Session: engine-deployment · Effort: medium · Blocked by: 05, 06

## Why

The next goal is a game in its own repository. It adds the engine with `add_subdirectory`, for example as a Git submodule. Today that would also build the demo, the game would not get C++20, and nothing explains the setup.

## Read first

- `CMakeLists.txt` lines 1-20 (edit): the vcpkg fallback, `project`, `ORC_BUILD_TEST_PROJECT`, `CMAKE_CXX_STANDARD`
- `CMakeLists.txt` lines 111-155 (edit): the target `OrcEngine` (line numbers before tasks 02 to 05)
- `cmake/OrcDeploy.cmake` lines 1-100 (read): `orc_deploy`
- `README.md` lines 117-173 (edit): "Configure and build" and "Run"; the new section
- `scripts/build.py` lines 17-64 (read): `visual_studio_environment()`, for the trial
- `TestProject/source/main.cpp` lines 1-44 (read): the two functions a game defines
- `TestProject/TestProject.Scripts/TestProject.Scripts.csproj` lines 1-15 (read): the reference to the SDK project
- `agents/docs/build.md` lines 1-34 (edit): Purpose, Relationships and Rules

## Callers

- `ORC_BUILD_TEST_PROJECT`: `CMakeLists.txt`, `README.md:155`, `build.md:30` as it was before task 04. No script sets it.

## Change

- `CMakeLists.txt`:
  - The default of `ORC_BUILD_TEST_PROJECT` is `${PROJECT_IS_TOP_LEVEL}`.
  - `target_compile_features(OrcEngine PUBLIC cxx_std_20)`, with a comment: `CMAKE_CXX_STANDARD` holds only for this folder, and a game compiles the engine's headers. The three `CMAKE_CXX_*` lines stay for the engine and the demo.
- `README.md`, line 155: the demo is built by default only when the engine is the top-level project.
- `README.md`, new section "Use the engine in a game" after "Run":
  - The layout: the game's repository with the engine in `engine/`, for example a submodule. The game compiles the engine itself and can debug and change it.
  - The `CMakeLists.txt` of a game, complete: `cmake_minimum_required(VERSION 3.25)`, `project(MyGame LANGUAGES CXX)`, `add_subdirectory(engine)`, `add_executable`, `target_link_libraries(MyGame PRIVATE OrcEngine)`, `orc_deploy(MyGame SCRIPTS MyGame.Scripts/MyGame.Scripts.csproj ASSETS assets)`; which arguments are optional and what is always deployed.
  - vcpkg: the game's own preset sets the toolchain file, because the engine's presets are not used. vcpkg reads only the game's `vcpkg.json`: the game lists the engine's packages there, or sets the cache variable `VCPKG_MANIFEST_DIR` to the engine's folder.
  - The scripts project references `engine/OrcEngine.Scripting/OrcEngine.Scripting.csproj`.
  - The code: `orc::getEngineConfig` and `orc::onEngineStart`; `scriptAssemblyPath` names the script DLL; `shadersPath` is only for a game with its own shaders. The engine loads the Manifests `assets/fonts.xml`, `assets/textures.xml` and `assets/animations.xml` and the two Master banks; a missing file ends the game, an empty Manifest does not.
  - The game runs in the folder of its executable. It never saves files in `assets/` or `shaders/` there, because each build makes them equal to their source.
- `build.md`: a rule with its reason: a game uses the engine as a subfolder, without install or export rules, so that it can debug and change the engine. For that, `orc_deploy` uses only global targets and cache variables, `OrcEngine` passes on C++20, and the demo is off unless the engine is the top level. vcpkg reads only the top-level `vcpkg.json`.

## Tests

One trial in `agents/scratch/tiny-game/`, not committed: a `CMakeLists.txt` as in the README, but with `add_subdirectory(<engine root> engine)`, because the engine lies outside of it; one `main.cpp` that includes `<Orc/Orc.hpp>` and defines the two functions; a scripts project with one `Orc.Script`; a folder `assets/` with a small file. It must not set `CMAKE_CXX_STANDARD`.

A Python script next to it configures and builds: it imports `visual_studio_environment` from `scripts/build.py`, sets `FMOD_ROOT` from the user's environment variable when the shell lacks it, and passes `-G Ninja`, `CMAKE_BUILD_TYPE=Debug`, `CMAKE_EXPORT_COMPILE_COMMANDS=ON`, the toolchain file from `VCPKG_ROOT` of that environment, `VCPKG_TARGET_TRIPLET=x64-windows` and `VCPKG_MANIFEST_DIR=<engine root>`. This is also the only fresh search for FMOD after task 05.

- **gameWithScriptsAndAssets**: builds. Next to the game's executable: `fmod.dll`, `fmodstudio.dll`, `nethost.dll`, `shaders/composite2d.vert.glsl` and `.frag.glsl`, `OrcEngine.Scripting.dll`, `.deps.json` and `.runtimeconfig.json`, the DLL of the scripts project, and the file under `assets/`.
- **gameWithoutOptions**: `orc_deploy(<target>)` alone, in a second build folder: the same files without the script DLL and `assets/`.
- **gameGetsCpp20**: both compile although the trial does not set a C++ standard. `compile_commands.json` has `-std:c++20` for the game's `main.cpp`.
- **layerContextHasShaders**: `onEngineStart` in the trial's `main.cpp` calls `engine.getLayerContext().shaderResources.getResource("any_name")`. It compiles and links; the trial is never started, so the name does not matter.
- **engineLinksImguiPublicly**: the trial's `CMakeLists.txt` prints the property `INTERFACE_LINK_LIBRARIES` of `OrcEngine` (`get_target_property`, `message(STATUS ...)`). It has `imgui::imgui` as it is, and `FMOD::Studio` and `FMOD::Core` only inside `$<LINK_ONLY:...>`. That `main.cpp` compiles with `Orc/Orc.hpp`, which includes `imgui.h`, does not prove this: vcpkg puts all headers in one folder, so it would also compile with ImGui as `PRIVATE`.
- **demoIsOffInAGame**: the trial's `CMakeCache.txt` has `ORC_BUILD_TEST_PROJECT` off, and there is no `TestProject.exe`. In a fresh configure of the engine itself, the default is on; the existing `build/windows-debug` only shows its cached value.
- **assetEditIsDeployed**: change the file in the trial's `assets/` and build again: the copy changes and the executable is not linked again.

Do not start the trial game: it would open a window. The report lists every deployed file. Afterwards delete `agents/scratch/tiny-game/`.

## Done when

- The seven checks pass and the report has the list of files.
- Every command and name in the README section is the one that the trial used.
- `grep -n "never saves" README.md` finds one line, in the section "Use the engine in a game": a game never saves its own files in `assets/` or `shaders/`, and its own shaders live under `assets/`.
- `ai.py docs` exits with 0: it also checks the size of every card. Shorten a card that is over 4096 bytes.
- `ai.py verify` exits with 0.

## Test filter

none

## Out of scope

- A committed example game, install or export rules, a preset for games.

## Stop if

- The trial needs a change to `orc_deploy` that the demo cannot use as well.
- The trial needs a variable or a target that only the engine's folder can see and that is not in the cache.
- vcpkg wants to update itself or a tool. Never install or update vcpkg, FMOD, Visual Studio or .NET.
