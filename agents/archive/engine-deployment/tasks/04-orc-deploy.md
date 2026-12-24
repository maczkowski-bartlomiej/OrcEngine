# 04 · Shaders in the engine and orc_deploy on every build

Session: engine-deployment · Effort: high · Blocked by: 03

## Why

The engine needs its shaders, the FMOD libraries, `nethost.dll` and the C# SDK next to the executable, but only the demo's CMake code copies them, and the shaders live in the demo. The copy runs only when the executable relinks, so an edit to a shader alone is not tested.

## Read first

Line numbers of `CMakeLists.txt` are those before tasks 02 and 03; look for the section `TestProject`.

- `CMakeLists.txt` lines 158-208 (edit): `TestProject`, `TestProjectScripts`, the RPATH, the post-build step
- `cmake/FindFMOD.cmake` lines 130-196 (edit): the four `add_library(... SHARED IMPORTED)` lines
- `README.md` lines 157-160 (edit): the sentence on the copied files
- `agents/docs/build.md` lines 9-34 (edit): Key types and the rules on C#, post-build and Linux
- `agents/docs/rendering.md` lines 22-36 (edit): the shader paths and the copy rule
- `agents/docs/test-project.md` lines 38-40 (edit): the copy rule
- `agents/backlog/design-batcher-copies.md` lines 16-24 (edit): two paths

## Callers

- `TestProject/shaders`: `CMakeLists.txt:201`; docs `agents/docs/README.md:10`, `architecture.md:25`, `drawables.md:18,28`, `rendering.md:24,26,28,35,36`, `scripting-sdk.md:31`, `build.md:31`; `agents/backlog/design-batcher-copies.md:22,23`.
- `TestProjectScripts`: `CMakeLists.txt:174,181`, `build.md:30`.
- The post-build copy: `README.md:159`, `build.md:31`, `rendering.md:35`, `test-project.md:40`, `audio.md:19,28`, `architecture.md:25`, `scripting-interop.md:21`.
- `FMOD_CORE_SONAME`, `FMOD_STUDIO_SONAME`: `CMakeLists.txt:193,196`. After this task only `FindFMOD.cmake` uses them; task 05 removes them as a result.
- `Renderer.cpp:21` loads `shaders/...` from the working directory: no change.

## Change

- Move with `git mv`: `TestProject/shaders/composite2d.vert.glsl` and `composite2d.frag.glsl` to `OrcEngine/shaders/`. The content stays.
- `cmake/FindFMOD.cmake`: only add `GLOBAL` to the four `add_library` lines, with a comment: a game that includes the engine as a subfolder must see the targets, because `orc_deploy` runs in the game's folder. Task 05 owns the rest of the file.
- New `cmake/OrcMirrorDirectory.cmake`, run with `cmake -DSOURCE=<dir> -DDESTINATION=<dir> -P`. It makes the destination equal to the source:
  1. Fatal, before anything is deleted, when `SOURCE` is not a directory or `DESTINATION` is empty.
  2. `file(GLOB_RECURSE ... LIST_DIRECTORIES true RELATIVE ...)` on both; `file(REMOVE_RECURSE)` for each deployed path that the source does not have. Removing comes first: on Windows a file renamed only in its case would otherwise keep the old name.
  3. `file(COPY "${SOURCE}/" DESTINATION "${DESTINATION}")`, which skips files with the same timestamp.
  Comment: `copy_directory_if_different` needs CMake 3.26 and deletes nothing.
- New `cmake/OrcDeploy.cmake`, included from `CMakeLists.txt`, with `orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])`:
  - `cmake_parse_arguments(PARSE_ARGV 1 ...)`; an unknown argument or a keyword without a value is fatal.
  - `SCRIPTS` and `ASSETS` may be relative to the caller's folder (`cmake_path(ABSOLUTE_PATH ... NORMALIZE)`); a missing file or folder is fatal at configure time.
  - The function runs in the scope of the game, so it must not read normal variables of the engine's folder. It takes the engine's folder from `CMAKE_CURRENT_FUNCTION_LIST_DIR`, and otherwise uses only the global targets `FMOD::Core`, `FMOD::Studio`, `DotNet::Nethost` and the cache variable `DOTNET_EXECUTABLE`.
  - `add_custom_target(<target>Deploy ...)` with `VERBATIM`, and `add_dependencies(<target> <target>Deploy)`: a custom target runs on every build, also when only the game's target is built. Into `$<TARGET_FILE_DIR:<target>>`, in this order:
    1. `cmake -E make_directory`, because the folder may not exist before the first link;
    2. `copy_if_different` for both FMOD libraries: on Windows under `$<TARGET_FILE_NAME:...>`, on Linux under `$<TARGET_SONAME_FILE_NAME:...>` (the loader looks for the soname; CMake refuses this expression on Windows);
    3. on Windows `nethost.dll` (`$<TARGET_FILE:DotNet::Nethost>`);
    4. the mirror of `OrcEngine/shaders` to `shaders/`;
    5. with `ASSETS`, the mirror to `assets/`, whatever the source folder is called;
    6. one `dotnet build <csproj> -c $<IF:$<CONFIG:Debug>,Debug,Release> -o <dir>`: the `SCRIPTS` project, which brings the SDK as its project reference, or without `SCRIPTS` the SDK project `OrcEngine.Scripting/OrcEngine.Scripting.csproj` itself. Never both: they share the SDK's `obj/`.
  - Linux: append `$ORIGIN` to the target's `BUILD_RPATH`.
  - A comment above the function: what is always deployed and what is optional; that the scripts project must reference the SDK project; that two deployed targets in one build need `add_dependencies` between their `Deploy` targets, because both build the SDK.
