Status: done
verify: exit 0

- No Reference Picture: `ai.py test` (in `verify`) exit 0, six "not approved yet" lines.
- Two runs in a row (`save`, then `picture_check.py`): exit 0, no `error: ` line.
- Limits (`measure`, five runs): CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest and ScriptTest each had largest channel difference 0 and 0 pixels over the tolerance in every run. A run takes 2.5 to 2.7 s.
- Changed shape (first circle, radius 35 to 30): exit 1, CirclesTest only, 1032 pixels; the three paths exist. In the difference picture a red ring marks the changed circle: only the area between the two radii differs. Reverted and built.
- Missing picture (SpritesTest out of `PICTURE_LAYERS`): `ai.py test` exit 1, `error: SpritesTest: the run saved no picture`, although the run before saved one. Reverted and built.
- Search for the two old sentences outside `agents/sessions/` (`agents/archive/` not searched): nothing. `TestProject/reference/` holds only `README.md`.
- `ai.py docs`: exit 1, only because `agents/docs/smoke-test.md` has 5262 bytes (limit 4096); left for the task that tightens cards.

Files changed: 4 (`scripts/smoke.py`, `agents/workflow.toml`, `agents/docs/smoke-test.md`, `agents/project.md`), none outside **Read first**.

Beyond the task: `scripts/smoke.py` sets `sys.dont_write_bytecode` as `scripts/pictures.py` does, because it now imports that file too and Git does not ignore `scripts/__pycache__`. The card also says in "Relationships" that the old pictures are deleted.

Deviations: none. UI changes: none.

## Open questions

- Before the merge, approve the six pictures with `uv run --no-project scripts/pictures.py approve <layer>` and commit them; the PR text must list this command (checklist in `spec.md`). This is a decision for the human.
