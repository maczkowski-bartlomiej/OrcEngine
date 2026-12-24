Status: stopped
verify: exit 0

Stopped by "Stop if": the `AudioTest` picture has a difference that is not in the task's list (see Open questions). The code change is complete.

- `capture_layers.py after`: first run exit 1 ("ScriptTest did not open", cause not found), second run exit 0. Nine pictures, taken after the last change; both walks print the ring of task 03.
- Files changed: 2 (`CameraTest.cpp`, `ScriptTestScript.cs`), none outside **Read first**. Deviations: none.
- Beyond **Done when**: `agents/scratch/diff_final.py` (compares all nine pictures; side by side in `demo-layer-base/final/`) and `pause_color.py` (repeats the walk into `walk/`).

Differences between `base/` and `after/`:
- All nine: the buttons Menu and InputTest are swapped (expected).
- `CameraTest`: first letter of the second help line (expected; "Camera info" covers part of that line).
- `RectanglesTest`: "Black + Negative Border" has no border; the rotating shape has another angle (expected).
- `CirclesTest`, `SpritesTest`, `ScriptTest`: angle of the rotating shapes (expected).
- `InputTest`: soldier's angle and mouse position (expected).
- `AudioTest`: the button "Pause" of "Master bus control" is bright blue in `base/` and dark blue in `after/`. **Not in the list.**

UI changes for the human to check (not tested here): `CameraTest` moves 250 px/s and rotates 45 degrees/s; one scroll step up from the start gives zoom 1.1, one step down brings back 1.0; Q counterclockwise and E clockwise in `CameraTest` and `ScriptTest`.

## Open questions

- Is the `AudioTest` difference accepted? It looks like an effect of the mouse, not of the code. Five more walks with the same build: "Pause" was bright, as in `base/`, in the one run where the cursor stayed still until after that picture, and dark in the four where it moved. Likely cause, not checked in the ImGui source: moving the mouse removes the keyboard highlight. If accepted, the work can be committed as it is; otherwise retake the pictures without touching the mouse.
- `agents/scratch/capture_layers.py` is not reliable while the PC is in use: besides the first run above, one of the five extra walks (the one with the bright button) ended with exit 1 after the `AudioTest` picture; its message was not kept.
