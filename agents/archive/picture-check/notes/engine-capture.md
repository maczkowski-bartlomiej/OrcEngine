# Engine side: off-screen capture and fixed frame time

(E = `OrcEngine/source/Orc`, H = `OrcEngine/include/Orc`)

## Answer
- Capture: redirect the draw target to an own FBO before `clear()` and read and unbind it after `renderScripts()`, before `m_gui->begin()` (`E/Engine/Engine.cpp:114-125`). No FBO code exists. New code: an FBO wrapper, a request reachable through `LayerContext` (in or beside `Renderer`; layers cannot reach `Engine`), `stbi_write_png`, hooks in `Engine::run`.
- Fixed time: one `Config` field (off by default), an `Engine` member (Config is not stored), and a substitution at `Engine.cpp:112`.
- `stb_image_write.h` sits beside `stb_image.h` in `STB_INCLUDE_DIRS` (seen in `build/windows-debug/vcpkg_installed/x64-windows/include/`): no vcpkg.json or CMake change. New sources are globbed.

## Facts
- Frame order `Engine.cpp:107-131`: apply layer, clock, clear, onUpdate, updateScripts, onRender, renderScripts, Gui begin/onGuiRender/end, audio, display. Nothing draws with no active layer.
- Batches flush at `endScene` (also 33rd texture, full batch, custom mesh, `flush()`), so all pixels are issued when `renderScripts` returns. Layer and scripts use two separate scenes (`E/Engine/GameLayer.cpp:57-68`).
- `onRender` cannot be replayed cheaply: a second call reruns layer and script hooks. With one redirected pass the window stays undrawn that frame (flicker if visible) unless the FBO is blitted back.
- GL state is context-global and carries to an FBO: blend `SRC_ALPHA, ONE_MINUS_SRC_ALPHA`, depth test off (`E/Graphics/Renderer.cpp:102-104`), viewport = framebuffer size (`Engine.cpp:54,149`), clear color.
- Window hints are only version and `VISIBLE` (`E/Graphics/Window.cpp:179-181`). GLFW defaults: no MSAA, not sRGB-capable, 24/8 depth/stencil; `GL_FRAMEBUFFER_SRGB` is never enabled. So a matching FBO is single-sample `GL_RGBA8`, framebuffer-sized; depth attachment only matters for a custom mesh that enables depth (none seen).
- Alpha: the blend func also applies to alpha, so translucent pixels over an opaque clear get alpha < 1 (a=0.5 gives 0.75; RectanglesTest has alpha 90, `TestProject/source/RectanglesTest.cpp:38`). Saved as is, the PNG has see-through spots. Options: write RGB, force 255, or `glBlendFuncSeparate` (changes renderer state).
- Clear color is set in `onRender` (`TestProject/source/TestLayer.cpp:23`), after `clear()`, so it lags one frame; the very first frame clears to GL default (0,0,0,0).
- Rows: GL is bottom-up; flip (`stbi_flip_vertically_on_write` is global, or negative stride). `GL_PACK_ALIGNMENT` default 4, never set here: RGBA is safe, RGB needs 1 for odd widths.
- GL objects use DSA (`glCreateTextures`), so `glCreateFramebuffers`; `glGetTextureImage` or `glReadPixels` on the bound read FBO. Restore binding 0 before ImGui (it draws into whatever is bound).
- Minimized window gives size 0 (card window-camera): an FBO of size 0 is incomplete.
- `stbi_write_png` returns 0 on failure (e.g. missing folder); fail-fast rule applies. Implementation macro goes next to `E/Graphics/StbImage.cpp`.
- Mouse: written by `Window` at init from the real cursor (`Window.cpp:189-192`) and by the cursor callback (`:260`). `Input::setMousePosition` is public and layers get `Input&`, so the app can override it: do it in `onUpdate` before reading (polling in `display` can overwrite it between frames); it also zeroes the delta. A hidden window still gets the real position at init, so InputTest is nondeterministic today (`TestProject/source/InputTest.cpp:32-36`); a hidden window should get no move messages afterwards (not tested).
- Fixed time covers `onUpdate` and script `OnUpdate`. It does not cover `Animator` (own `Clock`, `E/Graphics/Animator.cpp:26-49`) or audio; no Animator use found in the captured layers' grep.
- Vsync: demo sets true (`TestProject/source/main.cpp:21`). With fixed time it does not affect the picture, only wall time (about 120 frames, ~2 s at 60 Hz; timeout 30 s, `scripts/smoke.py`). Off runs as fast as possible; a hidden window may not throttle at all (not tested).
- Smoke tour: 5 frames per visit, the switch is requested in `onUpdate` of the 5th and that frame is still rendered (`TestProject/source/DemoUtilities.cpp:22-44`): the request must be servable in the same frame.

