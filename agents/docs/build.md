# build

## Purpose

CMake builds the static library `OrcEngine`, the demo `TestProject` and its C# assemblies, on Windows and Linux, x64 (`CMakeLists.txt`).

## Key types

- `CMakeLists.txt`: targets, dependencies.
- `cmake/OrcDeploy.cmake`: `orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])` puts the runtime files next to the executable.
- `cmake/OrcMirrorDirectory.cmake`: the script that makes one folder equal to another; `orc_deploy` runs it.
- `cmake/OrcDotNet.cmake`: finds `dotnet` (`DOTNET_EXECUTABLE`) and the host pack; target `DotNet::Nethost` has the library, its runtime file and the hosting headers.
- `CMakePresets.json`: `windows-`/`linux-` `debug`/`release`; Ninja, output in "build/<preset>/".
- `cmake/FindFMOD.cmake`, `cmake/OrcWarnings.cmake`, `vcpkg.json` (pinned by `builtin-baseline`).
- Tests: none; running the demo is the only check.

## Relationships

- Run `cmake --preset <name>`, `cmake --build --preset <name>`, then `TestProject` from "build/<preset>/" (`CMakePresets.json`, `README.md`).
- Needs CMake 3.25, Ninja, a C++20 compiler, vcpkg, FMOD (`README.md`) and the .NET 10 SDK, which the README does not mention (`CMakeLists.txt`). Presets name no compiler: on Windows start from an x64 Visual Studio developer shell (`CMakePresets.json`), or run `scripts/build.py`, which loads that environment itself.
- vcpkg: presets require `VCPKG_ROOT` (`CMakePresets.json`). Without a preset: a given toolchain file, `VCPKG_ROOT`, then "$HOME/vcpkg" (`CMakeLists.txt`).
- FMOD (manual install): `FMOD_ROOT` variable or environment, then default folders; missing is fatal (`cmake/FindFMOD.cmake`).
- .NET: `dotnet` is `DOTNET_EXECUTABLE` when set, else searched in `DOTNET_ROOT`, "%ProgramFiles%/dotnet", "/usr/share/dotnet", the Rider and CLion copies, "/usr/bin", "/usr/local/bin"; missing is fatal. The host packs come from the folder of that `dotnet`, symlinks resolved (`cmake/OrcDotNet.cmake`).

## Rules

- A new dependency goes in `vcpkg.json`, then `find_package` and `target_link_libraries` (`CMakeLists.txt`). `PRIVATE` unless a public header includes it, so consumers do not depend on it.
- `OrcEngine/include/Orc/Graphics/Gui.hpp` includes ImGui, which is linked `PRIVATE` (`CMakeLists.txt`): consumers find the header only because vcpkg puts all packages in one include folder.
- CMake defines `ORC_DEBUG` for config Debug only; its absence means release. It is `PUBLIC` so that a game agrees with the engine, as is MSVC `/Zc:preprocessor` for `__VA_OPT__` (`CMakeLists.txt`). CMake sets no platform macro: `OrcEngine/include/Orc/Core/Platform.hpp` alone detects the platform.
- C++ warnings (`/W4`, `-Wall -Wextra`) are not errors (`cmake/OrcWarnings.cmake`); C# warnings are (`OrcEngine.Scripting/OrcEngine.Scripting.csproj`).
- `OrcEngine/include/Orc/OrcPch.hpp` is precompiled for the engine only (`CMakeLists.txt`).
- Globs use `CONFIGURE_DEPENDS`: new `.cpp`, `.hpp`, `.inl` under the globbed folders are picked up by the next build (`CMakeLists.txt`).
- `orc_deploy` runs on every build of its target, also when nothing relinks. It always deploys the FMOD libraries, on Windows `nethost.dll`, the shaders of `OrcEngine/shaders/` and the C# SDK; with `ASSETS` also that folder, as "assets/"; with `SCRIPTS` also the C# project of the game (`cmake/OrcDeploy.cmake`).
- One `dotnet build` per deployed target, as Debug for config Debug and as Release for any other. The `SCRIPTS` project must reference the SDK project, which is then built only through it. Two deployed targets in one build need `add_dependencies` between their `Deploy` targets, because both build the SDK in the same "obj/" (`cmake/OrcDeploy.cmake`).
- A game never saves its own files in "assets/" or "shaders/" next to the executable: each build makes them equal to their source and deletes the rest. Its own shaders live under "assets/", because "shaders/" belongs to the engine (`cmake/OrcMirrorDirectory.cmake`).
- Linux: FMOD is copied under its soname and found through RPATH "$ORIGIN" (`cmake/OrcDeploy.cmake`); Windows needs the FMOD DLLs found at configure (`cmake/FindFMOD.cmake`).
- The engine builds against the highest 10.x host pack, never another major version, because the C# projects target .NET 10; no 10.x pack is fatal (`cmake/OrcDotNet.cmake`).
- The vcpkg fallback without a preset and the search for .NET inside Rider and CLion stay on purpose: removing either loses a feature (`CMakeLists.txt`, `cmake/OrcDotNet.cmake`).
- Never commit "build/", "bin/", "obj/", "logs/" (ignored by `.gitignore`), nor "vcpkg_installed/" or "cmake-build-debug/" (CLion), which it does not list.
