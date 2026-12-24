# 07 · Fix the review findings

Session: picture-check · Effort: medium · Blocked by: 06

## Why

The review of the session named the defects below. Each item points to its report; read the finding there.

## Read first

- `agents/sessions/picture-check/review-standards.md` lines 1-19 (read): findings 1-4
- `agents/sessions/picture-check/review-spec.md` lines 7-18 (read): findings 1-4; 5 is not part of this task
- `agents/sessions/picture-check/spec.md` lines 13-32 (read): the flow of the run and the output of the comparison
- `scripts/smoke.py` lines 1-76 (edit): where `compare` is called
- `TestProject/source/DemoUtilities.cpp` lines 25-75 (edit): the smoke tour and the fixed mouse point
- `TestProject/TestProject.Scripts/SmokeTestScript.cs` lines 10-75 (edit): `FIXED_MOUSE_POINT`
- `OrcEngine/source/Orc/Graphics/Framebuffer.hpp` lines 1-33 (edit): `bind`; its definition is in `Framebuffer.cpp`
- `agents/docs/test-project.md` lines 1-39 (edit): "Adding a layer"

## Callers

- `FIXED_MOUSE_POINT`: only `TestProject/TestProject.Scripts/SmokeTestScript.cs`, lines 15 and 73.
- `LayerSwitchCheck`: its `onUpdate` is in `TestProject/source/LayerSwitchCheck.cpp`, line 88.

## Change

- `review-standards.md` line 5 (finding 1): `Framebuffer::bind`, in the header and in `OrcEngine/source/Orc/Graphics/Framebuffer.cpp`.
- `review-standards.md` line 7 (finding 2): the name of the static field and its uses.
- `review-standards.md` line 9 (finding 3): `agents/docs/test-project.md`. Stay within 4096 bytes and keep every fact.
- `review-standards.md` line 11 (finding 4): `agents/backlog/bug-slow-exit-after-fatal.md`. Name the symbols; the place in `Scripting.cpp` is line 55, see `tasks/02-report-1.md`.
- `review-spec.md` line 16 (finding 3): `scripts/smoke.py` calls `compare` after every run, as `spec.md` says; here the spec wins over task 05. Task 05's reason still counts: print the other problems first, so that the lines about pictures do not hide the cause.
- `review-spec.md` line 17 (finding 4): the fixed mouse point is set in every frame of the smoke run, also while `LayerSwitchCheck` is active. No change in the engine.
- `review-spec.md` lines 11 and 12 (findings 1 and 2): change no code. The reviewer calls both harmless, and task 04 asked for the first. Name them in the report as left on purpose.
- Update a module card that one of these fixes makes untrue, such as `agents/docs/smoke-test.md` or `agents/docs/reference-pictures.md`.

A fix that turns out to change behaviour, to need a decision or to reach beyond this session's code is left undone and named under `## Open questions`, starting with `Backlog:`. Doing what `spec.md` asks for is not such a change.

## Tests

No new tests: the project has no unit tests. The demo run covers the change. Prove once by hand, and revert it, that a run with another problem prints that problem first and the lines of the comparison after it.

## Done when

- A search for `FIXED_MOUSE_POINT` finds nothing in `TestProject/`.
- `uv run --no-project scripts/ai/ai.py verify` and `uv run --no-project scripts/ai/ai.py docs` exit 0. "not approved yet" lines are expected.

## Test filter

None: the full suite. No step has a filter.

## Out of scope

- Finding 5 of `review-spec.md`: a decision for the human.
- Approving a picture or changing anything in `TestProject/reference/`: only the human does that.

## Stop if

- A fix needs a change of a Reference Picture or contradicts `decisions.md`.
