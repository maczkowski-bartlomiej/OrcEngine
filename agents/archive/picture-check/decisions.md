# picture-check

Goal: the Smoke Test saves a picture of what each Test Layer draws and fails when one differs from the Reference Picture the human approved.

Base: main

Touches: rendering, window-camera, engine, input, test-project, smoke-test, build

## Decisions

- Two sessions. This one: capture and comparison. The next one: a cheap agent that looks only at the pictures that differ and answers in text. Reason: the agent needs this session's pictures and report. Do not plan the agent here.
- The capture is a reusable part of `OrcEngine/`: draw into an own framebuffer object, return the pixels, save a PNG. `TestProject/` only chooses what to capture and when. Reason: the future game can use it.
- C++ only, no C# binding. Reason: nothing needs one yet.
- Never read the pixels of the window itself. Reason: the smoke run hides the window (`ORC_HIDDEN_RUN`), and OpenGL does not guarantee the pixels of a hidden window.
- PNG for agents and humans: an agent cannot view a raw pixel buffer.
- The picture holds only what the engine draws, without ImGui. Reason: the ImGui windows show live values and take their layout from `imgui.ini`, which would give false failures.
- Six layers are captured: CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest. AnimationTest and AudioTest draw nothing without ImGui; Menu is only navigation.
- One picture per layer, from the last frame of the second visit of the smoke tour. Reason: it also catches a layer that breaks when it is opened again.
- The smoke run uses a fixed 1/60 s per frame and a fixed mouse point. Reason: rotating shapes depend on the real frame time, and the InputTest player turns towards the real mouse. The frame time is an optional engine setting, off by default.
- Tolerance: a pixel differs when a colour channel is off by more than 8 of 255; a picture fails when more than 48 pixels differ (0.01 % of 800x600). Starting values: the session checks them with repeated runs. Reason for the tight limit: a loose one hides a broken letter in a small label.
- Pictures are compared only on Windows, against pictures from the human's NVIDIA RTX 5060 Ti. Linux saves them and prints "not compared". Reason: another GPU or driver can draw edges differently.
- The comparison is a Python script with Pillow, declared in the script so that `uv` downloads it. Rejected: standard library only, because it means more code of our own.
- A difference fails `ai.py test`, and so `verify`, and prints the paths of the reference, the new and the difference picture. Rejected: a warning, because it is easy to miss.
- A missing Reference Picture prints "not approved yet" and does not fail. Reason: otherwise no agent could pass `verify` before the human's first approval, and every new layer would block the same way.
- Only the human approves. `scripts/pictures.py approve <layer>` asks for a typed confirmation in a real terminal, and a rule in "Never do" of `agents/project.md` forbids it to agents, together with any other change of a Reference Picture. Reason: an agent could otherwise "fix" a failure by approving its own bug.
- Reference Pictures are PNG files committed in `TestProject/reference/`.
- `ai.py` gets an optional `notes` regex per step in `agents/workflow.toml`: the matching output lines are printed also when the step passes. The demo step uses it for "not approved yet" and "not compared". Reason: `_run_logged` prints nothing of a step that passes, so nobody would see that a layer has no Reference Picture.
- The human approves the first six pictures on the session branch before merging its PR; the PR text lists the command. No task approves pictures or waits for it.
- The engine captures after `renderScripts` and before ImGui. Reason: ScriptTest draws in the script scene, after `onRender`.
- The captured frame is also copied to the window. Reason: a game with a visible window must not flicker.
- Pictures are saved as RGB without alpha. Reason: blending also writes alpha, so translucent shapes would leave holes in the PNG.
- The smoke run sets the fixed mouse point every frame. Reason: a poll can overwrite a point that is set once.
- New pictures go to a folder in `build/<preset>/`; `scripts/smoke.py` deletes the old ones before each run. Reason: a failed capture must not pass with an old picture.
- A run that does not save one of the six pictures fails, on every platform.

## Examples to check

- Two smoke runs in a row without a code change: no picture differs, for all six layers.
- A picture with 48 differing pixels passes; one with 49 fails. A channel off by 8 is equal; off by 9 differs.
- A picture whose size is not that of its Reference Picture fails.
- A changed shape in one layer: `ai.py test` exits with an error, names that layer only and prints three paths.
- No Reference Picture: `ai.py test` exits 0 and prints "not approved yet" with the layer's name.
- `scripts/pictures.py approve <layer>` without a real terminal: refuses and changes no file.

## Answers to the Planner

- Open question 1: no. The session adds no unit tests: no `scripts/test_pictures.py`, no second `[[test]]` step, and the "no unit tests" lines in `agents/project.md` and `CODING_STANDARDS.md` stay. The same cases are checked once during the session with a script in `agents/scratch/`, which is not committed. Reason: the human's choice; the project keeps having no unit tests. Accepted: nothing notices when a later change breaks the comparison.
