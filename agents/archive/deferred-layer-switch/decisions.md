# Decisions: deferred-layer-switch

Goal: a layer switch is only requested during a frame and applied at the start of the next one, so no layer or script runs after it was detached.

Base: main
Backlog: design-deferred-layer-switch.md
Touches: engine, architecture, test-project

## Facts

- Only `Engine` calls `getActiveLayer`; no game code and no C# binding does. C# cannot switch layers.
- The demo can request two switches in one frame: Left/Right in `onUpdate`, then a menu button in `onGuiRender`.
- `Window::display` polls events at the end of a frame, so resize and close events fall between a request and its switch.
- `onEngineStart` requests the first layer before `Engine::run`.
- No subclass in `TestProject` uses `m_scripts` or `m_isAttached`.

## Decisions

- The switch is only recorded at the request; `Engine::run` applies it at the start of the next frame. The old layer finishes its frame while it is still attached. Reason: its scripts must not get `OnUpdate` or `OnRender` after `OnDetach`.
- `getActiveLayer` returns the old layer until the switch happens. Reason: it is the attached one and must get the events that arrive before the switch.
- When several switches are requested in one frame, the last one wins, without a warning. Reason: the demo can do it with a key and a click in the same frame, so it must not be fatal.
- An empty or unknown layer name stays fatal at the request itself. Reason: the error then points at the caller.
- A request made during a switch (`onAttach`, `onDetach`, or a script's `OnAttach` or `OnDetach`) waits for the start of the following frame; the new layer runs one full frame first. Reason: switching until no request is left would hang on two layers that redirect to each other.
- The first layer, requested in `onEngineStart`, follows the same rule: its `onAttach` runs at the start of the first frame. Reason: one rule without an exception.
- Private in `GameLayer`: `syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`, `m_scripts`, `m_isAttached`. Private in `GameLayerManager`: `clear` and the new function that applies the switch. `Engine` and `GameLayerManager` get access as friends. Reason: games reach both classes, and must not be able to break the order.
- The virtual hooks (`onAttach`, `onUpdate` and so on) stay public. Reason: they are outside the issue, and every demo layer overrides them as public.
- `GameLayerManager::setActiveLayer` is renamed to `requestActiveLayer`, with no alias for the old name. Reason: `getActiveLayer` returns another layer until the next frame, and the name must say so; the break is cheapest before a game uses the engine.
- Whether the requested layer is already active is checked when the switch is applied, not at the request. It logs the present warning and does nothing else. Reason: a check at the request would drop a request that a layer makes for itself in its own `onDetach`.
- The switch is applied before the clock is read, so the time spent in `onAttach` stays part of the `deltaTime` of the new layer's first `onUpdate`, as today. Reason: leaving it out is a separate change in behavior. This settles E8 in `notes/engine.md`: "before" is right, the note's "after" is not, because it would move the time to the second `onUpdate`. The first layer follows the same rule, so its first `deltaTime` now includes its `onAttach`, which today runs before the clock exists.
- The Smoke Test proves the order with two checks: `SmokeTestScript` tracks whether it is attached, and a small smoke-only layer, not in `LAYER_NAMES`, requests switches in `onAttach`, in `onDetach` and twice in one frame. Reason: the script check alone does not cover the rules for requests during a switch and for several requests.

## Examples (they become checks)

- `Menu` requests `AnimationTest` in `onUpdate`: `SmokeTestScript` still gets `OnUpdate` and `OnRender` in that frame, then `OnDetach`, and nothing after it. The code before this change must fail this check.
- `SmokeTestScript` never gets `OnUpdate`, `OnRender` or `OnDetach` while detached, and never `OnAttach` while attached.
- A is active; B, then C are requested in one frame: C is attached next, B never is.
- A is active; B, then A are requested in one frame: A stays active, without `onDetach` or `onAttach`; the warning is logged.
- B requests C in its `onAttach`: B gets one full frame (`onUpdate`, `onRender`, `onGuiRender`), then C is attached. B is attached once.
- A requests itself in `onDetach` during a switch to B: B gets one full frame, then A is attached again.
- A layer is requested in the frame in which the window closes: it is never attached, the active layer is detached once, and the shutdown is clean.

## Other

- `default_base` in `agents/workflow.toml` is outdated (`scripting`) but is not changed in this session.
