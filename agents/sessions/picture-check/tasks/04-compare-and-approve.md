# 04 · Compare and approve pictures

Session: picture-check · Effort: medium · Blocked by: 03

## Why

The Smoke Test needs one place that knows when a new picture differs from its Reference Picture, and the human needs a safe way to approve a picture. An agent must not be able to "fix" a failure by approving its own bug.

## Read first

- `scripts/demo.py` lines 1-27 (read): `ROOT`, `WINDOWS`, `DEFAULT_PRESET`, `folder(preset)`; the docstring shows how a script in `agents/scratch/` imports from `scripts/`
- `scripts/smoke.py` lines 1-57 (read): the style of the project's scripts; task 05 calls `compare` from here
- `agents/project.md` lines 9-24 (edit): "Stack", "Never do"
- `agents/docs/smoke-test.md` lines 12-25 (edit): "Relationships", "Rules"
- `agents/docs/README.md` line 19 (edit): the row of the smoke-test card

## Callers

None: the files are new.

## Change

**`scripts/pictures.py`** (new). It starts with this block, and the docstring names both commands:

```python
# /// script
# requires-python = ">=3.11"
# dependencies = ["pillow>=11"]
# ///
```

- Constants: `LAYERS` (CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest; the same names as `PICTURE_LAYERS` in `TestProject/source/DemoUtilities.cpp`, task 03), `REFERENCES = demo.ROOT / "TestProject/reference"`, `CHANNEL_TOLERANCE = 8`, `PIXEL_TOLERANCE = 48`. A comment gives the reason for the tight limit: a loose one hides a broken letter in a small label.
- `new_pictures(preset: str = demo.DEFAULT_PRESET) -> Path`: `demo.folder(preset) / "pictures"`. Task 05 uses it too.
- `compare(pictures: Path, references: Path, compared: bool = demo.WINDOWS) -> list[str]`: returns the lines of the table "Output of the comparison" in `spec.md`, with exactly those texts, in the order of `LAYERS`. It prints nothing.
  - First the checks for every platform: a missing picture, and a picture that `LAYERS` does not name. Only files directly in the folder count.
  - Without `compared`, one `note: ` line and nothing more.
  - Otherwise compare each picture that exists. Per pixel the largest channel difference counts: `ImageChops.difference`, `split`, `ImageChops.lighter`, a threshold with `point`, and the count from `histogram()[255]` (tried with Pillow 13.0.0: 49 pixels off by 9 count, 49 off by 8 do not).
  - The difference picture is `<pictures>/differences/<layer>.png`: the Reference Picture in dark grey with the differing pixels in red. Delete that folder at the start, so that it holds only the current differences. It must be deletable: do not ignore an error.
- `approve(layer: str, pictures: Path, references: Path) -> list[str]`: returns `error: ` lines, or the line that says what was approved.
  - Before anything else: refuse when stdin or stdout is not a terminal (`isatty`), with `error: only the human approves pictures, in a terminal`.
  - Refuse a name that is not in `LAYERS`, and a layer without a new picture.
  - Show the path of the new picture and ask the human to type the name of the layer. Any other answer: refuse, change nothing.
  - Copy the new picture to `<references>/<layer>.png` and say that the file must be committed.
- Paths in the lines are relative to `demo.ROOT` with `/`; a path outside it is printed in full.
- Commands, with `argparse`: `compare [preset]` and `approve <layer> [preset]`. Exit code 1 when a line starts with `error: `.

**`TestProject/reference/README.md`** (new, short): what a Reference Picture is, that only the human changes files here and with which command, and that they are made on Windows with the human's NVIDIA RTX 5060 Ti. It also keeps the folder in Git before the first approval. Add no PNG.

**Docs**

- `agents/project.md`, "Never do": never run `scripts/pictures.py approve`, and never add, change or delete a PNG in `TestProject/reference` in any other way: only the human approves, because an agent could otherwise hide its own bug. "Stack": the scripts run with `uv`; `scripts/pictures.py` and `scripts/smoke.py` (from task 05 on) need Pillow, which `uv` downloads the first time. Task 05 owns "Tests" in this file.
- `agents/docs/smoke-test.md`: `scripts/pictures.py` under "Relationships". Rules with their reasons: only the human approves; compared only on Windows, because another graphics card or driver can draw edges differently; the two limits; a layer with a picture is named in `PICTURE_LAYERS` and in `LAYERS`. Do not change the "Pass" rule (task 05).
- `agents/docs/README.md`: `scripts/pictures.py` and `TestProject/reference/` in the "Code" column of the smoke-test row.

## Tests

The human decided against unit tests: add no test file under `scripts/`, no `[[test]]` step, and leave the "no unit tests" lines in `agents/project.md` and `CODING_STANDARDS.md` as they are.

