Status: done
verify: exit 0

- `agents/scratch/picture_cases.py`: exit 0, `ok` for `equal`, `48_pixels`, `49_pixels`, `312_pixels`, `off_by_8`, `off_by_9`, `one_layer_three_paths`, `relative_paths`, `other_size`, `no_reference`, `missing_picture`, `unlisted_picture`, `not_windows`, `approve_without_terminal`, `approve_wrong_answer`, `approve_right_answer`.
- With `PIXEL_TOLERANCE = 47`: exit 1, `FAILED 48_pixels` (also `49_pixels` and `312_pixels`, whose text names the limit 48). Reverted, all `ok` again.
- `scripts/pictures.py approve CirclesTest < /dev/null`, run once before the rule was added: refused, exit 1, no new file in `TestProject/reference/`.
- `scripts/pictures.py compare` on the pictures of the last smoke run: exit 0, six "not approved yet" notes.
- `ai.py docs`: exit 1, one finding: `agents/docs/smoke-test.md` has 4677 bytes, the limit is 4096. Left for the task that tightens cards.
- Files changed: 5 (`scripts/pictures.py` and `TestProject/reference/README.md` new; `agents/project.md`, `agents/docs/smoke-test.md`, `agents/docs/README.md`). None outside the task.
- `CODING_STANDARDS.md` and `agents/workflow.toml` unchanged; no `__pycache__`; `TestProject/reference/` holds only `README.md`.
- Beyond Done when: nothing.
- Deviations: none. "Stack" in `agents/project.md` already says that `scripts/smoke.py` needs Pillow, which becomes true with task 05.
- UI changes: none.

## Open questions

None.
