# The CMake files repeat themselves and support targets the project does not

Type: design
Modules: build
Found: 2026-12-24, design review

## Problem

- **FindFMOD:** it has branches for 32-bit, which the project does not support, two nearly equal lists of required variables, and four target blocks that differ only in their file paths.
- **Presets:** the two base presets repeat the generator, the build folder and the toolchain. A hidden common preset can hold them.
- **Link visibility:** `imgui` is private although the public `Gui.hpp` includes it. FMOD is public although no public header needs it.
- **README:** it allows Clang and MinGW on Windows. Decided: only MSVC is supported there, as `agents/project.md` says. It also lists C# scripting as planned and does not name the .NET 10 SDK as a requirement.

Decided: the vcpkg fallback for a configure without a preset stays.

## Where

- `cmake/FindFMOD.cmake`: the architecture branches, the required variables, the imported targets
- `./CMakePresets.json`: the two base presets
- `./CMakeLists.txt`: `target_link_libraries` of `OrcEngine`
- `./README.md`: the planned features and the requirements
- `agents/docs/build.md`: the rule about ImGui

## Cost

A fix to the FMOD targets is made in several blocks. A game that gets ImGui from another package folder fails on `Gui.hpp`. The README sends people to compilers that nobody tests. About 40 lines less.

## Decide

- Nothing is open.
