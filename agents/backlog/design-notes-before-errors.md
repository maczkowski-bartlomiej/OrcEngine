# ai.py prints the notes of a failed step above its errors

Type: design
Modules: smoke-test
Found: 2026-12-24, session picture-check

## Problem

When a step fails, `ai.py` prints the lines that match its `notes` setting before the errors. The output of `ai.py test` and `ai.py verify` therefore shows the "not approved yet" lines above the real problem, although the smoke script prints them after it.

## Where

- `scripts/ai/ailib/steps.py`: `_run_logged`
- `scripts/smoke.py`: `main`

## Cost

The reader of a failed run sees harmless notes first and has to look further down for the cause.

## Decide

- Should `ai.py` print the notes of a failed step after its errors, or leave them out when the step fails?
