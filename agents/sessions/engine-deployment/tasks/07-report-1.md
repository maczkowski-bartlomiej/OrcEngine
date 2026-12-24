Status: done
verify: exit 0
docs: exit 0. Trial (`agents/scratch/tiny-game/`, deleted afterwards): both games configured and built, exit 0; the game was never started.

- **gameWithScriptsAndAssets**: next to `MyGame.exe`: `fmod.dll`, `fmodstudio.dll`, `nethost.dll`, `shaders/composite2d.vert.glsl`, `shaders/composite2d.frag.glsl`, `OrcEngine.Scripting.dll`, `.pdb`, `.deps.json`, `.runtimeconfig.json`, `.runtimeconfig.dev.json`, `MyGame.Scripts.dll`, `.pdb`, `.deps.json`, `assets/data.txt`. vcpkg itself copied `brotlicommon`, `brotlidec`, `bz2d`, `fmtd`, `freetyped`, `glfw3`, `libpng16d`, `spdlogd`, `tinyxml2`, `zd` (all `.dll`).
- **gameWithoutOptions**: the same list without `MyGame.Scripts.*` and `assets/`.
- **gameGetsCpp20**: `-std:c++20` for `main.cpp` in both `compile_commands.json`.
- **layerContextHasShaders**: compiles and links.
- **engineLinksImguiPublicly**: `glm::glm;fmt::fmt;imgui::imgui;$<LINK_ONLY:FMOD::Studio>;$<LINK_ONLY:FMOD::Core>;...`
- **demoIsOffInAGame**: OFF in both games, no `TestProject.exe`; ON in a fresh configure of the engine. FMOD was found by a fresh search (2.04.00, through `FMOD_ROOT`).
- **assetEditIsDeployed**: the copy changed, the executable was not linked again.

Files changed: 4 (`CMakeLists.txt`, `README.md`, `agents/docs/build.md`, `agents/docs/test-project.md`); the last is outside Read first.
Beyond Done when: none.
Deviations: `ai.py docs` failed on `test-project.md` (4150 bytes, already too large), so one line there is shorter. `build.md` went from 4593 to 3935 bytes: it now points to `README.md` for the needs and commands and to the head of `OrcDeploy.cmake` for the list of deployed files, and no longer lists the default .NET folders, the warning flags or the ignored folders.
Not tried: a game with its own `vcpkg.json` (the trial used `VCPKG_MANIFEST_DIR`), a game preset (the trial passed the same variables with `-D`), Linux, and a Git submodule in `engine/` (the trial used the path of this checkout).
UI changes: none.

## Open questions

None.
