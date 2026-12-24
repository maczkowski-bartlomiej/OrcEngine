# 01 · Make the lifecycle steps of the layers private

Session: deferred-layer-switch · Effort: low · Blocked by: none

## Why

Only `Engine` and `GameLayerManager` call the steps that attach, update, render and detach the Scripts of a Game Layer, but games can reach them through `GameLayer` and `LayerContext::gameLayerManager` and break their order. This task changes access only, not behaviour.

## Read first

- `OrcEngine/include/Orc/Engine/GameLayer.hpp` lines 11-45 (edit): `GameLayer`; the members that become private
- `OrcEngine/include/Orc/Engine/GameLayerManager.hpp` lines 11-28 (edit): `GameLayerManager`; `clear` becomes private
- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 76-163 (read): `~Engine`, `run`, `onEvent`; the calls that need friend access
- `OrcEngine/source/Orc/Engine/GameLayerManager.cpp` lines 12-54 (read): the calls on `GameLayer` that need friend access
- `agents/docs/engine.md` lines 36-38 (edit): the rules "Inside a layer"

## Callers

Nothing is removed or renamed. These are all uses of the members that become private, outside `GameLayer.cpp` itself:

- `OrcEngine/source/Orc/Engine/Engine.cpp`: `clear` (80), `updateScripts` (117), `renderScripts` (120), `syncCameraWithWindow` (154)
- `OrcEngine/source/Orc/Engine/GameLayerManager.cpp`: `detachScripts` (27, 48), `syncCameraWithWindow` (32), `attachScripts` (34)

`TestProject` uses none of them, and no subclass there uses `m_scripts` or `m_isAttached`.

## Change

`OrcEngine/include/Orc/Engine/GameLayer.hpp`:

- Add a `private:` section after the `protected:` one. It starts with `friend class Engine;` and `friend class GameLayerManager;` and a short comment with the reason: only these two call the steps, because their order matters.
- Move into it: `syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`, `m_scripts`, `m_isAttached`. The old comment "Engine lifecycle dispatch hooks" goes.
- Stay public: the constructor, the destructor, every virtual hook, `addScript`. Stay protected: `m_layerContext`, `m_camera`, in this order and before `m_scripts`.

`OrcEngine/include/Orc/Engine/GameLayerManager.hpp`:

- Start the `private:` section with `friend class Engine;` and move `clear` into it.

`agents/docs/engine.md`, under "Inside a layer", add one rule:

```markdown
- The steps around the hooks (`syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`) and `GameLayerManager::clear` are private, with `Engine` and `GameLayerManager` as friends: games reach both classes and must not break the order. The virtual hooks stay public on purpose.
```

## Tests

No new test: access is checked by the compiler, and the behaviour stays the same. The existing Smoke Test (`scripts/smoke.py`) must pass unchanged.

## Done when

- The seven members of `GameLayer` and `GameLayerManager::clear` are private.
- No `.cpp` file changed.
- The build has no warnings.

## Test filter

None: the test step takes no filter. Run the full `verify`.

## Out of scope

- The rename of `setActiveLayer` and the deferred switch: task 02.
- The rules under "Switching layers" and the line "Frame" in `agents/docs/engine.md`: task 02.

## Stop if

- A file outside `OrcEngine/source/Orc/Engine/` does not compile because it uses one of these members.
