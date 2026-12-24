Status: done
verify: exit 0

- `base pictures`: `capture_layers.py base` exit 0, nine 800x600 files in `agents/scratch/demo-layer-base/base/`, taken before the edit. Opened Menu, SpritesTest and AnimationTest: not black.
  - Right: Menu, RectanglesTest, SpritesTest, AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest
  - Left: Menu, InputTest, CirclesTest, CameraTest, AudioTest, AnimationTest, SpritesTest, RectanglesTest, Menu, InputTest
- `no C4996`: `build` exit 0; `build.log` has the line that builds `DemoUtilities.cpp` and no `C4996`. `suppress` was tried first and still showed C4996, so the code uses `push`, `disable : 4996`, `pop`.
- `Smoke Test`: passed as part of `verify`.
- Search for `_CRT_SECURE_NO_WARNINGS` and `_dupenv_s` in `TestProject`, `cmake`, `CMakeLists.txt`: nothing.
- Files changed: 1 (`TestProject/source/DemoUtilities.cpp`); none outside **Read first**. The capture script is new and ignored by Git.
- Beyond **Done when**: nothing.
- Deviations: the first capture run failed in the Left walk, after all nine pictures. The script sent the next key directly after the key-up, so the demo saw no new press. It now waits 0.1 s after each key-up; the second run replaced all pictures.
- For the comparison in task 06: AnimationTest draws only the Navigation Menu, by design. SpritesTest has a rotating sprite, so its angle can differ between runs.
- UI changes: none.

## Open questions

None.
