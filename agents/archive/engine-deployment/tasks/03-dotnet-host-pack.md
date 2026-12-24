# 03 · Build against the newest .NET 10 host pack

Session: engine-deployment · Effort: medium · Blocked by: 02

## Why

CMake sorts the installed host packs as text and takes the last one. The projects target .NET 10, but this machine builds against 11.0.1, and "9" would win over "10". A missing pack does not stop the configure step. The list of folders where `dotnet` may be is written twice.

## Read first

Line numbers of `CMakeLists.txt` are those before task 02, which removes three lines after line 140.

- `CMakeLists.txt` lines 37-138 (edit): the .NET part, `target_include_directories` and `target_link_libraries` of `OrcEngine`
- `CMakeLists.txt` lines 173-207 (edit): `DOTNET_EXECUTABLE` in `TestProjectScripts`, `NETHOST_DLL` in the post-build step
- `cmake/OrcWarnings.cmake` lines 1-8 (read): the shape of a module of the engine
- `OrcEngine/source/Orc/Script/Scripting.cpp` lines 8-14 (read): the three headers from the pack
- `agents/docs/build.md` lines 9-20 (edit): Key types and the .NET line

## Callers

- `DOTNET_HOST_INC`: `CMakeLists.txt:66,121`. `NETHOST_LIB`: `:71,137`. `NETHOST_DLL`: `:78,204`.
- `DOTNET_EXECUTABLE`: `:84,97,175`. It keeps its name and stays in the cache.
- `_DOTNET_ROOT`, `_DOTNET_RID`, `_DOTNET_PACK_NATIVE_DIRS`: only `:41-90`.
- No script and no other CMake file reads any of them.

## Change

- New `cmake/OrcDotNet.cmake`, included from `CMakeLists.txt` in place of lines 40-99:
  1. `find_program(DOTNET_EXECUTABLE NAMES dotnet HINTS ...)` with the only list of folders, in today's order: `$ENV{DOTNET_ROOT}`, `$ENV{ProgramFiles}/dotnet`, `/usr/share/dotnet`, the Rider copy, the CLion copy, `/usr/bin`, `/usr/local/bin`. Not found stays fatal with today's message.
  2. The root is the folder of `file(REAL_PATH "${DOTNET_EXECUTABLE}" ...)`: `/usr/bin/dotnet` is often a symlink.
  3. List the folders `[0-9]*` in `<root>/packs/Microsoft.NETCore.App.Host.<rid>` (`win-x64` or `linux-x64`), sort them with `list(SORT ... COMPARE NATURAL ORDER DESCENDING)`, and keep those that match `^10\\.`. The first one wins.
  4. None left: `message(FATAL_ERROR ...)` with the folder searched, all versions found (or "none") and what to do: install the .NET 10 SDK, or set `DOTNET_EXECUTABLE` to the `dotnet` of another installation.
  5. In `<pack>/runtimes/<rid>/native`: `find_library(<name> NAMES nethost PATHS <native> NO_CACHE NO_DEFAULT_PATH REQUIRED)`. Use a name other than `NETHOST_LIB`: an existing build folder has that one in its cache with the 11.0.1 path, and `NO_CACHE` does not help against it.
  6. `add_library(DotNet::Nethost SHARED IMPORTED GLOBAL)` with `INTERFACE_INCLUDE_DIRECTORIES` = the native folder. Windows: `IMPORTED_IMPLIB` = the library found, `IMPORTED_LOCATION` = `nethost.dll` in the same folder, fatal when it is missing. Linux: `IMPORTED_LOCATION` = the library found. Comment on `GLOBAL`: a game that includes the engine as a subfolder must see the target too.
- `CMakeLists.txt`: `OrcEngine` links `DotNet::Nethost` as `PRIVATE` in place of `${NETHOST_LIB}`, and loses `"${DOTNET_HOST_INC}"` (the include folder of an imported target is a system one already). The post-build step copies `"$<TARGET_FILE:DotNet::Nethost>"` in place of `"${NETHOST_DLL}"`; task 04 moves that step.
- `build.md`: add the module to Key types. The .NET line: where `dotnet` is searched, that the packs come from the folder of that `dotnet`, and as a rule: the highest 10.x host pack, never another major version, because the C# projects target .NET 10; none is fatal.

The search, the choice and the message were tried with CMake 4.3.1 in a project with `LANGUAGES NONE`; on Linux nothing was run. That the Linux pack has `libnethost.so` in the same folder is unverified; `find_library` also takes `libnethost.a`.

## Tests

Trials in `agents/scratch/host-pack/`, not committed: a `CMakeLists.txt` with `project(trial LANGUAGES NONE)` that includes `cmake/OrcDotNet.cmake`, and fake roots that hold a copy of `dotnet.exe` and `packs/Microsoft.NETCore.App.Host.win-x64/<version>/runtimes/win-x64/native` with the `nethost.*`, `hostfxr.h` and `coreclr_delegates.h` of the installed pack. Configure with `-G Ninja -DDOTNET_EXECUTABLE=<fake root>/dotnet.exe`. `cmake.exe` and `ninja.exe` are on the PATH that `visual_studio_environment()` of `scripts/build.py` returns.

- **highestTenWins**: packs 9.0.4, 10.0.9, 10.0.16 and 11.0.1: takes 10.0.16.
- **noTenStops**: packs 9.0.4 and 11.0.1: the configure step fails; the message has the folder, both versions and "Install the .NET 10 SDK".
- **noPackStops**: no `packs` folder: fails, and the message says that no version was found.
- **oldCacheMoves**: `build/windows-debug` has 11.0.1 in its cache. After `ai.py build` in that same folder, without deleting anything, `build/windows-debug/nethost.dll` has the same bytes as the `nethost.dll` of the 10.0.16 pack, and `build.ninja` does not name `11.0.1`.

## Done when

- The four trials pass and the report lists them.
- A search for `DOTNET_HOST_INC|NETHOST_LIB|NETHOST_DLL|_DOTNET_ROOT` in `CMakeLists.txt` and `cmake/` finds nothing.
- The JetBrains paths are each written once.
- `ai.py verify` exits with 0.

## Test filter

none

## Out of scope

- `orc_deploy` (04), and the README's requirement of the .NET 10 SDK (05).
- The search for `hostfxr` at run time.

## Stop if

- The 10.0.16 pack is gone from this machine. Never install or change .NET.
- The demo does not start with the 10.x `nethost.dll`.
