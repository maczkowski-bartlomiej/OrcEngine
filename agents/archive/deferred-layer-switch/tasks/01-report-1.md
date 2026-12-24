Status: done
verify: exit 0

- docs: exit 1. `agents/docs/engine.md` is 4284 bytes, limit 4096, because of the rule this task adds. Left for the task that tightens cards.
- Files changed: 3 (`GameLayer.hpp`, `GameLayerManager.hpp`, `agents/docs/engine.md`), none outside **Read first**. No `.cpp` file changed.
- Beyond **Done when**: nothing.
- Deviations: "The build has no warnings" is not met. The build shows one warning, C4996 for `getenv` in `TestProject/source/DemoUtilities.cpp`, a file this task does not touch. The changed headers give no warnings.
- UI changes: none.

## Open questions

- `TestProject/source/DemoUtilities.cpp:42`: MSVC warning C4996 (`getenv` may be unsafe) in the build; not fixed, outside this task.
