# 05 · Fail the Smoke Test when a picture differs

Session: picture-check · Effort: medium · Blocked by: 01, 03, 04

## Why

This connects the parts: `ai.py test`, and so `verify`, fails when a layer draws something else than its Reference Picture. The limits are only starting values, so this task also checks them with repeated runs.

## Read first

- `scripts/smoke.py` lines 1-57 (edit): `main`
- `scripts/pictures.py` (read): `new_pictures`, `compare`, `REFERENCES`, the two limits (task 04)
- `agents/workflow.toml` lines 78-100 (edit): the `demo` step
- `agents/docs/smoke-test.md` lines 1-40 (edit): "Purpose" and the "Pass" rule
- `agents/project.md` lines 30-42 (edit): "Tests"
- `TestProject/source/CirclesTest.cpp` lines 1-90 (read): a shape to change for a test

## Callers

Nothing is removed or renamed.

## Change

- `scripts/smoke.py`:
  - The same block with `pillow>=11` as in `scripts/pictures.py`, before the docstring: `uv` reads only the block of the script it runs. `import pictures`.
  - Before the start, delete the folder `pictures.new_pictures(preset)` if it exists. Do not ignore an error (a picture that is open in a viewer): a failed capture must not pass with an old picture.
  - After the run, only when there are no other problems, print the lines of `pictures.compare(pictures.new_pictures(preset), pictures.REFERENCES)`. After a crash the missing pictures would only hide the cause. Exit code 1 when one of the lines starts with `error: `. The log of the demo is printed only for the other problems, as now.
  - The docstring says that the run also compares the pictures.
- `agents/workflow.toml`, `demo` step: `notes = '^note: '`. The `errors` regex already matches `^error: `. The comment that explains the key is done (task 01).
- `agents/docs/smoke-test.md`: "Purpose" and the "Pass" rule: "What a layer draws is not checked" becomes untrue. The rule names the six pictures, the comparison, and that a missing Reference Picture does not fail.
- `agents/project.md`, "Tests" (the words "There are no unit tests" stay): the sentence that lists when the test step fails, and "does not look at the picture". True now: the six pictures are compared; what AnimationTest, AudioTest, Menu and ImGui show is still checked by the human. A new layer that draws something is added to `PICTURE_LAYERS` and `LAYERS`.

## Tests

Task 04 checked the rules of the comparison with generated pictures. Here the whole run is checked, without touching `TestProject/reference`. The project gets no unit tests.

Write `agents/scratch/picture_check.py` (not committed, with the Pillow block; it puts `scripts/` on `sys.path` as the docstring of `scripts/demo.py` shows). It sets `pictures.REFERENCES` to `agents/scratch/picture-check/reference` and calls `smoke.main()`. With the argument `save` it instead copies the current new pictures into that folder. With `measure` it runs the Smoke Test five times and prints, for each layer and run, the largest channel difference and the number of pixels over `CHANNEL_TOLERANCE`, compared with the saved pictures.

- **No Reference Picture:** `ai.py test` exits 0 and prints six lines with "not approved yet", one for each layer.
- **Two runs in a row:** `ai.py test`, `save`, then the script: exit code 0 and no `error: ` line for any of the six layers.
- **Limits:** `measure`: each layer stays at 0 differing pixels, or far below 48, in all five runs. Put the numbers into the report.
- **Changed shape:** change the radius of one circle in `TestProject/source/CirclesTest.cpp`, build, run the script. Exit code 1; the lines name CirclesTest only and give three paths that exist. Open the difference picture: the changed circle is red. Revert and build again.
- **Missing picture:** take SpritesTest out of `PICTURE_LAYERS` in `TestProject/source/DemoUtilities.cpp`, build, run `ai.py test`. It fails and prints `error: SpritesTest: the run saved no picture`, although the run before saved one. Revert and build again.

## Done when

- The five checks gave the expected result, and the temporary edits are reverted.
- `ai.py verify` exits 0 and prints the six "not approved yet" lines.
- A search for "does not look at the picture" and "What a layer draws is not checked" outside `agents/sessions/` finds nothing.
- `TestProject/reference/` still holds only `README.md`.
- The report hands the approval over under `## Open questions`, as a decision for the human: "Before the merge, approve the six pictures with `uv run --no-project scripts/pictures.py approve <layer>` and commit them; the PR text must list this command (checklist in `spec.md`)."

## Test filter

None: no step has a filter.

## Out of scope

- Approving the first six pictures: the human does it on the session branch before the merge (checklist in `spec.md`).
- Changing a limit without the human.

## Stop if

- Two runs without a code change differ in more than 48 pixels, or by a number that changes from run to run and comes close to 48. Report the layer, the numbers and the difference picture; do not raise a limit.
- A run becomes so slow that it gets near `TIMEOUT_SECONDS` (30 s).
