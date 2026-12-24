# 05 · Fix the review findings

Session: deferred-layer-switch · Effort: low · Blocked by: 01, 02, 03, 04

## Why

The review of the whole branch left two findings:

- `agents/sessions/deferred-layer-switch/review-standards.md` line 9 (finding 1)
- `agents/sessions/deferred-layer-switch/review-spec.md` line 23 (finding 1)

## Read first

- `agents/sessions/deferred-layer-switch/review-standards.md` lines 7-15 (read): finding 1 and its fix
- `agents/sessions/deferred-layer-switch/review-spec.md` lines 21-26 (read): finding 1
- `TestProject/include/LayerSwitchCheck.hpp` lines 1-29 (edit): the shared home for the names
- `TestProject/source/LayerSwitchCheck.cpp` lines 1-137 (edit): uses the names
- `TestProject/source/Menu.cpp` lines 1-67 (edit): registers the layers
- `TestProject/source/DemoUtilities.cpp` lines 1-97 (edit): requests the first of them
- `scripts/smoke.py` lines 1-57 (edit): checks the log
- `agents/docs/smoke-test.md` lines 1-23 (edit): the card of the Smoke Test

## Callers

`LayerSwitchA`, `LayerSwitchB` and `LayerSwitchC` are named in the four C++ files above, `scripts/smoke.py`, `agents/docs/layers.md`, `agents/docs/smoke-test.md` and `agents/docs/test-project.md`.

## Change

- Standards finding 1: make the fix that the finding describes.
- Spec finding 1: `scripts/smoke.py` requires exactly one `[WARNING]` line that contains `LayerSwitch`, the expected one. Do not count other warnings: the finding's own proposal, one warning in the whole log, would fail the run on an unrelated warning.
- Update `agents/docs/smoke-test.md` if the new check makes it untrue or incomplete. It must stay within the size limit.

A fix that turns out to change behaviour, to need a decision or to reach beyond this session's code is left undone and named under `## Open questions`, starting with `Backlog:`. Doing what `spec.md` asks for is not such a change.

## Tests

The Smoke Test (`scripts/smoke.py`), no new file: it fails when the log has a second `[WARNING]` line that contains `LayerSwitch`, and passes on the log of the present code.

## Done when

- A search for `"LayerSwitchA"`, `"LayerSwitchB"` and `"LayerSwitchC"` in `TestProject/` finds each string literal once, in `TestProject/include/LayerSwitchCheck.hpp`.
- `scripts/smoke.py` fails on a second `[WARNING]` line that contains `LayerSwitch`.
- `uv run --no-project scripts/ai/ai.py verify` and `uv run --no-project scripts/ai/ai.py docs --size-only` exit 0.

## Test filter

None: the full suite.

## Out of scope

- Any other change to the engine or to the steps of `LayerSwitchCheck`.

## Stop if

- The log of the present code already has more than one `[WARNING]` line that contains `LayerSwitch`.
