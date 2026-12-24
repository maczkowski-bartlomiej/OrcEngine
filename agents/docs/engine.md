# engine

## Purpose

Builds the subsystems, runs the single-threaded frame loop, switches game layers and holds the XML-loaded resources. The app is the other half of `main`.

## Key types

- `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`): owns subsystems and resources; handles events.
- `GameLayer` (`OrcEngine/source/Orc/Engine/GameLayer.cpp`): overridable hooks, own `Camera`, owns its `Script`s.
- `GameLayerManager` (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`): name to `Ref<GameLayer>`, one active; layers are never removed singly.
- `LayerContext` (`OrcEngine/include/Orc/Engine/LayerContext.hpp`): references to subsystems.
- `Resources<T>` (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`): name to `Ref<T>`.
- `Config` (`OrcEngine/include/Orc/Engine/Config.hpp`): the app defines `orc::getEngineConfig` and `orc::onEngineStart` (`TestProject/source/main.cpp`), called by `OrcEngine/source/Orc/Engine/EntryPoint.cpp`.

## Relationships

- Events: `OrcEngine/source/Orc/Graphics/Window.cpp` calls `Engine::onEvent`: viewport (framebuffer size), then on the active layer camera sync (resize only) and `onEvent`. Only resize and close exist (`OrcEngine/include/Orc/Events/Event.hpp`); input is polled.
- Scripts are created and destroyed through `Scripting` (`OrcEngine/source/Orc/Script/Scripting.cpp`), which also hands resource pointers to C#.

## Rules

In `OrcEngine/source/Orc/Engine/Engine.cpp`:
- Construction: Logger, Scripting, GameLayerManager, Input, Window, Renderer, Gui, Audio, fonts, textures, animations, LayerContext. Window takes Input; GL users need Window.
- Destruction is the explicit `~Engine` sequence, not member order: layers (scripts need live Scripting), LayerContext, `verifyShutdown` (leak check), resources (before the GL window), subsystems, Scripting, Logger. A new member needs its place there.
- Frame: the requested layer switch; the clock; clear; `onUpdate`, `updateScripts`, `onRender`, `renderScripts`, ImGui around `onGuiRender` (all only with an active layer); audio; `Window::display`.
- `display` runs `Input::beginFrame`, then polls, then swaps (`OrcEngine/source/Orc/Graphics/Window.cpp`): "just pressed" holds during the next update.
- `window.close()` calls `onEvent` at once and the frame still finishes. Before `run()` it is lost: `run` sets `m_running = true`.

Switching layers (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`):
- `requestActiveLayer` only records the name, and `run` applies it at the start of the next frame, so no layer or Script runs after its detach. It is not called `set...` because `getActiveLayer` returns the old, still attached layer until then; that layer also gets the events.
- The last request wins. One made during a switch waits for the next frame, so two layers that redirect to each other cannot hang the loop.
- A request for the active layer is found when it is applied and only logs a warning. A request that is open at shutdown is dropped.
- The switch comes before the clock is read: `onAttach` time is part of the first `deltaTime`.
- Order: old scripts detach, old `onDetach`, camera size sync, new `onAttach`, scripts attach. Position and zoom persist. Inactive layers get no resize; they sync on activation.
- Layers are constructed by the app and live until shutdown; only the active one is detached then. Keeping a `Ref` past `Engine` breaks teardown.

Inside a layer (`OrcEngine/source/Orc/Engine/GameLayer.cpp`):
- `onRender` must open and close its own scene; `renderScripts` then opens another with the layer camera. `addScript` in `onAttach` adds a duplicate per activation.
- The camera's view size is the window size, not the framebuffer size.
- The steps around the hooks (`syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`), `GameLayerManager::applyRequestedLayer` and `GameLayerManager::clear` are private, with `Engine` and `GameLayerManager` as friends: games reach both classes and must not break the order. The virtual hooks stay public on purpose.

Resources (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`):
- Manifest: top-level `<RESOURCE name path>`; shaders add `path2`; animations use `frame1..N="left,top,width,height"` and `durationMs`. See `TestProject/assets/animations.xml`.
- Asset paths and `Config` paths resolve from the working directory.
- Missing key, manifest, attribute or asset is fatal; an empty manifest is not. A gap in frame numbers silently drops the rest; a non-numeric value throws from `std::stof`, uncaught.
- Loading appends; a duplicate name replaces. `const Ref<T>&` addresses stay valid until `clear` (C# keeps them).
- `ShaderResources` and `Config::shadersPath` are unused by `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`).
