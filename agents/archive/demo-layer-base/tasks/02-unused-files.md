# 02 · Delete the unused assets and the unsafe setting

Session: demo-layer-base · Effort: low · Blocked by: none

## Why

Nothing loads `player.xml` or `copperplate.ttf`, and no script in `TestProject.Scripts` uses `unsafe`. The human allowed this change to the assets.

## Read first

- `TestProject/TestProject.Scripts/TestProject.Scripts.csproj` lines 3-10 (edit): `AllowUnsafeBlocks`
- `agents/docs/test-project.md` lines 27-33 (edit): the lines about unused and binary assets

## Callers

A search of the tracked files for `player.xml` and `copperplate` finds only `agents/docs/test-project.md` lines 32-33 and the backlog file of this session. No code or XML names them.

## Change

- Delete `TestProject/assets/animations/player.xml` and `TestProject/assets/fonts/copperplate.ttf`. Do not open the font.
- `TestProject.Scripts.csproj`: remove the `AllowUnsafeBlocks` line. The one in `OrcEngine.Scripting/OrcEngine.Scripting.csproj` stays.
- `agents/docs/test-project.md`, only these two lines:
  - "Not loaded or used": drop the two deleted files. `player_animation` in `TestProject/assets/animations.xml` is loaded by the engine at startup, but nothing uses it.
  - "Binaries": the fonts folder holds only arial.

## Tests

- `Smoke Test`: `verify` passes, so the C# project builds without `unsafe` and the demo starts without the two files. An old build folder keeps its copies; that does no harm.

## Done when

- A search for `copperplate` and `player.xml` outside `agents/backlog`, `agents/sessions` and `agents/archive` finds nothing.
- A search for `AllowUnsafeBlocks` in `TestProject` finds nothing.
- `TestProject/assets/animations.xml` is unchanged.
- `agents/docs/test-project.md` says that the engine loads `player_animation` (`TestProject/assets/animations.xml`) at startup and that nothing uses it; it no longer says "not loaded".

## Test filter

None: the full suite.

## Out of scope

Any other asset; the other lines of the card (tasks 03 and 04).

## Stop if

- The C# build reports that a script needs `unsafe`.
