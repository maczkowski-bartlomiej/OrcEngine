# build

## Purpose

CMake builds the static library `OrcEngine`, the demo `TestProject` and its C# assemblies, on Windows and Linux, x64 (`CMakeLists.txt`).

## Key types

- `CMakeLists.txt`: targets, dependencies, .NET discovery, deploy steps.
- `CMakePresets.json`: `windows-`/`linux-` `debug`/`release`; Ninja, output in "build/<preset>/".
- `cmake/FindFMOD.cmake`, `cmake/OrcWarnings.cmake`, `vcpkg.json` (pinned by `builtin-baseline`).
- Tests: none; running the demo is the only check.

## Relationships

- Run `cmake --preset <name>`, `cmake --build --preset <name>`, then `TestProject` from "build/<preset>/" (`CMakePresets.json`, `README.md`).
- Needs CMake 3.25, Ninja, a C++20 compiler, vcpkg, FMOD (`README.md`) and the .NET 10 SDK, which the README does not mention (`CMakeLists.txt`). Presets name no compiler: on Windows start from an x64 Visual Studio developer shell (`CMakePresets.json`), or run `scripts/build.py`, which loads that environment itself.
- vcpkg: presets require `VCPKG_ROOT` (`CMakePresets.json`). Without a preset: a given toolchain file, `VCPKG_ROOT`, then "$HOME/vcpkg" (`CMakeLists.txt`).
- FMOD (manual install): `FMOD_ROOT` variable or environment, then default folders; missing is fatal (`cmake/FindFMOD.cmake`).
- .NET: `DOTNET_ROOT`, then "%ProgramFiles%/dotnet" on Windows, else "/usr/share/dotnet" or JetBrains copies. Missing `dotnet` is fatal (`CMakeLists.txt`).

## Rules

- A new dependency goes in `vcpkg.json`, then `find_package` and `target_link_libraries` (`CMakeLists.txt`). `PRIVATE` unless a public header includes it, so consumers do not depend on it.
- `OrcEngine/include/Orc/Graphics/Gui.hpp` includes ImGui, which is linked `PRIVATE` (`CMakeLists.txt`): consumers find the header only because vcpkg puts all packages in one include folder.
- CMake defines `ORC_DEBUG` for config Debug only; its absence means release. It is `PUBLIC` so that a game agrees with the engine, as is MSVC `/Zc:preprocessor` for `__VA_OPT__` (`CMakeLists.txt`). CMake sets no platform macro: `OrcEngine/include/Orc/Core/Platform.hpp` alone detects the platform.
- C++ warnings (`/W4`, `-Wall -Wextra`) are not errors (`cmake/OrcWarnings.cmake`); C# warnings are (`OrcEngine.Scripting/OrcEngine.Scripting.csproj`).
- `OrcEngine/include/Orc/OrcPch.hpp` is precompiled for the engine only (`CMakeLists.txt`).
- Globs use `CONFIGURE_DEPENDS`: new `.cpp`, `.hpp`, `.inl` under the globbed folders are picked up by the next build (`CMakeLists.txt`).
- C# builds through target `TestProjectScripts` on every build, config as `-c`, output beside the executable. The SDK comes in as a project reference (`CMakeLists.txt`, `TestProject/TestProject.Scripts/TestProject.Scripts.csproj`). `ORC_BUILD_TEST_PROJECT=OFF` skips it.
- Post-build copies FMOD libraries, `nethost.dll` (Windows only), `TestProject/assets/`, `TestProject/shaders/`, only when the executable relinks (`CMakeLists.txt`).
- Linux: FMOD is copied under its soname and found through RPATH "$ORIGIN"; Windows needs the FMOD DLLs found at configure (`CMakeLists.txt`, `cmake/FindFMOD.cmake`).
- The vcpkg fallback without a preset and the search for .NET inside Rider and CLion stay on purpose: removing either loses a feature (`CMakeLists.txt`).
- Never commit "build/", "bin/", "obj/", "logs/" (ignored by `.gitignore`), nor "vcpkg_installed/" or "cmake-build-debug/" (CLion), which it does not list.
