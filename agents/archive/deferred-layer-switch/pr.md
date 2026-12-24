Apply a layer switch at the start of the next frame

## Summary

A Game Layer switch used to take effect in the middle of a frame, so Scripts got `OnUpdate` and `OnRender` after `OnDetach`. Now a switch is only requested during a frame, and `Engine::run` applies it at the start of the next one.

- 01: the lifecycle steps of `GameLayer` and `GameLayerManager` that must run in a fixed order are private.
- 02: `setActiveLayer` is now `requestActiveLayer`. It records the layer; the switch happens at the start of the next frame, and the last request in a frame wins.
- 03: the Smoke Test checks the order of layer switches with three smoke-only layers.
- 04: the layer rules and the Smoke Test rules have their own module cards, because two cards were over the size limit.
- 05: review fixes: the smoke layer names are declared once, and the Smoke Test fails on an extra warning about these layers.

## Evidence

- Tasks 01, 02, 03 and 05: `verify` (check, build, Smoke Test) exits 0. Task 04 (docs only): `check` exits 0.
- `SmokeTestScript` checks that a Script gets no `OnUpdate`, `OnRender` or `OnDetach` while detached, and no `OnAttach` while attached.
- `LayerSwitchCheck` compares the layer calls with a table of steps: several requests in one frame, and requests made in `onAttach` and `onDetach`.
- `scripts/smoke.py` allows exactly one warning about the smoke layers, the expected one.
- Checked by reading the code only: the fatal error for an empty or unknown layer name, the `deltaTime` rule, and that the first `onAttach` runs inside the first frame.

## For the human to check

- A switch by menu button or Left/Right now shows one frame later.
- A smoke run shows empty frames of the three smoke-only layers before it closes. A normal run does not.
- One build in task 03 failed once with `LNK1104: cannot open file 'TestProject.exe'`; the same build then passed. The cause was not found.

Click-through: start `build/windows-debug/TestProject.exe` from its own folder, without `ORC_SMOKE_TEST`. The Smoke Test never presses a key or a button.

- `Menu`: the demo starts here, with the title "Menu" and the navigation buttons: as the base.
- `Menu`, each button of "Navigation Menu": the layer opens and its picture is as the base.
- `Menu`, the button "Menu": nothing changes and the log gets "Requested switch to already active game layer 'Menu'.": as the base.
- `RectanglesTest`, keys Left and Right: they go to `Menu` and `SpritesTest`: as the base.
- `SpritesTest`: resize the window, then go to `Menu` and to `CirclesTest`: the picture is not stretched: as the base.
- Any layer: close the window; the program ends and `logs/TestProject.log` has "Scripting: shutdown verified": as the base.

## Merge Danger

- **Door:** two-way. No data or file format changes, so a revert restores the old behaviour.
- **Blast Radius:** every game built on the engine. `setActiveLayer` is gone without an alias, and the lifecycle steps are no longer public, so code that used them does not compile. The first layer's `onAttach` now runs inside the first frame, and its time counts into the first `deltaTime`.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