- `CMakeLists.txt`: `TestProjectScripts`, the RPATH block and the post-build step go. In their place: `orc_deploy(TestProject SCRIPTS TestProject/TestProject.Scripts/TestProject.Scripts.csproj ASSETS TestProject/assets)`.
- `README.md:159`: each build makes `assets/` and `shaders/` next to the executable equal to their source folders and deploys the FMOD libraries, `nethost.dll`, the C# SDK and the scripts. Task 05 owns lines 13-30, task 07 owns line 155 and the new section.
- Docs:
  - `TestProject/shaders/` becomes `OrcEngine/shaders/` in the places listed under Callers, the backlog file included.
  - `build.md`: the new modules in Key types; replace the rules on lines 30 to 32 with what `orc_deploy` deploys, that it runs on every build, and the hard-to-reverse rule: a game never saves its own files in `assets/` or `shaders/`, because each build makes them equal to their source; its own shaders live under `assets/`, because `shaders/` belongs to the engine.
  - `rendering.md:35`, `test-project.md:40`, `audio.md:19,28`, `architecture.md:25`, `scripting-interop.md:21`: say what is true now. In `audio.md:19` leave the word `PUBLIC`; task 05 changes it.
  - `ai.py finish` allows 4096 bytes per card. `scripting-interop.md` (4088) and `test-project.md` (4089) must not grow.

A stub of the function and the mirror was tried with CMake 4.3.1 on Windows, called from a parent folder: it deploys on every build, removes stale files, and with `CMAKE_SYSTEM_NAME=Linux` the generated copy goes to `libfmod.so.14`. `dotnet build` of the SDK project alone gives the same five `OrcEngine.Scripting.*` files as today.

## Tests

The Smoke Test covers the deployed set of the demo. Checks by hand, each named in the report:

- **shaderEditIsDeployed**: after a full build, add a comment line to `OrcEngine/shaders/composite2d.frag.glsl`, run `ai.py build`: `build/windows-debug/shaders/composite2d.frag.glsl` has the line, and the time of `TestProject.exe` did not change. Revert the edit and build again.
- **staleFilesAreGone**: `build/windows-debug/assets/animations/player.xml` and `assets/fonts/copperplate.ttf` exist before this task and are not in the repository; after `ai.py build` they are gone.
- **mirrorFollowsSource** (the script alone, on two folders in `agents/scratch/`): a new, a changed, a deleted and a renamed file, a file renamed only in its case, a deleted folder, and an empty source each give equal folders.
- **mirrorRefusesWrongSource**: a `SOURCE` that does not exist fails and leaves the destination as it was.
- **wrongArgumentStops**: `orc_deploy(TestProject ASSETS missing)` stops the configure step and names the folder. Revert it.

Do not change a file in `TestProject/assets` for these checks.

## Done when

- `TestProject/shaders` is gone; a search for `TestProject/shaders` outside `agents/sessions`, `agents/scratch`, `agents/archive` and `agents/backlog/design-runtime-deployment.md` finds nothing.
- Linux RPATH, checked by reading only, because nothing runs on Linux here: `grep -n "BUILD_RPATH" cmake/OrcDeploy.cmake` finds one line, in the branch that is not Windows, and it appends `$ORIGIN` to the property of the target. The report says that this was read and not run.
- `grep -nE "^#.*add_dependencies" cmake/OrcDeploy.cmake` finds the comment on how to order two deployed targets.
- `grep -n "never saves" agents/docs/build.md` finds one line: a game never saves its own files in `assets/` or `shaders/`, and its own shaders live under `assets/`.
- A search for `POST_BUILD|TestProjectScripts` in `CMakeLists.txt`, `cmake/` and `agents/docs` finds nothing.
- `ai.py verify` exits with 0; no Reference Picture changed.

## Test filter

none

## Out of scope

- The content of the shaders; install rules; the rest of `FindFMOD.cmake` (05); the game's setup and the trial game (07).

## Stop if

- A picture differs from its Reference Picture. Never approve one.
- The build folder misses one of the five `OrcEngine.Scripting.*` files.
- A stale file cannot be deleted because a `TestProject.exe` that you did not start is running: ask the human to close it.
