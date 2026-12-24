# picture-check

Base: main

## Problem

The Smoke Test opens every Test Layer but does not look at what a layer draws. A broken shape, a missing letter or a wrong rotation passes `verify`, and only the human can find it, by opening the demo and looking at every layer.

## Solution

The engine can draw one frame into its own framebuffer object, hand out the pixels and save them as a PNG. During the Smoke Test the demo does this for six Test Layers. `scripts/smoke.py` then compares each new picture with the Reference Picture that the human approved, and fails when they differ. A layer without a Reference Picture is reported, but does not fail.

How the parts work together:

1. The smoke run is repeatable: every frame has the same length, and the mouse stays at one fixed point.
2. In the last frame of a layer's second visit, the demo requests a picture. The engine captures the same frame, after the scripts have drawn and before ImGui draws. The demo saves `pictures/<layer>.png` in its folder, `build/<preset>/`.
3. `scripts/smoke.py` deletes the old pictures before the run. After it, it calls `compare` in `scripts/pictures.py`.
4. The human approves with `uv run --no-project scripts/pictures.py approve <layer>`, which copies the new picture to `TestProject/reference/<layer>.png`.

### Output of the comparison

The lines start with `error: ` (the step fails) or `note: ` (the step can still pass). Paths are relative to the root of the project.

| Situation | Lines |
| :--- | :--- |
| Equal within the tolerance | none |
| More than 48 pixels differ | `error: CirclesTest: 312 pixels differ from the Reference Picture, 48 are allowed`, then `error:   reference: <path>`, `error:   new: <path>`, `error:   difference: <path>` |
| Other size | `error: CirclesTest: the new picture is 1024x768, the Reference Picture 800x600`, then the lines `reference` and `new`. No difference picture can be made. |
| No Reference Picture | `note: CirclesTest: not approved yet. New picture: <path>. The human approves it with: uv run --no-project scripts/pictures.py approve CirclesTest` |
| Not Windows | one line: `note: pictures not compared: the Reference Pictures were made on Windows. New pictures: <folder>` |
| The run did not save a picture (every platform) | `error: CirclesTest: the run saved no picture` |
| A saved picture of a layer that `scripts/pictures.py` does not list (every platform) | `error: FooTest: the run saved a picture, but LAYERS in scripts/pictures.py does not name it` |

## Decisions

- This session covers capture and comparison. An agent that looks at the pictures that differ is the next session, and is not planned here.
- The capture is a reusable part of `OrcEngine/`: own framebuffer object, pixels returned, PNG saved. `TestProject/` only chooses what to capture and when.
- C++ only, no C# binding.
- The pixels of the window itself are never read: the smoke run hides the window, and OpenGL does not guarantee the pixels of a hidden window.
- PNG for agents and humans.
- A picture holds only what the engine draws, without ImGui.
- Six layers: CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest.
- One picture per layer, from the last frame of its second visit.
- The smoke run uses a fixed 1/60 s per frame and a fixed mouse point, set every frame. The frame time is an optional engine setting, off by default.
- Tolerance: a pixel differs when a colour channel is off by more than 8 of 255; a picture fails when more than 48 pixels differ. The session checks these values with repeated runs.
- Pictures are compared only on Windows. Linux saves them and prints "not compared".
- The comparison is a Python script with Pillow, declared in the script.
- A difference fails `ai.py test` and `verify`, and prints the paths of the reference, the new and the difference picture.
- A missing Reference Picture prints "not approved yet" and does not fail.
- Only the human approves. `scripts/pictures.py approve <layer>` asks for a typed confirmation in a real terminal, and "Never do" in `agents/project.md` forbids it to agents, together with any other change of a Reference Picture.
- Reference Pictures are PNG files committed in `TestProject/reference/`.
- `ai.py` gets an optional `notes` regex per step; the matching lines are printed also when the step passes.
- The human approves the first six pictures on the session branch before merging its PR; the PR text lists the command. No task approves pictures or waits for it.
- The engine captures after `renderScripts` and before ImGui, and copies the captured frame to the window.
- Pictures are saved as RGB without alpha.
- New pictures go to a folder in `build/<preset>/`; `scripts/smoke.py` deletes the old ones before each run.
- A run that does not save one of the six pictures fails, on every platform.
- The session adds no unit tests: the project keeps having none. Accepted: nothing notices when a later change breaks the comparison.

Decided while planning, from the code:

- A layer reaches the capture as `LayerContext::pictureCapture`. It passes a callback that gets the pixels in the same frame, after the scripts have drawn. A layer cannot reach `Engine`, and the picture exists only at the end of the frame.
- `scripts/smoke.py` imports `scripts/pictures.py`, so both declare Pillow: `uv` reads only the declaration of the script it runs.
- `TestProject/reference/` starts with a `README.md`. It keeps the folder in Git before the first approval and says who may change it.

## Test seams

- **The demo run** (`scripts/smoke.py`, existing): `SmokeTestScript` checks the fixed frame time and mouse point, and the run must save the six pictures.
- **`compare` and `approve` in `scripts/pictures.py`** (new): plain functions that take folders. Task 04 checks them once with small generated pictures, in a script in `agents/scratch/` that is not committed.
- **`ai.py` output**: there are no tests of `ai.py` in the project. Task 01 checks it by hand with a temporary setting.

## Out of scope

- The agent that looks at pictures.
- A C# binding for the capture.
- Pictures of Menu, AnimationTest, AudioTest and of ImGui.
- Reference Pictures for Linux or for other graphics cards.
- Approving any picture.
- Making `Input` read-only for layers (`agents/backlog/design-input-state.md`).

## Tasks

| NN | Title | Effort | Blocked by |
| :--- | :--- | :--- | :--- |
| 01 | Print the notes of a step that passes | medium | none |
| 02 | Make the smoke run repeatable | medium | none |
| 03 | Capture a frame and save the six pictures | medium | 02 |
| 04 | Compare and approve pictures | medium | 03 |
| 05 | Fail the Smoke Test when a picture differs | medium | 01, 03, 04 |

## Click-through checklist

- `build/windows-debug/pictures/*.png` after `ai.py test`: each of the six pictures shows its layer as in the demo, upright, without ImGui windows and without see-through spots.
- **Before the merge**, approve each picture that is right, in a terminal at the root of the project: `uv run --no-project scripts/pictures.py approve <layer>`, once each for `CameraTest`, `CirclesTest`, `InputTest`, `RectanglesTest`, `SpritesTest` and `ScriptTest`. Commit the files in `TestProject/reference/` on this branch.
- `uv run --no-project scripts/ai/ai.py test` after the approval: passes and prints no "not approved yet".
- PowerShell in `build/windows-debug`: `$env:ORC_SMOKE_TEST = "1"; ./TestProject.exe; Remove-Item Env:ORC_SMOKE_TEST`. The layers go by in a visible window without a black or empty flash: the captured frame also reaches the window.
- `build/windows-debug/TestProject.exe` started normally: shapes rotate at their usual speed and the soldier in InputTest follows the mouse, as the base.
