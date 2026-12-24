Let a game in its own repository build and deploy the engine

## Summary

A game can now include the engine with `add_subdirectory(engine)` and get everything it needs at run time from one call, `orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])`. The demo uses the same call.

- 01: `Random` creates its seed and generator on the first call. Leftovers in `Logger` and `StringViewHash` are gone.
- 02: `Platform.hpp` alone detects the platform; the macros from CMake are gone.
- 03: The build uses the newest installed .NET 10 host pack and stops with a clear message when there is none.
- 04: The engine's shaders moved to `OrcEngine/shaders/`. `orc_deploy` runs on every build and makes the deployed `assets/` and `shaders/` equal to their source.
- 05: `FindFMOD.cmake` and the presets are shorter; `imgui` is linked publicly, FMOD privately.
- 06: `Config::shadersPath` loads a game's own shaders, and layers get them through `LayerContext::shaderResources`. Unused `Config` fields are gone.
- 07: The demo is built by default only when the engine is the top-level project, C++20 is passed on to the game, and the README explains the game's setup.
- 08: Review fixes: the mirror compares file contents, a release host pack wins over its preview, and a scripts project without the C# SDK fails the build.

## Evidence

- `verify` (check, build, Smoke Test) exited 0 in every task.
- Automated: one new `EXPECTED` entry in `scripts/smoke.py` requires the log to say that one shader was loaded (06).
- Trials, run by hand and not committed:
  - Host pack (03, 08): `10.0.16` wins over `10.0.9`, `10.0.0` wins over its preview, and configure stops without a 10.x pack.
  - Mirror (08): a second edit made at once is deployed; deleted and renamed files are gone.
  - Missing SDK reference (08): the build fails and names the project.
  - `shadersPath` (08): the demo runs with it empty and stops with a fatal message when the file is missing.
  - Game as a subfolder (07): two tiny games configured and built. Neither was started.

## For the human to check

No report names a UI change. These points are open:

- **Pictures:** the Smoke Test compared no pictures, because the six Reference Pictures (CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest) are not approved yet. That the moved shaders still draw the same rests on their unchanged content. Look at the demo once, or approve the pictures.
- **A game at run time:** the tiny games were never started. Also not tried: a game with its own `vcpkg.json`, a game preset, and the engine as a Git submodule.
- **Linux:** the Linux branches (RPATH, FMOD soname, `libnethost.so`) were only read, never run.

## Merge Danger

- **Door:** two-way. It changes build files, engine code and docs, with no saved data or format; a revert restores the old state.
- **Blast Radius:** every build of the engine and the demo. Configure now stops on a machine without a .NET 10 host pack. Files saved by hand in the deployed `assets/` or `shaders/` are removed by the next build. Code that uses the removed `Config` fields, the const `Engine::getLayerContext`, `ORC_RELEASE` or `ORC_DEBUG_ASSERTS` no longer compiles.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