Check the cases once with `agents/scratch/picture_cases.py`, which is not committed. It has the Pillow block, imports `pictures`, prints one line `ok <case>` or `FAILED <case>` for each case, and exits 1 when one failed. Each case uses a fresh temporary folder with the folders `new` and `reference`, never `TestProject/reference` or `build/`.

Its builder: `save_pictures(folder: Path, changed: Mapping[str, int] = {}, by: int = 100, size: tuple[int, int] = (80, 60)) -> None`. It saves a grey (100, 100, 100) picture for each of `pictures.LAYERS`; in a layer named in `changed`, the red channel of that many pixels is higher by `by`. Unless a case says otherwise, only CirclesTest is changed and `compared=True` is passed.

- `equal`: no lines.
- `48_pixels`: 48 differing pixels, no lines.
- `49_pixels`: the first line is `error: CirclesTest: 49 pixels differ from the Reference Picture, 48 are allowed`.
- `312_pixels`: the first line is `error: CirclesTest: 312 pixels differ from the Reference Picture, 48 are allowed`.
- `off_by_8`: 49 pixels, `by=8`, no lines.
- `off_by_9`: 49 pixels, `by=9`, fails.
- `one_layer_three_paths`: exactly four lines, no other layer in them, and the three files exist.
- `relative_paths`: `pictures.demo.ROOT` is replaced by the temporary folder. The last three lines are `error:   reference: reference/CirclesTest.png`, `error:   new: new/CirclesTest.png` and `error:   difference: new/differences/CirclesTest.png`.
- `other_size`: new pictures of 1024x768, Reference Pictures of 800x600. For CirclesTest exactly three lines: `error: CirclesTest: the new picture is 1024x768, the Reference Picture 800x600`, then `reference` and `new`; no file `differences/CirclesTest.png`.
- `no_reference`: only the Reference Picture of CirclesTest is missing. Exactly one line: `note: CirclesTest: not approved yet. New picture: <path>. The human approves it with: uv run --no-project scripts/pictures.py approve CirclesTest`.
- `missing_picture`: `error: CirclesTest: the run saved no picture`, with `compared` true and false.
- `unlisted_picture`: a file `FooTest.png` among the new pictures gives `error: FooTest: the run saved a picture, but LAYERS in scripts/pictures.py does not name it`, with `compared` true and false.
- `not_windows`: `compared=False` and a changed layer: exactly one line, `note: pictures not compared: the Reference Pictures were made on Windows. New pictures: <folder>`, with the folder of the new pictures.
- `approve_without_terminal`: stdin is an `io.StringIO("CirclesTest\n")`, which is no terminal. An `error: ` line, and the Reference Picture keeps its bytes.
- `approve_wrong_answer`: a terminal (mocked) and another name typed. An `error: ` line, and the Reference Picture keeps its bytes.
- `approve_right_answer`: a terminal (mocked) and the right name. The Reference Picture then has the bytes of the new picture.

Also `uv run --no-project scripts/pictures.py approve CirclesTest` with an empty stdin (`< /dev/null`): it refuses with exit code 1, and `git status` shows no new file in `TestProject/reference/`. This is the one time an agent runs the command. Do it before you add the rule to "Never do".

## Done when

- `agents/scratch/picture_cases.py` prints `ok` for every case, and the report lists them: `equal`, `48_pixels`, `49_pixels`, `312_pixels`, `off_by_8`, `off_by_9`, `one_layer_three_paths`, `relative_paths`, `other_size`, `no_reference`, `missing_picture`, `unlisted_picture`, `not_windows`, `approve_without_terminal`, `approve_wrong_answer`, `approve_right_answer`.
- The script can fail: with `PIXEL_TOLERANCE` set to 47 it prints `FAILED 48_pixels` and exits 1. Reverted.
- `approve` from the command line without a terminal refused with exit code 1.
- "Never do" in `agents/project.md` forbids agents both `scripts/pictures.py approve` and any other change of a PNG in `TestProject/reference`, with the reason.
- `TestProject/reference/` holds only `README.md`.
- `ai.py verify` exits 0. `git diff` shows no change in `CODING_STANDARDS.md` and `agents/workflow.toml`.
- `git status` shows no `__pycache__`. If one appears, set `sys.dont_write_bytecode = True` before the import of the project's own scripts, as `scripts/ai/ai.py` line 9 does.

## Test filter

None: no step has a filter.

## Out of scope

- Calling `compare` from `scripts/smoke.py` (task 05).
- Unit tests in the project.
- Approving a picture. No Reference Picture is added in this session by an agent.
- The agent that looks at pictures.

## Stop if

- `uv` cannot download Pillow.
