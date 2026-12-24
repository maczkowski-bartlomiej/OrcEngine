# smoke-test

## Purpose

The automated run of the demo, started with `ORC_SMOKE_TEST` set: it opens every layer, calls the script bindings, checks layer switches and saves six pictures, then closes itself. The pictures are compared with the Reference Pictures. The demo itself is in [test-project](test-project.md).

## Key types

- `SmokeTestScript` (`TestProject/TestProject.Scripts/SmokeTestScript.cs`): attached to `Menu`.
- `LayerSwitchCheck` (`TestProject/source/LayerSwitchCheck.cpp`): only in the smoke run, registered three times (`LayerSwitchA`, `LayerSwitchB`, `LayerSwitchC`; the names are in `NAMES` in `TestProject/include/LayerSwitchCheck.hpp`). Checks every hook call of the three against one table of steps, some of which request a layer or close the window: several requests in one frame, requests in `onAttach` and `onDetach`, and one when the window closes. A new case for layer switches goes into that table.

## Relationships

- `scripts/smoke.py` runs the demo, checks the result and compares the pictures through `scripts/pictures.py`. Before the start it deletes the pictures of the run before, so that an old picture cannot pass as a new one. It is the `[[test]]` step in `agents/workflow.toml`, so `ai.py verify` includes it.
- `scripts/demo.py` starts the demo for `scripts/smoke.py` and for picture scripts. It sets `ORC_HIDDEN_RUN`: the demo then keeps its window hidden and sends C++ runtime messages to stderr (`TestProject/source/main.cpp`). The dialogs of Windows itself are turned off in the script, because the demo inherits that mode. A demo started by hand has its window and dialogs.
- `scripts/pictures.py` compares the pictures of the last run with the Reference Pictures in `TestProject/reference/` (`compare`) and lets the human approve one (`approve <layer>`). For a picture that differs it saves one in the folder "differences" next to the new pictures: the Reference Picture in dark grey, the differing pixels in red.
- The rules that `LayerSwitchCheck` checks are in [layers](layers.md).

## Rules

- `Menu` attaches `SmokeTestScript` only in a smoke run; every frame it calls input, bus, camera and drawing bindings. Its `OnAttach` checks values with `Check`, which aborts the run.
- `SmokeTestScript` also checks that it is called only while attached, and that each visit to `Menu` has 5 updates and renders (the same number as `FRAMES_PER_LAYER` in `TestProject/source/DemoUtilities.cpp`).
- The run is repeatable, except for `Animator`, which keeps real time: every frame counts as 1/60 s (`Config::fixedFrameTime`, set in `TestProject/source/main.cpp`) and the mouse is at (600, 100) in every update of a Test Layer (`advanceSmokeTest` in `TestProject/source/DemoUtilities.cpp`). `SmokeTestScript` checks both in every update, so change its constants together with them. A hidden run without `ORC_SMOKE_TEST` keeps real time and the real mouse.
- With `ORC_SMOKE_TEST` set, `handleLayerNavigation` opens every layer in `LAYER_NAMES` twice for a few frames each, ignores Left/Right and then requests `LayerSwitchA`. `TestLayer` calls it in its `final` `onUpdate` (`TestProject/source/TestLayer.cpp`), so a layer cannot forget it and stop the tour. `LayerSwitchCheck` closes the window at its last frame.
- In the last frame of the second visit, each layer in `PICTURE_LAYERS` (`TestProject/source/DemoUtilities.cpp`) is saved as `<layer>.png` in the folder "pictures" of `build/<preset>`, with a log line. The other layers draw nothing without ImGui, or are only navigation. The capture itself is in [engine](engine.md).
- A layer with a picture is named in `PICTURE_LAYERS` and in `LAYERS` (`scripts/pictures.py`). The comparison fails when only one of them names it, so that no picture is left out unnoticed.
- Only the human approves a Reference Picture, by typing the name of the layer in a terminal: an agent could otherwise hide its own bug.
- Pictures are compared only on Windows, where the Reference Pictures were made: another graphics card or driver can draw edges differently.
- A pixel differs when a colour channel is off by more than 8 of 255, and a picture fails when more than 48 pixels differ. The limits are tight because a loose one hides a broken letter in a small label.
- `Menu` is never the first of `LAYER_NAMES` (`TestProject/source/DemoUtilities.cpp`): the run starts on `Menu` and first requests the first name. A request for the active layer does nothing, so that visit would have 10 updates, and `SmokeTestScript` fails at any number other than 5.
- A layer only for the Smoke Test is registered in the `isSmokeTest()` block of `Menu` (`TestProject/source/Menu.cpp`) and stays out of `LAYER_NAMES` and the ring.
- Pass: exit code 0, no ERROR or FATAL line, the log has the lines in `EXPECTED` (`scripts/smoke.py`), and exactly one WARNING line contains `LayerSwitch`; other warnings do not count. Then the pictures of CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest and ScriptTest are compared: a picture that differs from its Reference Picture, or that the run did not save, fails the run. A missing Reference Picture does not fail: the run prints a note that the picture is not approved yet. The pictures are not compared when the run failed for another reason.
