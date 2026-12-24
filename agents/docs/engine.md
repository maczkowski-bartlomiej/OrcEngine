# engine

## Purpose

Builds the subsystems, runs the single-threaded frame loop and holds the XML-loaded resources. The app is the other half of `main`. Game layers and switching between them are in [layers](layers.md).

## Key types

- `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`): owns subsystems and resources; handles events.
- `LayerContext` (`OrcEngine/include/Orc/Engine/LayerContext.hpp`): references to subsystems.
- `Resources<T>` (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`): name to `Ref<T>`.
- `PictureCapture` (`OrcEngine/include/Orc/Graphics/PictureCapture.hpp`): gives the `Picture` of one frame to a callback; in `LayerContext`, for games too.
- `Config` (`OrcEngine/include/Orc/Engine/Config.hpp`): the app defines `orc::getEngineConfig` and `orc::onEngineStart` (`TestProject/source/main.cpp`), called by `OrcEngine/source/Orc/Engine/EntryPoint.cpp`.

## Relationships

- Events: `OrcEngine/source/Orc/Graphics/Window.cpp` calls `Engine::onEvent`: viewport (framebuffer size), then on the active layer camera sync (resize only) and `onEvent`. Only resize and close exist (`OrcEngine/include/Orc/Events/Event.hpp`); input is polled.
- `Scripting` (`OrcEngine/source/Orc/Script/Scripting.cpp`) hands resource pointers to C#.

## Rules

In `OrcEngine/source/Orc/Engine/Engine.cpp`:
- Construction: Logger, Scripting, GameLayerManager, Input, Window, Renderer, PictureCapture, Gui, Audio, fonts, shaders, textures, animations, LayerContext. Window takes Input; GL users need Window.
- Destruction is the explicit `~Engine` sequence, not member order: layers (scripts need live Scripting), LayerContext, `verifyShutdown` (leak check), resources (before the GL window), subsystems (PictureCapture before Renderer), Scripting, Logger. A new member needs its place there.
- Frame: the requested layer switch; the clock; clear; `onUpdate`, `updateScripts`, `PictureCapture::begin`, `onRender`, `renderScripts`, `PictureCapture::end`, ImGui around `onGuiRender` (all only with an active layer); audio; `Window::display`. `Config::fixedFrameTime` replaces the measured time for `onUpdate` and `updateScripts` only: `Animator` (`OrcEngine/source/Orc/Graphics/Animator.cpp`) and audio keep real time.
- `display` runs `Input::beginFrame`, then polls, then swaps (`OrcEngine/source/Orc/Graphics/Window.cpp`): "just pressed" holds during the next update.
- `window.close()` calls `onEvent` at once and the frame still finishes. Before `run()` it is lost: `run` sets `m_running = true`.

Picture capture (`OrcEngine/source/Orc/Graphics/PictureCapture.cpp`):
- `request` captures the next frame that is drawn, the current one from `onUpdate`. The callback runs in `end`. A second request before that is fatal; a minimized window makes it wait.
- `begin` clears again, because the frame's clear was on the window. Without a request, no framebuffer object exists. Accepted: `setClearColor` in `onUpdate` already colors a captured frame, but an uncaptured one only from the next frame.
- The picture is read from a `Framebuffer`, never from the window: OpenGL does not guarantee the pixels of a hidden window.
- No ImGui, because its windows show live values. RGB only, because blending also writes alpha.
- The captured frame is copied to the window, so that a visible window does not flicker.

Resources (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`):
- Manifest: top-level `<RESOURCE name path>`; shaders add `path2`; animations use `frame1..N="left,top,width,height"` and `durationMs`. See `TestProject/assets/animations.xml`.
- Asset paths and `Config` paths resolve from the working directory.
- Missing key, manifest, attribute or asset is fatal; an empty manifest is not. A gap in frame numbers silently drops the rest; a non-numeric value throws from `std::stof`, uncaught.
- Loading appends; a duplicate name replaces. `const Ref<T>&` addresses stay valid until `clear` (C# keeps them).
- `Config::shadersPath` is empty by default: no shaders are loaded. When it is set, a missing file is fatal, because a wrong path would otherwise go unnoticed.
