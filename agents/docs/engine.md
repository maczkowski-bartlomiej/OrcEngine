# engine

## Purpose

Builds the subsystems, runs the single-threaded frame loop and holds the XML-loaded resources. The app is the other half of `main`. Game layers and switching between them are in [layers](layers.md).

## Key types

- `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`): owns subsystems and resources; handles events.
- `LayerContext` (`OrcEngine/include/Orc/Engine/LayerContext.hpp`): references to subsystems.
- `Resources<T>` (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`): name to `Ref<T>`.
- `Config` (`OrcEngine/include/Orc/Engine/Config.hpp`): the app defines `orc::getEngineConfig` and `orc::onEngineStart` (`TestProject/source/main.cpp`), called by `OrcEngine/source/Orc/Engine/EntryPoint.cpp`.

## Relationships

- Events: `OrcEngine/source/Orc/Graphics/Window.cpp` calls `Engine::onEvent`: viewport (framebuffer size), then on the active layer camera sync (resize only) and `onEvent`. Only resize and close exist (`OrcEngine/include/Orc/Events/Event.hpp`); input is polled.
- `Scripting` (`OrcEngine/source/Orc/Script/Scripting.cpp`) hands resource pointers to C#.

## Rules

In `OrcEngine/source/Orc/Engine/Engine.cpp`:
- Construction: Logger, Scripting, GameLayerManager, Input, Window, Renderer, Gui, Audio, fonts, textures, animations, LayerContext. Window takes Input; GL users need Window.
- Destruction is the explicit `~Engine` sequence, not member order: layers (scripts need live Scripting), LayerContext, `verifyShutdown` (leak check), resources (before the GL window), subsystems, Scripting, Logger. A new member needs its place there.
- Frame: the requested layer switch; the clock; clear; `onUpdate`, `updateScripts`, `onRender`, `renderScripts`, ImGui around `onGuiRender` (all only with an active layer); audio; `Window::display`. `Config::fixedFrameTime` replaces the measured time for `onUpdate` and `updateScripts` only: `Animator` (`OrcEngine/source/Orc/Graphics/Animator.cpp`) and audio keep real time.
- `display` runs `Input::beginFrame`, then polls, then swaps (`OrcEngine/source/Orc/Graphics/Window.cpp`): "just pressed" holds during the next update.
- `window.close()` calls `onEvent` at once and the frame still finishes. Before `run()` it is lost: `run` sets `m_running = true`.

Resources (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`):
- Manifest: top-level `<RESOURCE name path>`; shaders add `path2`; animations use `frame1..N="left,top,width,height"` and `durationMs`. See `TestProject/assets/animations.xml`.
- Asset paths and `Config` paths resolve from the working directory.
- Missing key, manifest, attribute or asset is fatal; an empty manifest is not. A gap in frame numbers silently drops the rest; a non-numeric value throws from `std::stof`, uncaught.
- Loading appends; a duplicate name replaces. `const Ref<T>&` addresses stay valid until `clear` (C# keeps them).
- `ShaderResources` and `Config::shadersPath` are unused by `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`).
