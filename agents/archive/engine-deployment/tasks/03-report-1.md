Status: done
verify: exit 0

- `docs`: exit 0. Trials script `agents/scratch/host-pack/trials.py` (not committed): exit 0.
- highestTenWins: pass, library, DLL and headers all from 10.0.16.
- noTenStops: pass, configure fails with the folder, "11.0.1, 9.0.4" and "Install the .NET 10 SDK".
- noPackStops: pass, configure fails with "Versions found: none".
- oldCacheMoves: pass. Before, `build/windows-debug/nethost.dll` was the 11.0.1 file; after `ai.py build` in the same folder it has the SHA-256 of the 10.0.16 file, and `build.ninja` does not name 11.0.1.
- The search for the old variable names in `CMakeLists.txt` and `cmake/` finds nothing; each JetBrains path is written once.
- Files changed: 3 (`CMakeLists.txt`, `cmake/OrcDotNet.cmake` new, `agents/docs/build.md`); none outside the task.
- Beyond Done when: the configure step prints the host pack it took.
- Deviations: in `build.md` the post-build rule also changed: the nethost library is now copied on Linux too, not only on Windows.
- Not run: anything on Linux.
- UI changes: none.

## Open questions

- The smoke run passed but compared no pictures: it reports all six picture layers (CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest) as "not approved yet". The human has to approve the Reference Pictures before they check anything.
