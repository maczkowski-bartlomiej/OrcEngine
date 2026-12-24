# 08 · Review fixes

Session: engine-deployment · Effort: medium · Blocked by: 07

## Why

The review of the whole session left five points. Each one is described in the report at the line named under "Change"; read it there.

## Read first

- `agents/sessions/engine-deployment/review-standards.md` lines 1-13 (read): finding 1
- `agents/sessions/engine-deployment/review-spec.md` lines 1-37 (read): findings 1 to 4
- `agents/sessions/engine-deployment/spec.md` lines 14-54 (read): Decisions, Test seams, Out of scope
- `OrcEngine/source/Orc/Core/Random.cpp` lines 1-68 (edit): the generator's member initializer
- `cmake/OrcMirrorDirectory.cmake` lines 1-37 (edit): the mirror of a folder
- `cmake/OrcDotNet.cmake` lines 1-85 (edit): the choice of the host pack
- `cmake/OrcDeploy.cmake` lines 1-91 (edit): `orc_deploy`, the C# SDK with `SCRIPTS`
- `agents/docs/build.md` lines 1-38 (edit): only where a fix makes the card untrue

## Callers

None: no symbol is removed or renamed.

## Change

- `Random.cpp`: `review-standards.md` line 5.
- `OrcMirrorDirectory.cmake`: `review-spec.md` lines 13-15, the same point as `tasks/04-report-1.md` under `## Open questions`. A changed file is deployed whatever its timestamp. Deleted and renamed files still go, and the CMake minimum stays 3.25.
- `OrcDotNet.cmake`: `review-spec.md` lines 17-19.
- `OrcDeploy.cmake`: `review-spec.md` lines 21-23. A game whose scripts project does not bring the SDK must not build without a word and then stop at startup.
- `review-spec.md` lines 27-29: no new automated test, because `spec.md` ("Test seams") makes the Smoke Test the only one and gives `EXPECTED` one entry. Check it with the trial below instead.

A fix that turns out to change behaviour, to need a decision or to reach beyond this session's code is left undone and named under `## Open questions`, starting with `Backlog:`. Doing what `spec.md` asks for is not such a change.

## Tests

No new automated test (`spec.md`, "Test seams"). Trials in `agents/scratch/`; the report lists each with its result:

- Mirror, quick edit: write "one", mirror, write "two" at once, mirror; the deployed file says "two".
- Mirror, removal: a file deleted and a file renamed in the source are gone from the deployed folder.
- Host pack, preview: with `10.0.0-rc.2.25502.107` and `10.0.0`, `10.0.0` wins.
- Host pack, numbers: with `10.0.9` and `10.0.16`, `10.0.16` wins.
- SDK missing: `orc_deploy` with a `SCRIPTS` project that does not reference the SDK does not pass silently.
- `shadersPath`: left empty, the demo starts; set to a missing file, it stops with a fatal message. Undo the temporary edits to the demo afterwards.

## Done when

- Each of the five points is fixed or checked as above, or named under `## Open questions` with `Backlog:`.
- `uv run --no-project scripts/ai/ai.py verify` and `uv run --no-project scripts/ai/ai.py docs --size-only` exit 0.
- `git status` shows no leftovers of the trials.

## Test filter

None: the full suite.

## Out of scope

- Everything under "Out of scope" in `spec.md`.
- The Reference Pictures: the human approves them.

## Stop if

- A fix contradicts a decision in `spec.md` or `decisions.md`.
