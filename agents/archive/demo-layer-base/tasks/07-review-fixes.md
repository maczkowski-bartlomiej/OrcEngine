# 07 · Fix the review findings

Session: demo-layer-base · Effort: low · Blocked by: 01, 02, 03, 04, 05, 06

## Why

The review of the session's diff found one violation of a documented rule: `agents/sessions/demo-layer-base/review-standards.md` line 5.

## Read first

- `agents/sessions/demo-layer-base/review-standards.md` line 5 (read): the finding, with its files and lines
- `GLOSSARY.md` (read): only the entry "Drawable" and its `_Avoid_` line
- `TestProject/source/CirclesTest.cpp` (edit): the grid locals
- `TestProject/source/RectanglesTest.cpp` (edit): the grid locals
- `TestProject/source/SpritesTest.cpp` (edit): the grid locals
- `TestProject/include/LabeledGrid.hpp` (read): its own term

## Callers

Only locals are renamed. Search the three source files for every use of each renamed local.

## Change

- Fix the finding in `review-standards.md` line 5, in all three files it names. Use the specific names it suggests: `circle`, `rectangle` and `sprite`.
- Rename only; no value, order or call changes.

A fix that turns out to change behaviour, to need a decision or to reach beyond this session's code is left undone and named under `## Open questions`, starting with `Backlog:`. Doing what `spec.md` asks for is not such a change.

## Tests

No new test: the names of locals have no runtime behaviour, and `spec.md` adds no automated test. The Smoke Test in `verify` opens all three layers.

## Done when

- No local variable in the three source files is named `shape`.
- `uv run --no-project scripts/ai/ai.py verify` exits 0.

## Test filter

None: the full suite.

## Out of scope

Names outside the three source files, and the names of engine types and functions.

## Stop if

- A rename cannot be done without changing behaviour or a public name.
