# 02 · Build and platform macros live only in Platform.hpp

Session: engine-deployment · Effort: medium · Blocked by: none

## Why

CMake and `Platform.hpp` both detect the platform, `ORC_RELEASE` only defines an empty macro, and nothing reads `ORC_DEBUG_ASSERTS`. A new platform would have to be added in two places. `Orc.hpp` repeats headers that `Core.hpp` already includes.

## Read first

- `OrcEngine/include/Orc/Core/Platform.hpp` lines 1-33 (edit): all macros
- `CMakeLists.txt` lines 140-149 (edit): `target_compile_definitions`
- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 1-42 (edit): includes, `ORC_DEBUG`, `ORC_PLATFORM_WINDOWS`
- `OrcEngine/source/Orc/Script/Scripting.cpp` lines 1-34 (edit): includes, `ORC_PLATFORM_WINDOWS`
- `OrcEngine/include/Orc/Orc.hpp` lines 1-46 (edit): the list of includes
- `CODING_STANDARDS.md` lines 109-130 (edit): `ORC_DEBUG_ASSERTS`, umbrella header, "No Legacy Cruft"
- `agents/docs/core.md` lines 40-43 (edit): the Build rules
- `agents/docs/build.md` line 26 (edit): the macros

## Callers

- `ORC_RELEASE`: `Platform.hpp:31`, `CMakeLists.txt:145`; docs `core.md:42`, `build.md:26`.
- `ORC_DEBUG_ASSERTS`: `Platform.hpp:18`; docs `CODING_STANDARDS.md:110`, `core.md:42`.
- `ORC_PLATFORM_WINDOWS`, `ORC_PLATFORM_LINUX`: `Platform.hpp`, `CMakeLists.txt:146-147`, `Engine.cpp:38`, `Scripting.cpp:16`; docs `build.md:26`. The demo uses none.
- `ORC_DEBUGBREAK`: `Debug.hpp:12`, which includes `Platform.hpp`.
- `Core.hpp` includes all ten headers of `OrcEngine/include/Orc/Core/`, so `Orc.hpp` loses nothing.

## Change

- `Platform.hpp`: drop the outer `!defined(...)` guard and `ORC_DEBUG_ASSERTS`. `ORC_DEBUGBREAK()` is the break in `#ifdef ORC_DEBUG`, and empty in its `#else`. Trap: today it is empty only under `ORC_RELEASE`; without the `#else`, a Release build does not compile.
- `CMakeLists.txt`: the definitions `ORC_RELEASE`, `ORC_PLATFORM_WINDOWS` and `ORC_PLATFORM_LINUX` go. `ORC_DEBUG` and `FMT_USE_OPTIMIZE_PRAGMA=0` stay `PUBLIC`. Adapt the comment above.
- `Engine.cpp` and `Scripting.cpp`: include `Core/Platform.hpp` directly, because they use its macros. In `Scripting.cpp` it must come before line 16.
- `Orc.hpp`: remove the `Core/` lines except `Core/Core.hpp` (Clock, Debug, Logger, Random, StringViewHash, Rect).
- `CODING_STANDARDS.md`:
  - Line 110: the text in brackets names `ORC_DEBUG`.
  - Line 128: a new public header goes into `Orc.hpp`; one in `Core/` goes into `Core.hpp` instead.
  - Line 130 ("No Legacy Cruft"): add the exception: the set of vector aliases in `Types.hpp` is complete on purpose, for games; an unused one is not dead code.
- `core.md:42-43` and `build.md:26`: `ORC_DEBUG` comes from CMake and is public so that a game agrees with the engine; its absence means release. `Platform.hpp` alone detects the platform; a file that uses its macros includes it. A new Core header goes into `Core.hpp` only.

## Tests

- **releaseBuildCompiles**: `uv run --no-project scripts/build.py windows-release` exits with 0 without a warning. Only this compiles the empty `ORC_DEBUGBREAK()`. It is a new build folder: vcpkg installs its packages first, and FMOD is found through the environment variable `FMOD_ROOT`. When the shell does not have it, pass on the value of the user's environment variable; do not change that variable.
- **startLogIsUnchanged**: after `ai.py verify`, `build/windows-debug/logs/TestProject.log` still has `OS: Windows (x64)` and `Build Configuration: Debug`.

## Done when

- A search for `ORC_RELEASE|ORC_DEBUG_ASSERTS` outside `agents/backlog`, `agents/sessions` and `agents/scratch` finds nothing.
- `CMakeLists.txt` does not contain `ORC_PLATFORM_`.
- `grep -n "complete on purpose" CODING_STANDARDS.md` finds exactly one line: the bullet "No Legacy Cruft", which names the vector aliases in `Types.hpp`.
- `Orc.hpp` has exactly one `Core/` include.
- `ai.py verify` exits with 0.

## Test filter

none

## Out of scope

- `OrcPch.hpp`, and the other parts of `CMakeLists.txt` (tasks 03 to 05 and 07).

## Stop if

- The Release build fails for a reason that this task did not cause.
- `FMOD_ROOT` is set nowhere: say so; never install or move FMOD.
