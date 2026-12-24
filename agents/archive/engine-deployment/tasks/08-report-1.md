Status: done
verify: exit 0
docs --size-only: exit 0

Files changed: 6 (5 from Read first, plus the new `cmake/OrcCheckScriptingSdk.cmake`). The scripts of the trials are deleted.

Trials (in `agents/scratch/`), all passed:
- Mirror, quick edit: "one", mirror, "two" at once, mirror: deployed "two". The committed script deployed "one".
- Mirror, removal: a deleted and a renamed file are gone; an empty folder stays.
- Host pack, preview: `10.0.0` wins over `10.0.0-rc.2.25502.107`. Also rc.10 over rc.2, and `10.0.1-rc.1` over `10.0.0`.
- Host pack, numbers: `10.0.16` wins over `10.0.9`. Without a 10.x pack the configure step still stops and lists the versions unchanged.
- SDK missing (small C project, real `orc_deploy`): the build fails and names the project and the missing reference, also when an earlier build left an SDK. With the reference (twice in a row) and without `SCRIPTS` it passes.
- `shadersPath` empty: the demo was still running after 8 s, no error at the end of its log. Set to `assets/missing.xml`: it ended with `[FATAL] Failed to load XML file` and the path. `main.cpp` is restored (no diff).

Choices:
- `orc_deploy` with `SCRIPTS` deletes the deployed SDK DLL and its runtimeconfig before each `dotnet build`, which copies them again; otherwise an old SDK would hide a missing reference.
- The mirror keeps `file(COPY)` (empty folders, links) and then compares the contents of each file.

Deviations: none. The build card names the new script; the failing build is also explained in the head of `OrcDeploy.cmake`.
UI changes: none.

## Open questions

None.
