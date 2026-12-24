# The demo ends slowly after a fatal error

Type: bug
Modules: scripting-interop, test-project
Found: 2026-12-24, session picture-check

## Problem

After a `[FATAL]` line the demo takes long to end. Three failing smoke runs took 19 s, 21 s and more than 30 s. The last one hit the timeout of the smoke script, which then adds the misleading line "the demo did not close itself within 30 s". The cause is not known; nobody has looked for it yet.

## Where

- `OrcEngine/source/Orc/Script/Scripting.cpp`: the place where the failing runs end, as the report of task 02 names it
- `scripts/smoke.py`: the 30 s timeout and its message

## Cost

Every failing smoke run costs up to half a minute, and the timeout line can hide the real error from the reader.

## Decide

- Should a fatal error end the process at once, or should the slow shutdown be found and fixed?
- Should the smoke script leave out the timeout line when the output already has a `[FATAL]` line?
