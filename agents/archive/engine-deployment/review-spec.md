# Review: spec

## (a) Missing or partial

None.

## (b) Not asked for

None. The shorter include list in `Orc.hpp` and the smaller `StringViewHash` come from `design-core-leftovers.md`.

## (c) Implemented, but looks wrong

1. **Medium.** `cmake/OrcMirrorDirectory.cmake:37`
   Spec: "Each build makes the deployed `assets/` and `shaders/` equal to their source".
   `file(COPY)` skips a file whose timestamp differs by less than a second. Tried in a scratch folder: write "one", mirror, write "two" at once, mirror; the deployed file still says "one", and later builds do not repair it. The Smoke Test can then pass with an old file, which is the problem the spec names. Comparing contents (`file(COPY_FILE ... ONLY_IF_DIFFERENT)` per file) closes it. Already in `open-questions.md` (04).

2. **Low.** `cmake/OrcDotNet.cmake:34`
   Spec: "the highest version wins, compared as versions".
   The natural sort puts a preview above its release. Tried: `10.0.0-rc.2.25502.107` sorts before `10.0.0`. It matters only when both packs are installed and no later 10.x is. 10.0.16 over 10.0.9 is right.

3. **Low.** `cmake/OrcDeploy.cmake:35-43`
   Spec: "`orc_deploy` always deploys the engine's shaders, the FMOD libraries, `nethost.dll` (Windows) and the C# SDK".
   With `SCRIPTS`, the SDK arrives only if that project references it. If it does not, the build passes without the SDK, and the game stops at startup. The rule is documented (file header, README, `build.md`) but not checked.

## (d) Runtime examples without a test at a public seam

4. **Low.** `OrcEngine/source/Orc/Engine/Engine.cpp:66`
   Spec: "`Config::shadersPath` is empty by default. When it is set, `Engine` loads the Manifest and a missing file is fatal."
   The entry in `EXPECTED` covers only the loading. The empty default and the fatal missing file were tried by hand once (`tasks/06-report-2.md`), and the spec does not list them among its trials.

The host pack choice, the folder mirror and the tiny game also have no automated test, but the spec assigns them to trials.

## Not verified

- Linux branches (RPATH, FMOD soname, `libnethost.so`): read only, no error found.
- The tiny game was built but never started, as its task said, so the README's game setup is not proven at run time.
- Build and Smoke Test: taken from the task reports, not run again.
