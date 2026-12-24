Status: done
verify: exit 0

- presetsConfigure: passed. `build.ninja` was deleted before `verify`; the configure wrote it and `compile_commands.json` again. The cache has Ninja, `x64-windows` and `Debug`. The build folder kept its old cache, so this was not a configure from an empty folder.
- fmodIsPrivate: passed. The command for `TestProject/source/main.cpp` has no FMOD folder; the one for `Audio.cpp` has.
- Searches of "Done when": all as required.
- `docs`: exit 1, only the size of `agents/docs/build.md` (4593 bytes, limit 4096). It was 4626 before this task; left for the card task.
- 6 files changed, none outside **Read first** and **Callers**.
- Not run: the Linux branch of `FindFMOD.cmake` and the Linux presets. Only the soname expression was tried, in a CMake script on Windows: `libfmod.so.14.7` gives `libfmod.so.14`.
- Beyond **Done when**: none.
- Deviations: the guard against creating the targets twice tests only `FMOD::Core`, because the loop always makes both. The helper function `_fmod_soname` is now inline in the loop.
- UI changes: none.

## Open questions

None.
