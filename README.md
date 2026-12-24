# OrcEngine

OrcEngine is a C++20 game engine project with a demo application in `TestProject`.

## Screenshots

![OrcEngine screenshot 1](docs/1.png)

![OrcEngine screenshot 2](docs/2.png)

![OrcEngine screenshot 3](docs/3.png)

## Engine capabilities
- Logging
- Batch rendering of: sprites, text, basic shapes
- FMOD integration
- C# Scripting

## Planned features
- Sprite animations

## Requirements

Supported platforms: **Linux** (x86_64) and **Windows** (x64).

- CMake 3.25 or newer
- Ninja
- A C++20 compiler (GCC or Clang on Linux, MSVC on Windows)
- [.NET 10 SDK](https://dotnet.microsoft.com/download/dotnet/10.0)
- [vcpkg](https://github.com/microsoft/vcpkg) checkout
- [FMOD Engine](https://www.fmod.com/download) SDK for your platform

### System packages (Linux)

OpenGL comes from the system, and GLFW (built by vcpkg) needs the X11/Wayland development headers.

Debian/Ubuntu:

```bash
sudo apt install build-essential ninja-build pkg-config \
    libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
    libxkbcommon-dev libwayland-dev wayland-protocols
```

Arch Linux:

```bash
sudo pacman -S base-devel cmake ninja pkgconf \
    mesa libx11 libxrandr libxinerama libxcursor libxi \
    libxkbcommon wayland wayland-protocols
```

## Dependencies

### vcpkg

Set the environment variable `VCPKG_ROOT` to your vcpkg directory. Open-source dependencies are declared in `vcpkg.json` (manifest mode, pinned by `builtin-baseline`) and are installed automatically on the first configure:

- GLFW
- GLAD
- GLM
- fmt
- spdlog
- tinyxml2
- stb
- FreeType
- ImGui with GLFW and OpenGL3 bindings

### FMOD

FMOD cannot be distributed through vcpkg, so the SDK is installed manually. Download the FMOD Engine SDK and point `FMOD_ROOT` at the directory that contains `api/`:

**Linux layout:**

```text
<FMOD_ROOT>/api/core/inc/fmod.hpp
<FMOD_ROOT>/api/core/inc/fmod_common.h
<FMOD_ROOT>/api/studio/inc/fmod_studio.hpp
<FMOD_ROOT>/api/studio/inc/fmod_studio_common.h
<FMOD_ROOT>/api/core/lib/x86_64/libfmod.so
<FMOD_ROOT>/api/studio/lib/x86_64/libfmodstudio.so
```

**Windows layout (x64):**

```text
<FMOD_ROOT>/api/core/inc/fmod.hpp
<FMOD_ROOT>/api/core/inc/fmod_common.h
<FMOD_ROOT>/api/studio/inc/fmod_studio.hpp
<FMOD_ROOT>/api/studio/inc/fmod_studio_common.h
<FMOD_ROOT>/api/core/lib/x64/fmod_vc.lib
<FMOD_ROOT>/api/core/lib/x64/fmod.dll
<FMOD_ROOT>/api/studio/lib/x64/fmodstudio_vc.lib
<FMOD_ROOT>/api/studio/lib/x64/fmodstudio.dll
```

`FMOD_ROOT` can be set either as an environment variable:

```bash
# Linux
export FMOD_ROOT=/path/to/fmodstudioapi<version>linux

# Windows (PowerShell)
$env:FMOD_ROOT = "C:\path\to\fmod"
```

or as a CMake cache variable, for example in an untracked `CMakeUserPresets.json` (already git-ignored):

```json
{
  "version": 6,
  "configurePresets": [
    {
      "name": "dev-debug",
      "inherits": "windows-debug",
      "cacheVariables": {
        "FMOD_ROOT": "C:/path/to/fmod"
      }
    }
  ]
}
```

## Configure and build

From the repository root:

**Linux:**

```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
```

Release build:

```bash
cmake --preset linux-release
cmake --build --preset linux-release
```

**Windows:**

```bash
cmake --preset windows-debug
cmake --build --preset windows-debug
```

Release build:

```bash
cmake --preset windows-release
cmake --build --preset windows-release
```

The demo is built by default only when the engine is the top-level project. To build only the engine, configure with `-DORC_BUILD_TEST_PROJECT=OFF`.

## Run

The demo executable is `TestProject`. Each build makes `assets/` and `shaders/` next to it equal to their source folders, and deploys the FMOD runtime libraries, `nethost.dll` (Windows), the C# SDK and the scripts there, so run it from its build directory:

**Linux:**

```bash
cd build/linux-debug
./TestProject
```

**Windows:**

```powershell
cd build/windows-debug
.\TestProject.exe
```

## Use the engine in a game

A game lives in its own repository, with the engine in the subfolder `engine/`, for example as a Git submodule. The game compiles the engine itself, so you can debug and change the engine from the game.

```text
MyGame/
    CMakeLists.txt
    engine/                 this repository
    source/main.cpp
    MyGame.Scripts/MyGame.Scripts.csproj
    assets/
```

### CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.25)

project(MyGame LANGUAGES CXX)

add_subdirectory(engine)

add_executable(MyGame source/main.cpp)
target_link_libraries(MyGame PRIVATE OrcEngine)

orc_deploy(MyGame
    SCRIPTS MyGame.Scripts/MyGame.Scripts.csproj
    ASSETS assets
)
```

`OrcEngine` passes C++20 on to the game. On every build, `orc_deploy` puts the runtime files next to the executable:

- Always: the FMOD libraries, `nethost.dll` (Windows), the engine's shaders in `shaders/` and the C# SDK.
- `SCRIPTS` (optional): the C# project of the game.
- `ASSETS` (optional): a folder that is deployed as `assets/`.

### vcpkg and FMOD

The engine's presets are not used in a game, so the game's own preset sets:

- `CMAKE_TOOLCHAIN_FILE` (`toolchainFile` in a preset): `<VCPKG_ROOT>/scripts/buildsystems/vcpkg.cmake`.
- `VCPKG_TARGET_TRIPLET`: `x64-windows` or `x64-linux`.

vcpkg reads only the `vcpkg.json` of the game, not the one of the engine. Either list the engine's packages in the game's `vcpkg.json`, or set the cache variable `VCPKG_MANIFEST_DIR` to the engine's folder.

FMOD is found through `FMOD_ROOT`, as for the engine itself.

### Scripts

The scripts project must reference the C# SDK:

```xml
<Project Sdk="Microsoft.NET.Sdk">

	<PropertyGroup>
		<TargetFramework>net10.0</TargetFramework>
	</PropertyGroup>

	<ItemGroup>
		<ProjectReference Include="..\engine\OrcEngine.Scripting\OrcEngine.Scripting.csproj" />
	</ItemGroup>

</Project>
```

### Code

The engine contains `main`. The game defines two functions:

```cpp
#include <Orc/Orc.hpp>

orc::Config orc::getEngineConfig()
{
	orc::Config config;
	config.scriptAssemblyPath = "MyGame.Scripts.dll";
	config.videoSettings.title = "My Game";
	return config;
}

void orc::onEngineStart(orc::Engine& engine)
{
	// Add the first Game Layer to engine.getLayerContext().gameLayerManager here.
}
```

- `scriptAssemblyPath` names the DLL of the scripts project. Leave it empty in a game without scripts.
- `shadersPath` is only for a game with its own shaders: the path of their Manifest.

At startup the engine loads these files. A missing file ends the game; an empty Manifest does not.

- The Manifests `assets/fonts.xml`, `assets/textures.xml` and `assets/animations.xml`.
- The FMOD Banks `assets/audio/Master.bank` and `assets/audio/Master.strings.bank`.

### Run the game

Start the game in the folder of its executable, because it loads `assets/` and `shaders/` relative to the current folder.

A game never saves its own files in `assets/` or `shaders/` there: each build makes both folders equal to their source and deletes everything else. The game's own shaders live under `assets/`, because `shaders/` belongs to the engine.
