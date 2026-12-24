# 01 · Take the base pictures and silence the getenv warning

Session: demo-layer-base · Effort: medium · Blocked by: none

## Why

The human compares pictures of all nine layers from before and after the session, so the base pictures must exist before any layer changes. The commit itself holds only the `getenv` change: MSVC reports C4996 whenever it compiles `DemoUtilities.cpp`. `std::getenv` is standard C++ and safe here, because the demo only reads the variable and never changes it.

## Read first

- `TestProject/source/DemoUtilities.cpp` lines 41-46 (edit): `isSmokeTest`
- `agents/scratch/capture_script_test.py` lines 1-150 (read): the script to adapt; its window, key and PNG functions are reused

## Callers

None: no symbol is removed or renamed.

## Change

Do the steps in this order.

1. `agents/scratch/capture_layers.py` (new, ignored by Git, throwaway). Adapt a copy of `capture_script_test.py`; leave the original alone. It takes one argument, `base` or `after`, and writes to `agents/scratch/demo-layer-base/<argument>/`.
   - `base`: copy `build/windows-debug/imgui.ini` (if it exists) to `agents/scratch/demo-layer-base/imgui.ini` before the start. `after`: copy it back before the start. The ImGui windows then have the same places in both runs.
   - Start the demo without `ORC_SMOKE_TEST` in the environment, wait for the title `Menu`, sleep 0.5 s, save `Menu.png`.
   - Open ScriptTest as the original does (End, then Enter: it is the last menu button before and after this session). Sleep 0.5 s, save `ScriptTest.png`.
   - Post Right (`VK_RIGHT` 0x27, scan code 0x14D) 10 times. After each key wait until the title has changed (at most 2 s, otherwise fail), sleep 0.5 s, and save `<title>.png` if this run has not saved that layer yet.
   - Post Left (`VK_LEFT` 0x25, scan code 0x14B) 10 times, waiting for the title in the same way, without pictures.
   - Print the titles of the Right and of the Left walk, one line each. Fail if there are not nine pictures. Close with `WM_CLOSE`, and kill only the process the script started if it does not end.
2. Run `uv run --no-project scripts/ai/ai.py build`, then `uv run --no-project agents/scratch/capture_layers.py base`. This run of the demo is part of the task; the human allowed it. Open two of the pictures to see that they are not black.
3. Only then edit `TestProject/source/DemoUtilities.cpp`, `isSmokeTest`: silence warning 4996 for the `std::getenv` line only, inside `#ifdef _MSC_VER`, so that GCC and Clang never see the pragma. Add a comment with the reason from **Why**. Try `#pragma warning(suppress : 4996)` first; if the build still shows C4996, use `#pragma warning(push)`, `disable : 4996` and `pop` around the line. Do not use `_dupenv_s` or `_CRT_SECURE_NO_WARNINGS`.

## Tests

There are no unit tests; these are runs with an expected result. Put the results in the report.

- `base pictures`: nine files in `agents/scratch/demo-layer-base/base/`. The Right walk from ScriptTest prints Menu, RectanglesTest, SpritesTest, AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest.
- `no C4996`: directly after the edit run `uv run --no-project scripts/ai/ai.py build`. `agents/scratch/logs/build.log` then has a line that builds `DemoUtilities.cpp` and no `C4996`. Look before `verify` runs: a later build replaces the log and does not compile the file again.
- `Smoke Test`: `verify` passes; it still depends on `isSmokeTest()`.

## Done when

- `agents/scratch/demo-layer-base/base/` holds nine PNG files, taken before any change to a layer.
- The build that compiled `DemoUtilities.cpp` shows no C4996.
- `isSmokeTest` still calls `std::getenv`. Every `#pragma warning` in `DemoUtilities.cpp` names only 4996 or is its `push`/`pop`, covers only that call, and stands inside `#ifdef _MSC_VER`, so GCC and Clang never see an unknown pragma. A comment there gives the reason: standard C++, and the demo only reads the variable and never changes it.
- A search for `_CRT_SECURE_NO_WARNINGS` and `_dupenv_s` in `TestProject`, `cmake` and `CMakeLists.txt` finds nothing.
- `git status` shows no product change besides `TestProject/source/DemoUtilities.cpp`.

## Test filter

None: the full suite.

## Out of scope

Everything else in `DemoUtilities.cpp` (tasks 03 and 04), the pictures after the change (task 06), and the backlog files (`finish` moves them).

## Stop if

- The capture script cannot reach all nine layers after three tries. Without base pictures no layer may change.
- Another `TestProject.exe` that you did not start is running: it locks the build. Ask the human to close it.
