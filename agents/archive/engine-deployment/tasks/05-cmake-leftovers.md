# 05 · FindFMOD, presets, link visibility and README requirements

Session: engine-deployment · Effort: medium · Blocked by: 04

## Why

`FindFMOD.cmake` has 32-bit branches the project does not support and four nearly equal target blocks. The two base presets repeat each other. `Gui.hpp` is public and includes ImGui, which is linked `PRIVATE`, while FMOD is `PUBLIC` although no public header includes it. The README allows compilers that nobody tests.

## Read first

- `cmake/FindFMOD.cmake` lines 1-196 (edit): the whole file
- `CMakePresets.json` lines 1-86 (edit): the presets
- `CMakeLists.txt` lines 111-138 (edit): `target_link_libraries` of `OrcEngine` (line numbers before tasks 02 to 04)
- `README.md` lines 13-30 (edit): capabilities, planned features, requirements
- `agents/docs/build.md` lines 14-25 (edit): the requirements and the rules on dependencies and ImGui
- `agents/docs/audio.md` line 19 (edit): the word `PUBLIC`
- `cmake/OrcDeploy.cmake` lines 1-100 (read): it uses `FMOD::Core`, `FMOD::Studio` and, on Linux, their soname

## Callers

- `FMOD_CORE_SONAME`, `FMOD_STUDIO_SONAME`: only `FindFMOD.cmake` since task 04. Search again before you remove them.
- `FMOD::Core`, `FMOD::Studio`: `CMakeLists.txt` (`target_link_libraries`), `cmake/OrcDeploy.cmake`.
- FMOD headers: only `OrcEngine/source/Orc/Audio`; the public headers `Audio.hpp` and `Bus.hpp` forward-declare the types. The demo includes none.
- `imgui.h`: `OrcEngine/include/Orc/Graphics/Gui.hpp:3`, `TestProject/source/DemoUtilities.cpp:15`.
- Preset names: `scripts/build.py`, `scripts/demo.py`, `README.md`. The four public names and the build presets stay.

## Change

- `FindFMOD.cmake`:
  - `_fmod_arch` is `x64` on Windows and `x86_64` on Linux, without a test of the pointer size. The hints stay, also those in "Program Files (x86)": the FMOD installer uses that folder for 64-bit too.
  - One list of required variables; Windows appends the two DLLs.
  - One loop over `Core` and `Studio` makes the targets: include folder for both systems; on Windows `IMPORTED_LOCATION` = DLL and `IMPORTED_IMPLIB` = library; on Linux `IMPORTED_LOCATION` = library and `IMPORTED_SONAME` = its soname. After it, `FMOD::Studio` links `FMOD::Core`. The targets stay `GLOBAL`, with the comment from task 04. Keep a guard against creating them twice.
  - The two `_SONAME` results go, also from the comment at the top; the soname is needed only on Linux, for the property.
  - Keep the names of the cache variables (`FMOD_CORE_LIBRARY` and so on): existing build folders have them, and a new search needs `FMOD_ROOT`, which not every shell has.
- `CMakePresets.json`: a hidden `base` holds `generator`, `binaryDir`, `toolchainFile` and `CMAKE_EXPORT_COMPILE_COMMANDS`. `linux-base` and `windows-base` inherit it and keep only their triplet and condition. Tried with CMake 4.3.1: `cacheVariables` of base and child are merged, and `${presetName}` is the name of the preset that was chosen.
- `CMakeLists.txt`: `imgui::imgui` moves to `PUBLIC`; `FMOD::Studio` and `FMOD::Core` move to `PRIVATE`.
- `README.md`: "C# Scripting" moves from the planned features to the capabilities. Requirements: GCC or Clang on Linux, MSVC on Windows; new: the .NET 10 SDK.
- `build.md`: the README names the .NET 10 SDK now; the rule on line 25 becomes: ImGui is `PUBLIC` because `Gui.hpp` includes it; FMOD is `PRIVATE`. `audio.md:19`: `PRIVATE`.

## Tests

- **presetsConfigure**: delete only `build/windows-debug/build.ninja` and run `ai.py build`: `scripts/build.py` then configures with the preset again. In `build/windows-debug/CMakeCache.txt`, the generator is Ninja, `VCPKG_TARGET_TRIPLET` is `x64-windows` and `CMAKE_BUILD_TYPE` is `Debug`; `compile_commands.json` exists.
- **fmodIsPrivate**: in `build/windows-debug/compile_commands.json`, the command for `TestProject/source/main.cpp` has no FMOD include folder.
- The Smoke Test runs the demo with the FMOD libraries that `orc_deploy` copied.

## Done when

- A search for `x86"|SIZEOF_VOID_P|_SONAME "` in `cmake/FindFMOD.cmake` finds only what sets `IMPORTED_SONAME`.
- `grep -c "add_library(" cmake/FindFMOD.cmake` prints 1: one loop makes both targets.
- `CMakePresets.json` has `toolchainFile` once.
- In `CMakeLists.txt`, `imgui::imgui` stands once, under `PUBLIC` in `target_link_libraries(OrcEngine ...)`; `FMOD::Studio` and `FMOD::Core` stand under `PRIVATE`. Task 07 checks from a game what `OrcEngine` passes on (**engineLinksImguiPublicly**).
- The README does not contain `MinGW`.
- `ai.py verify` exits with 0.

## Test filter

none

## Out of scope

- The vcpkg fallback in `CMakeLists.txt` lines 3-9: it stays.
- "Sprite animations" in the README's planned features.
- The README's sections "Configure and build" and "Run" (04, 07).

## Stop if

- The demo or the engine does not compile with FMOD as `PRIVATE`.
- The configure step looks for FMOD again and does not find it.
