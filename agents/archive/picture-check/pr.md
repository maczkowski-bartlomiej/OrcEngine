Compare what the Test Layers draw with approved pictures

## Summary

The Smoke Test now saves a picture of what six Test Layers draw and fails when one differs from the Reference Picture the human approved.

- 01: `ai.py` can print chosen lines of a step also when the step passes (the `notes` setting).
- 02: The smoke run uses a fixed frame time and a fixed mouse point, so it is repeatable.
- 03: The engine can capture one frame without ImGui and save it as a PNG; the demo saves six pictures.
- 04: `scripts/pictures.py` compares pictures and lets the human approve one.
- 05: The Smoke Test runs the comparison and fails on a difference.
- 06: The Reference Picture rules have their own module card.
- 07: Review fixes. The comparison now runs after every smoke run, also when the run has another problem, which is printed first.

```
demo (smoke run) -> build/<preset>/pictures/<layer>.png
                                  |
                       scripts/smoke.py: compare
                                  |
                    TestProject/reference/<layer>.png <- approved by the human
```

## Evidence

- Tasks 01 to 05 and 07: `ai.py verify` exits 0. Task 06 (docs only): `ai.py check` exits 0.
- No unit tests were added, as decided in the spec. `SmokeTestScript` now checks the fixed frame time and mouse point, and a run that does not save all six pictures fails.
- The Standards review had 4 findings, all fixed. The Spec review had 5 low findings: 2 fixed, 2 left as harmless, 1 listed below.

## For the human to check

**Before the merge**

- [ ] `build/windows-debug/pictures/*.png` after `ai.py test`: each of the six pictures shows its layer as in the demo, upright, without ImGui windows and without see-through spots.
- [ ] Approve each picture that is right, in a terminal at the root of the project, then commit the files in `TestProject/reference/` on this branch. Until then a missing Reference Picture only prints "not approved yet" and does not fail.

  ```
  uv run --no-project scripts/pictures.py approve CameraTest
  uv run --no-project scripts/pictures.py approve CirclesTest
  uv run --no-project scripts/pictures.py approve InputTest
  uv run --no-project scripts/pictures.py approve RectanglesTest
  uv run --no-project scripts/pictures.py approve SpritesTest
  uv run --no-project scripts/pictures.py approve ScriptTest
  ```

- [ ] `uv run --no-project scripts/ai/ai.py test` after the approval: passes and prints no "not approved yet".

**In the demo**

- [ ] PowerShell in `build/windows-debug`: `$env:ORC_SMOKE_TEST = "1"; ./TestProject.exe; Remove-Item Env:ORC_SMOKE_TEST`. The layers go by in a visible window without a black or empty flash: the captured frame also reaches the window. Not checked by the agents, whose runs are hidden.
- [ ] `build/windows-debug/TestProject.exe` started normally: shapes rotate at their usual speed and the soldier in InputTest follows the mouse, as the base.

**Decision**

- [ ] When a game calls `setClearColor` in `onUpdate` of the captured frame, the picture gets the new color, while an uncaptured frame would still show the old one (`OrcEngine/source/Orc/Graphics/PictureCapture.cpp`, line 37). The demo is not affected. Is this acceptable?

## Merge Danger

- **Door:** two-way. No saved data or existing interface depends on the change; reverting the branch removes it.
- **Blast Radius:** the engine's frame end when a picture is requested, the smoke run, and the test step of `ai.py`. The fixed frame time is off by default. After the approval, a change that alters one of the six pictures fails `verify` on Windows until the human approves the new picture; another graphics card can also cause differences.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
