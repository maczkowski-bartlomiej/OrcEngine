## Answer
Code: `CMakeLists.txt`, `cmake/FindFMOD.cmake`, `CMakePresets.json`, `TestProject/shaders/*` (2 files, move to `OrcEngine/shaders/`). Docs: README.md and the cards build, rendering, drawables, scripting-sdk, architecture, audio, scripting-interop, test-project, plus `agents/docs/README.md`. No script, lint list, `.gitattributes`, `.clang-format`, tracked `.idea` file or C++ source needs a path change (`Renderer.cpp:21` loads `shaders/...` relative to the CWD). No `.github` is tracked; `agents/examples/ci.yml` names no path, target or preset.

## Facts
- Doc places naming `TestProject/shaders` or the copy step: `README.md:159` (copy after build); `agents/docs/README.md:10`; architecture.md:25; drawables.md:18,28; rendering.md:24,26,28,35,36; scripting-sdk.md:31; build.md:9,20,24-25,30-32; audio.md:19 (FMOD `PUBLIC`), 28 (post-build); scripting-interop.md:21 (only `TestProject` targets build C# and copy nethost); test-project.md:39-40. `agents/project.md:12` says C# is built "into the folder of the demo"; :53 stays true.
- Backlog files naming the old path: design-batcher-copies.md:22-23 (stays open, path goes stale); design-runtime-deployment.md:17-18 (closed by this session). `TestProjectScripts` is named only in CMakeLists.txt, build.md:30 and that backlog file.
- README presets: :111-116 example `CMakeUserPresets.json` inherits `windows-debug`; :130-152 use the four preset names. README says nothing of .NET (build.md:17) and lists MinGW/Clang for Windows (:28).
- Scripts: `demo.py:25-34,61-62` use `build/<preset>/TestProject[.exe]` as program and CWD; default preset `windows-debug`/`linux-debug`. `smoke.py:38,41` use `logs/TestProject.log` and `pictures/`; `pictures.py:25,34`. `build.py:44,57-62` uses preset names (build and configure) and `build/<preset>/build.ninja`. `lint.py:44-48` lists only *.hpp/*.cpp/*.inl from git. `agents/workflow.toml [product].folders` already covers OrcEngine, cmake, both CMake files.
- C# today: only `TestProject.Scripts.csproj` is built (`-c $<CONFIG> -o <exe dir>`); it pulls the SDK by ProjectReference (`../../OrcEngine.Scripting`). The exe dir gets `OrcEngine.Scripting.{dll,pdb,deps.json,runtimeconfig.json,runtimeconfig.dev.json}` and `TestProject.Scripts.{dll,pdb,deps.json}`. The SDK has `EnableDynamicLoading`; the runtime needs `OrcEngine.Scripting.runtimeconfig.json` in the CWD and the dll beside it (`Scripting.cpp:664-665,708-736`). Without SCRIPTS, `orc_deploy` must build the SDK csproj itself (path from the engine's folder, not the caller's `CMAKE_CURRENT_SOURCE_DIR`).
- Variables: `FMOD_ROOT` (cache/env) read by FindFMOD:16-18; `FMOD_*_SONAME` by CMakeLists.txt:193,196; `DOTNET_ROOT` env by CMakeLists.txt:42-43,88 (nethost's `get_hostfxr_path` also honours it at run time: general knowledge); `DOTNET_HOST_INC` :121; `NETHOST_LIB` :137; `NETHOST_DLL` :204; `DOTNET_EXECUTABLE` :97,175. No script reads any of them (build.py:4 is a docstring).
- imgui: `Gui.hpp:3` includes `<imgui.h>`; `Engine.hpp:11` and `Orc.hpp:24` include `Gui.hpp`; `DemoUtilities.cpp:15` includes imgui.h.

## Run-time writes and mirroring `assets/`, `shaders/`
- Nothing in the engine or demo writes into `assets/` or `shaders/`. Run-time output is `imgui.ini`, `logs/`, `pictures/` in the build root.
- The existing `build/windows-debug` holds `assets/animations/player.xml` and `assets/fonts/copperplate.ttf`, which are not in the source (stale copies; a mirror removes them). No tracked XML path was found to need them by grep of C++/C#; the XML manifests were not all read.
- `TestProject/assets/animations/` is an empty, untracked folder in this checkout.
- `Gui.cpp:23-27` names `assets/fonts/opensans/*` only inside a comment: no hidden engine asset.

## Code map
| path:line | symbol | does / callers |
| :--- | :--- | :--- |
| CMakeLists.txt:11-20 | `project`, `option(ORC_BUILD_TEST_PROJECT ON)`, `CMAKE_CXX_STANDARD 20` | decisions change the default and pass C++20 on |
| CMakeLists.txt:40-64 | `_DOTNET_ROOT`, `_DOTNET_RID`, `_DOTNET_PACK_NATIVE_DIRS` | first list of dotnet folders; text sort, reversed |
| CMakeLists.txt:66-82 | `find_path(DOTNET_HOST_INC)`, `find_library(NETHOST_LIB)`, `find_file(NETHOST_DLL)` | cached; not checked for NOTFOUND |
| CMakeLists.txt:84-99 | `find_program(DOTNET_EXECUTABLE)` | second copy of the folder list; runs after the pack search, so order must swap. `dotnet` may be a symlink (`/usr/bin`): resolve before taking its folder |
| CMakeLists.txt:111-138 | `add_library(OrcEngine STATIC)`, `target_link_libraries` | PUBLIC glm, fmt, FMOD::Studio, FMOD::Core; PRIVATE imgui::imgui, `${NETHOST_LIB}` etc.; :121 SYSTEM PRIVATE includes |
| CMakeLists.txt:159-171 | `TestProject` | caller of the future `orc_deploy` |
| CMakeLists.txt:174-181 | target `TestProjectScripts` | `dotnet build` on every build; `add_dependencies` |
| CMakeLists.txt:184-186 | `BUILD_RPATH "$ORIGIN"` | Linux only |
| CMakeLists.txt:190-207 | POST_BUILD | FMOD Core/Studio under soname, `assets/`, `shaders/`, `NETHOST_DLL` (an empty value on Linux: check the command there) |
| cmake/FindFMOD.cmake:20-51 | hints, `_fmod_arch`, names | x86 and x64 branches |
| cmake/FindFMOD.cmake:53-89 | `find_*` `FMOD_{CORE,STUDIO}_{INCLUDE_DIR,LIBRARY,DLL}` | cached; DLL on Windows only |
| cmake/FindFMOD.cmake:106-127 | `_fmod_required_vars` | two nearly equal lists |
| cmake/FindFMOD.cmake:131-139 | `_fmod_soname(library out_var)` | Linux soname |
| cmake/FindFMOD.cmake:141-196 | `FMOD::Core`, `FMOD::Studio`, `FMOD_{CORE,STUDIO}_SONAME` | four near-equal `add_library` blocks; `mark_as_advanced` |
| CMakePresets.json:4-19, 36-51 | `linux-base`, `windows-base` (hidden) | repeat generator, binaryDir, toolchainFile, `CMAKE_EXPORT_COMPILE_COMMANDS`; differ in triplet and condition |
| CMakePresets.json:20-86 | 4 configure + 4 build presets | names must stay: build.py, demo.py, README |
| OrcEngine/source/Orc/Graphics/Renderer.cpp:21 | `createRef<Shader>(vert, frag)` | loads `shaders/composite2d.{vert,frag}.glsl` |

## Unsure
- Not tried: whether two targets (or a parallel SDK and scripts build) race on the SDK's `obj/` and `bin/`; a separate SDK build and the scripts build share those folders inside the engine's source tree. Order them with a dependency.
- Not tried: `dotnet build` of the SDK csproj alone into `-o` (expected to give the same five files).