## Code map
| path:line | symbol / signature | does; callers; tests |
|---|---|---|
| `E/Engine/Engine.cpp:102` | `void Engine::run()` | frame loop; clock :104,:112; clear :114; draw :119-123; Gui :125-127; display :131. Called by `E/Engine/EntryPoint.cpp` |
| `E/Engine/Engine.cpp:24`; `H/Engine/Engine.hpp:36-45` | `Engine::Engine(const Config&)`; members | stores no Config; builds Renderer, LayerContext |
| `E/Engine/Engine.cpp:145` | `void Engine::onEvent(Event)` | resize sets viewport (FBO size must follow) |
| `H/Engine/Config.hpp:11` | `struct Config` | version, gameName, paths (:19-25), audioSettings, videoSettings; filled in `TestProject/source/main.cpp:6-26` |
| `H/Graphics/Window.hpp:21`, `:57` | `struct VideoSettings {title, width=800, height=600, vsync=true, visible, eventCallback}`; `Vector2u getFramebufferSize() const` | |
| `E/Graphics/Window.cpp:44` | `void Window::display()` | `Input::beginFrame`, poll, swap |
| `E/Graphics/Renderer.cpp:76-95` | `void clear()`, `setClearColor(const Color&)`, `setViewport(w,h)` / `(x,y,w,h)` | clear is colour+depth; scripts reach setClearColor (`E/Script/Scripting.cpp:64`) |
| `E/Graphics/Renderer.cpp:97,110,122` | `beginScene(const Camera&)`, `endScene()`, `flush()` | `H/Graphics/Renderer.hpp:33-40`; callers TestLayer, GameLayer scripts |
| `H/Engine/LayerContext.hpp:15-24` | `Renderer& renderer`, `Input& input` | app access; a new member also goes into `Engine.cpp:63-72` |
| `E/Graphics/Gui.cpp:45,52` | `void Gui::begin()/end()` | ImGui draws in `end`; no change needed |
| `H/Core/Clock.hpp:42` | `float restart() noexcept` | real time; no change needed |
| `E/Input/Input.cpp:146` | `void setMousePosition(float x, float y)` | sets current and previous |
| `E/Graphics/StbImage.cpp:1` | `STB_IMAGE_IMPLEMENTATION` | only stb TU |
| `CMakeLists.txt` (`find_path(STB_INCLUDE_DIRS`, `SYSTEM PRIVATE`) | stb include, engine only | no change |
| `H/Orc.hpp` | umbrella header | add any new public header |

## Rules and cards
- CODING_STANDARDS: Rule of 5 for GL handles; fail-fast, no bool returns; no third-party SDK headers in public headers; `OrcPch` not included; new public header in `Orc.hpp`; feature used in TestProject; tabs, Allman, `ColumnLimit 0`; `const FilePath&`, `std::span`; glossary terms (no "snapshot"; "Frame", "Viewport" have set meanings).
- Cards are capped at 4096 bytes: rendering 3806 and input 3810 are nearly full.
- rendering.md: add capture, FBO wrapper and alpha/row rules. engine.md: the "Frame" bullet and Config change. input.md: "Only `Window` writes state" becomes untrue if the demo sets the mouse. window-camera.md, build.md: nothing becomes untrue (still no MSAA hints; stb already listed).
- Outside the asked cards: `agents/project.md` "does not look at the picture" becomes untrue.

## Unsure
- Whether `stb_image_write.h` compiles warning-free under MSVC `/W4` (SYSTEM include should hide it); not built.
- Hidden-window cursor messages and vsync throttling: from GLFW/Windows behaviour, not run.
