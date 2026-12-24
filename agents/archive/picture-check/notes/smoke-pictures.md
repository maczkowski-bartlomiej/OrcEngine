# smoke-pictures

## Answer
A task touches: the engine frame loop and `Config` (fixed dt), a new offscreen-capture class in `OrcEngine/` plus stb_image_write, `TestLayer`/`DemoUtilities.cpp`/`main.cpp` (which frame, fixed mouse), `scripts/smoke.py`, new `scripts/pictures.py`, `TestProject/reference/`, `.gitattributes` (optional), docs. No change needed to `LayerSwitchCheck`, the two C# scripts or the six layers.

## Facts
Frame counting and order
- `frame` counts `onUpdate` of TestLayers only; every 5th requests the next name (`TestProject/source/DemoUtilities.cpp:25-45`). `visit = frame/5-1`. Visit 0 ends the start `Menu`; layer index i ends its second visit when `frame % 5 == 0 && visit == 10 + i` (AnimationTest = 0, so CameraTest 12, CirclesTest 13, InputTest 14, RectanglesTest 16, SpritesTest 17, ScriptTest 18; 18 takes the `else` branch, requests LayerSwitchA). `LAYER_NAMES` order: ...RectanglesTest, SpritesTest, ScriptTest (`:21`).
- The last frame is known in `onUpdate`, BEFORE `update()`, `updateScripts`, draw. The request is applied at the top of the next loop iteration, so that frame is still updated and drawn (`OrcEngine/source/Orc/Engine/Engine.cpp:107-131`).
- Order: switch, clock, `clear()` (:114), `onUpdate`, `updateScripts`, `onRender`, `renderScripts`, `Gui::begin`, `onGuiRender`, `Gui::end`, audio, `display`.
- ScriptTest draws in `renderScripts`, a second scene AFTER `onRender`. A capture that ends inside `TestLayer::onRender` misses it. It must end in the engine after `renderScripts` (or in `onGuiRender`, before `Gui::end` draws ImGui), and the FBO must be unbound before ImGui draws.
- `clear()` runs before `onUpdate` on whatever target is bound, and `setClearColor` is called later in `onRender` (`TestLayer.cpp:23`). So an FBO bound on a request from `onUpdate` must be bound and cleared by itself; the GL clear color then is last frame's (same 25,25,25 here). `beginScene` does not clear.
- Capture pitfalls: blend `SRC_ALPHA, ONE_MINUS_SRC_ALPHA` also writes destination alpha (translucent/antialiased pixels give alpha < 255: save RGB); GL rows are bottom-up; no MSAA hint; viewport is set only at start/resize to framebuffer size (`Engine.cpp:54,149`), camera uses window size.

What can differ between runs
- dt: real clock (`Engine.cpp:104-120`); includes `onAttach` time, and startup in frame 1. A fixed 1/60 in `run` removes all of it. ImGui and FMOD keep their own time (not in the picture).
- Rotation is accumulated and kept between visits (10 updates by capture): CirclesTest 45/s (`CirclesTest.cpp:87`), RectanglesTest 65/s (`RectanglesTest.cpp:94`), SpritesTest 45/s (`SpritesTest.cpp:55`), ScriptTest `m_rotation` 45/s (`ScriptTestScript.cs:111-114`). Cameras and grids also persist; nothing else moves them without input.
- Mouse: InputTest angle = real cursor (`InputTest.cpp:32-36`); first value from `glfwGetCursorPos` at window creation (`Window.cpp:189-192`), later callbacks (`:260`). `Input::setMousePosition(float,float)` is public (`Input.hpp:40`) and also sets the previous position; a one-time call can be overwritten by the next poll, so override each frame.
- Keys, buttons, scroll: move CameraTest, InputTest, ScriptTest camera (`ScriptTestScript.cs:50-107`). A hidden window gets none; a smoke run started by hand (visible) does.
- ScriptTest text shows `bus:/SFX` volume (`{:0.00}`, culture-dependent decimal mark) and paused flag (`ScriptTestScript.cs:116`). Global FMOD state; only keys (P, +/-) and AudioTest ImGui widgets change it (`AudioTest.cpp:24-42`), none in a hidden run.
- Random: no use found in TestProject. ImGui values: the captured layers' `renderGui` only print text. SmokeTestScript restores Menu's camera; Menu is not captured. LayerSwitchCheck runs after the last capture.
- GPU: Debug log shows RTX 5060 Ti, 800x600. Fragment shader indexes samplers per vertex (card rendering, not guaranteed by GLSL).

