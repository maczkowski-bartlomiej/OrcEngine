# Spec: deferred-layer-switch

## Problem

A layer switch takes effect in the middle of a frame. When a Game Layer switches in `onUpdate`, the frame loop still finishes the frame with the old layer, so its Scripts get `OnUpdate` and `OnRender` after `OnDetach`. A Script that releases something in `OnDetach` and uses it in `OnUpdate` fails on every switch. A switch inside `onDetach` runs the same `onDetach` again; one inside `onAttach` attaches the new layer's Scripts twice. The steps that must run in a fixed order are public, so a game can break that order.

## Solution

`GameLayerManager::requestActiveLayer` (today `setActiveLayer`) only records the wanted layer. `Engine::run` applies the request at the start of the next frame. The steps that keep the order become private. The Smoke Test proves the order.

## Decisions

Backlog: design-deferred-layer-switch.md

- The request only records; `Engine::run` applies it at the start of the next frame. The old layer finishes its frame while attached.
- `getActiveLayer` returns the old layer until the switch happens; that layer gets the events that arrive before it.
- Several requests in one frame: the last one wins, without a warning.
- An empty or unknown layer name is fatal at the request itself.
- A request made during a switch (`onAttach`, `onDetach`, a Script's `OnAttach` or `OnDetach`) waits for the start of the following frame; the new layer runs one full frame first.
- The first layer, requested in `onEngineStart`, follows the same rule: its `onAttach` runs at the start of the first frame.
- Private in `GameLayer`: `syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`, `m_scripts`, `m_isAttached`. Private in `GameLayerManager`: `clear` and the new `applyRequestedLayer`. Access is by `friend`: `Engine` in both classes, `GameLayerManager` in `GameLayer`.
- The virtual hooks (`onAttach`, `onUpdate` and so on) stay public.
- `setActiveLayer` is renamed to `requestActiveLayer`, with no alias for the old name.
- Whether the requested layer is already active is checked when the switch is applied. It then logs the present warning and does nothing else.
- The switch is applied before the clock is read: the time spent in `onAttach` is part of the `deltaTime` of the new layer's first `onUpdate`, for the first layer too.
- The Smoke Test proves the order with two checks: `SmokeTestScript` tracks whether it is attached, and a smoke-only layer that is not in `LAYER_NAMES` makes the difficult requests.

Choices made in the plan, inside these decisions:

- The request is stored as the layer's name, not as a `Ref`: the present warning needs the name, layers are never removed singly, and a leftover name cannot keep a layer alive past `verifyShutdown`.
- The smoke-only layer is one class, `LayerSwitchCheck`, registered three times (`LayerSwitchA`, `LayerSwitchB`, `LayerSwitchC`), because the examples need three layers that all notice their own calls.

## Test seams

Only the existing one: `scripts/smoke.py` runs the demo and reads its exit code and log. Inside that run:

- `SmokeTestScript` (C#, attached to `Menu`): order of the Script calls.
- `LayerSwitchCheck` (C++, new): order of the layer calls, compared with one table of steps.

Not covered by a check, so the review reads the code for them:

- The fatal error for an empty or unknown name: it would end the run.
- The `deltaTime` rule, and that the first `onAttach` runs inside the first frame.
- A request in a Script's `OnAttach` or `OnDetach`: it cannot occur today, because C# cannot switch layers. The rule holds through the same code path as for the layer hooks: `applyRequestedLayer` empties the recorded name before it calls `detachScripts`, `onDetach`, `onAttach` and `attachScripts`, so a request made in any of them stays for the next frame.

## Out of scope

- Leaving the time of `onAttach` out of `deltaTime`.
- A layer switch or `addScript` from C#.
- The duplicate Script that `addScript` in `onAttach` adds per activation.
- `Window::close` before `Engine::run`, which stays without effect.
- `default_base` in `agents/workflow.toml`.

## Tasks

| NN | Title | Effort | Blocked by |
|---|---|---|---|
| 01 | Make the lifecycle steps of the layers private | low | none |
| 02 | Apply a layer switch at the start of the next frame | medium | 01 |
| 03 | Check the order of layer switches in the Smoke Test | medium | 02 |

## Click-through checklist

Start `build/windows-debug/TestProject.exe` from its own folder, without `ORC_SMOKE_TEST`. The Smoke Test never presses a key or a button.

- `Menu`: the demo starts here, with the title "Menu" and the navigation buttons: as the base.
- `Menu`, each button of "Navigation Menu": the layer opens and its picture is as the base.
- `Menu`, the button "Menu": nothing changes and the log gets "Requested switch to already active game layer 'Menu'.": as the base.
- `RectanglesTest`, keys Left and Right: they go to `Menu` and `SpritesTest`: as the base.
- `SpritesTest`: resize the window, then go to `Menu` and to `CirclesTest`: the picture is not stretched: as the base.
- Any layer: close the window; the program ends and `logs/TestProject.log` has "Scripting: shutdown verified": as the base.
