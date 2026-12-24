Status: done
verify: exit 0

Checks by hand (temporary edits, all reverted):

- `notes = 'no findings'`: `check` exit 0, printed `110 files, no findings`, then `[AI-CHECK OK] 1 step passed`.
- `notes = 'zzz'`: `check` exit 0, printed only `[AI-CHECK OK] 1 step passed`.
- `notes = 'indented'`, line 29 of `TestProject/source/Menu.cpp` indented with four spaces: `check` exit 1, printed
  `TestProject/source/Menu.cpp:29 indented with spaces, use tabs`, then `--- check: lint failed ---` with the same line.
- `notes = '('`: `config` exit 1, `[[check]] "lint": notes is not a valid regex: missing ), unterminated subpattern at position 0`.

Files changed: 3 (`scripts/ai/ailib/config.py`, `scripts/ai/ailib/steps.py`, `agents/workflow.toml`); none outside **Read first**.
`git diff agents/workflow.toml` shows only the new comment line.
Beyond **Done when**: nothing. Deviations: none. UI changes: none.

## Open questions

None.