Scripts and repo
- `ai.py test` runs `uv run --no-project scripts/smoke.py` (`agents/workflow.toml:87-90`), argv split, cwd root. On exit 0 the output is NOT printed, only logged to `agents/scratch/logs/test.log` (`scripts/ai/ailib/steps.py` `_run_logged`), so "not approved yet"/"not compared" are invisible on success. On failure only lines matching `^error: |\[(ERROR|FATAL)\]` are shown: picture paths must be on `error: ` lines.
- Inline metadata (PEP 723) works with `uv run --no-project <script>`, but only the block of the script being run is read (spec; not run here). `import pictures` from smoke.py needs `pillow` in smoke.py's own block (and in pictures.py for `approve`), or smoke.py runs pictures.py as `uv run --no-project` subprocess. smoke.py and demo.py have no block now; ai.py has one with no dependencies.
- `approve` needs a tty; `core.run` gives ai.py steps empty stdin. Claude auto mode/rules do not enforce it; only the "Never do" text.
- `scripts/lint.py:45` lists only `*.hpp *.cpp *.inl`: new engine C++ is checked (namespace `orc`, pragma once, tabs); Python and PNG are not.
- Tests of `scripts/ai`: none exist in the repo (no unittest/pytest/`def test_` under `scripts/`), so nothing runs them.
- `.gitattributes`: `* text=auto`; tracked PNGs are detected binary (`git ls-files --eol`: `i/-text`), so `*.png binary` is optional. `.gitignore` covers `build/`, `logs/`, not `__pycache__` (none exists now). Output under `build/<preset>/` is ignored; stale pictures there must be deleted before a run, like the log (`smoke.py:31`). `TestProject/reference/` is not copied by CMake; read it from the source tree.
- `stb_image_write.h` is installed (`build/windows-debug/vcpkg_installed/x64-windows/include`); the implementation define lives nowhere yet (`StbImage.cpp` holds `STB_IMAGE_IMPLEMENTATION`, listed in lint `NO_NAMESPACE`). `vcpkg.json` already has `stb`; engine globs pick up new files (`CMakeLists.txt:104`).

Texts that become untrue
- `agents/docs/smoke-test.md:25` ("What a layer draws is not checked"); `agents/project.md:34,36` ("does not look at the picture") and "Never do" (new rule); `:48` still true.
- `agents/docs/test-project.md`: not untrue, but 4084 of 4096 bytes: any addition needs trimming. `engine.md:24` frame order and `rendering.md` (FBO, clear) need updates; `window-camera`, `input` only if touched. `build.md:12` "running the demo is the only check" stays true; stb_image_write/Pillow could be noted. `agents/docs/README.md:19` smoke-test "Code" column may add `scripts/pictures.py`.
- `README.md` says nothing on the smoke test; `AGENTS.md` stays true. `GLOSSARY.md` already edited (uncommitted). `smoke.py` docstring and `demo.py:3-4` (hidden window/pictures) stay true.

## Code map
| path:line | symbol and signature | does / callers |
|---|---|---|
| `OrcEngine/source/Orc/Engine/Engine.cpp:102` | `void Engine::run()` | frame loop; dt at :112, clear :114 |
| `OrcEngine/include/Orc/Engine/Config.hpp:11` | `struct Config` | no dt setting yet; set in `main.cpp` |
| `OrcEngine/include/Orc/Engine/LayerContext.hpp:13` | `struct LayerContext { window, renderer, audio, gameLayerManager, fontResources, textureResources, animationResources, input, scripting }` | what a layer can reach; built `Engine.cpp:64` |
| `OrcEngine/include/Orc/Graphics/Renderer.hpp:33-40` | `void clear(); setClearColor(const Color&); setViewport(uint32_t,uint32_t); beginScene(const Camera&); endScene(); flush()` | impl `Renderer.cpp`; no FBO code anywhere in engine |
| `OrcEngine/source/Orc/Engine/GameLayer.cpp:57` | `void GameLayer::renderScripts()` | private; script scene, called by Engine |
| `TestProject/source/DemoUtilities.cpp:25` | `void advanceSmokeTest(orc::LayerContext&)` | anonymous namespace; static `frame`; 5 frames, 2 rounds; returns nothing |
| `TestProject/source/DemoUtilities.cpp:129` | `void handleLayerNavigation(orc::LayerContext&, std::string_view prev, std::string_view next)` | only caller `TestLayer::onUpdate`; decl `DemoUtilities.hpp` |
| `TestProject/source/TestLayer.cpp:14,21,30` | `void onUpdate(float)`, `onRender()`, `onGuiRender()` (all `final`) | has `m_name`; hooks `update/draw/renderGui` |
| `TestProject/source/main.cpp:6` | `orc::Config orc::getEngineConfig()` | 800x600, vsync, `visible=!isHiddenRun()`; `demo::isSmokeTest()` available |
| `TestProject/TestProject.Scripts/SmokeTestScript.cs:9` | `FRAMES_PER_VISIT = 5` | must equal `FRAMES_PER_LAYER`; Menu only |
| `scripts/smoke.py:23` | `def main() -> int` | deletes log, `demo.start(preset, smoke_test=True)`, TIMEOUT 30 s, `EXPECTED` 6 lines, prints `error: ` lines |
| `scripts/demo.py:29` | `def start(preset=DEFAULT_PRESET, smoke_test=False) -> subprocess.Popen` | cwd `build/<preset>`, sets `ORC_HIDDEN_RUN`, stdout DEVNULL; `folder(preset) -> Path` :21 |
| `scripts/ai/ailib/steps.py:156` | `def _run_logged(command, folder, root, log, step=None, expression=None) -> list[str]` | output of a step; on exit 0 it returns `[]` (:177), so nothing of the step is printed |

## Unsure
- Whether a hidden window ever receives cursor callbacks (not tested); override is safe either way.
- Pixel stability across runs and the tolerance: not measured. Linux framebuffer size under scaling: not checked.
- PEP 723 import behaviour comes from the spec, not a run.
