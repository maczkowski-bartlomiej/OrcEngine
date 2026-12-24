# layers

## Purpose

Game layers: the hooks an app overrides, the one active layer, and how a switch to another layer happens. The frame loop around them is in [engine](engine.md).

## Key types

- `GameLayer` (`OrcEngine/source/Orc/Engine/GameLayer.cpp`): overridable hooks, own `Camera`, owns its `Script`s.
- `GameLayerManager` (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`): name to `Ref<GameLayer>`, one active; layers are never removed singly.
- `LayerSwitchCheck` (`TestProject/source/LayerSwitchCheck.cpp`): checks the order of switches, see [smoke-test](smoke-test.md).

## Relationships

- `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`) applies the requested switch, calls the hooks each frame and passes events to the active layer.
- Scripts are created and destroyed through `Scripting` (`OrcEngine/source/Orc/Script/Scripting.cpp`).

## Rules

Switching layers (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`):
- `requestActiveLayer` only records the name, and `run` applies it at the start of the next frame, so no layer or Script runs after its detach. It is not called `set...` because `getActiveLayer` returns the old, still attached layer until then; that layer also gets the events.
- The last request wins. One made during a switch waits for the next frame, so two layers that redirect to each other cannot hang the loop.
- A request for the active layer is found when it is applied and only logs a warning. A request that is open at shutdown is dropped.
- The switch comes before the clock is read: `onAttach` time is part of the first `deltaTime`, unless `Config::fixedFrameTime` is set.
- Order: old scripts detach, old `onDetach`, camera size sync, new `onAttach`, scripts attach. Position and zoom persist. Inactive layers get no resize; they sync on activation.
- Layers are constructed by the app and live until shutdown; only the active one is detached then. Keeping a `Ref` past `Engine` breaks teardown.

Inside a layer (`OrcEngine/source/Orc/Engine/GameLayer.cpp`):
- `onRender` must open and close its own scene; `renderScripts` then opens another with the layer camera. `addScript` in `onAttach` adds a duplicate per activation.
- The camera's view size is the window size, not the framebuffer size.
- The steps around the hooks (`syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`), `GameLayerManager::applyRequestedLayer` and `GameLayerManager::clear` are private, with `Engine` and `GameLayerManager` as friends: games reach both classes and must not break the order. The virtual hooks stay public on purpose.
