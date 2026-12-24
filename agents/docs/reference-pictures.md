# reference-pictures

## Purpose

The six pictures that the smoke run saves, their comparison with the Reference Pictures and the approval by the human. The run itself is in [smoke-test](smoke-test.md).

## Key types

- `PICTURE_LAYERS` (`TestProject/source/DemoUtilities.cpp`): the layers that the smoke run saves as a picture.
- `scripts/pictures.py` compares the pictures of the last run with the Reference Pictures in `TestProject/reference/` (`compare`) and lets the human approve one (`approve <layer>`). For a picture that differs it saves one in the folder "differences" next to the new pictures: the Reference Picture in dark grey, the differing pixels in red.

## Relationships

- `scripts/smoke.py` compares the pictures through `scripts/pictures.py`. Before the start it deletes the pictures of the run before, so that an old picture cannot pass as a new one.
- The capture itself is in [engine](engine.md).

## Rules

- In the last frame of the second visit, each layer in `PICTURE_LAYERS` is saved as `<layer>.png` in the folder "pictures" of `build/<preset>`, with a log line. The other layers draw nothing without ImGui, or are only navigation.
- A layer with a picture is named in `PICTURE_LAYERS` and in `LAYERS` (`scripts/pictures.py`). The comparison fails when only one of them names it, so that no picture is left out unnoticed.
- Only the human approves a Reference Picture, by typing the name of the layer in a terminal: an agent could otherwise hide its own bug.
- Pictures are compared only on Windows, where the Reference Pictures were made: another graphics card or driver can draw edges differently.
- A pixel differs when a colour channel is off by more than 8 of 255, and a picture fails when more than 48 pixels differ. The limits are tight because a loose one hides a broken letter in a small label.
- The pictures of CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest and ScriptTest are compared: a picture that differs from its Reference Picture, or that the run did not save, fails the run. A missing Reference Picture does not fail: the run prints a note that the picture is not approved yet. The pictures are compared after every run. When the run has other problems, those are printed first: after a crash the lines about missing pictures would hide the cause.
