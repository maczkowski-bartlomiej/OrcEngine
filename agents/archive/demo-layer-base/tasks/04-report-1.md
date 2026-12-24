Status: done
verify: exit 0

- `Smoke Test`: passed inside `verify` (full suite, no filter).
- `29 cells`: `.add(` found 11 times in `CirclesTest.cpp`, 12 in `RectanglesTest.cpp`, 6 in `SpritesTest.cpp`.
- `pictures as the base`: `capture_layers.py after` exit 0. A pixel comparison per grid cell finds differences only in:
  - circle 11, rectangle 4 and sprite 4 (angle), and "Black + Negative Border" (no border now): allowed.
  - the swapped menu buttons Menu and InputTest: allowed.
  - **not on the allowed list:** the ScriptTest button of the navigation menu is bright blue in `RectanglesTest.png` and `SpritesTest.png`. Not caused by this change: ImGui draws the button selected by keyboard as hovered until the mouse moves. In four more walks it came and went, also on `Menu`, `ScriptTest` and `AnimationTest`, which this task does not touch.
  - Rectangles 10 to 12 and sprite 3 have no differing pixels outside the menu window.
- The searches of "Done when" give the expected results.
- Files changed: 10 (9 edited, `TestProject/include/LabeledGrid.hpp` new); none outside **Read first** and **Callers**.
- Beyond "Done when": nothing. The capture of task 03 in `after/` is overwritten; helper scripts are in `agents/scratch/`.
- Deviations: none in the code. I did not stop for the button highlight, because its cause is known and outside this change.
- UI to look at: `RectanglesTest`, "Black + Negative Border" has no white border any more. The menu window covers part of the left column in the pictures; move it to see rectangles 5 and 9, circles 5 and 9 and sprite 5 in full.

## Open questions

None.
