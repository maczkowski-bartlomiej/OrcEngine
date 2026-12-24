# A half-written picture can end the comparison with a traceback

Type: bug
Modules: smoke-test
Found: 2026-12-24, session picture-check

## Problem

When the smoke script kills the demo at the timeout while it saves a picture, a half-written PNG can stay behind. The comparison could then end with a traceback, after the other problems of the run are printed. Seen by reading the code, not tried. The run fails either way.

## Where

- `scripts/pictures.py`: `compare`
- `scripts/smoke.py`: `main`

## Cost

Small: the run is already failing, but the traceback looks like a second problem.

## Decide

- Should `compare` report a picture it cannot read as an `error:` line, or should the smoke script skip the comparison after a timeout?
