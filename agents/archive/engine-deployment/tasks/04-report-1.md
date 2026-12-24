Status: done
verify: exit 0

- `docs`: exit 1, only because `build.md` has 4626 bytes (limit 4096); left for the task that splits cards. `test-project.md` and `scripting-interop.md` shrank.
- shaderEditIsDeployed: pass. The line arrived in `build/windows-debug/shaders`, the time of `TestProject.exe` stayed the same. Reverted and built again.
- staleFilesAreGone: pass. `player.xml` and `copperplate.ttf` existed before, are gone after `build`; both deployed folders equal their source (`diff -r`).
- mirrorFollowsSource: pass for every listed case, and for a folder renamed only in its case, a trailing slash and relative paths.
- mirrorRefusesWrongSource: pass for a missing source, an empty one and a file as source; the destination stayed as it was. An empty `DESTINATION` also fails.
- wrongArgumentStops: pass on the real `CMakeLists.txt` (`build` exit 1 in the configure step). In a scratch game the message names the missing folder; an unknown argument and a keyword without a value stop too. Reverted.
- Scratch game with the engine's modules in a subfolder, two deployed targets, no `SCRIPTS`, config RelWithDebInfo: configures and builds twice. The SDK is built as Release, `art/` becomes `assets/`.
- Linux RPATH: read, not run. `cmake/OrcDeploy.cmake:69`, in the branch that is not Windows, appends `$ORIGIN` to the target's `BUILD_RPATH`. The other searches of Done when give the expected result.
- Files changed: 17 (2 new CMake modules, 2 moved shaders); none outside Read first and Callers.
- Deviation: the mirror also removes a deployed path that is a file on one side and a folder on the other. Without it `file(COPY)` failed, or left the folders different without an error.
- Deviation: `agents/docs/README.md:21` says "deployment" instead of "copy steps".
- `OrcEngine.Scripting.runtimeconfig.dev.json` exists only for `dotnet build -c Debug`, with and without `SCRIPTS`; a Release build has four `OrcEngine.Scripting.*` files.
- UI changes: none expected.

## Open questions

- The smoke run compared no pictures: `TestProject/reference` holds no PNG, so all six layers are "not approved yet". That the shaders still draw the same rests on their unchanged content, not on a comparison.
- `cmake/OrcMirrorDirectory.cmake:37`: `file(COPY)` treats two timestamps less than a second apart as equal. A second edit within one second of the deployed version is not copied until the file is saved again. Comparing contents (`file(COPY_FILE ... ONLY_IF_DIFFERENT)` per file) would close this; the task chose `file(COPY)`.
