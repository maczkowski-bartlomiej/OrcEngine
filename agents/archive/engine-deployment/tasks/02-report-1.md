Status: done
verify: exit 0

- releaseBuildCompiles: `scripts/build.py windows-release` exit 0, no warnings. The shell had no `FMOD_ROOT`; the value of the user's variable was passed on for the process only.
- startLogIsUnchanged: the log still has `OS: Windows (x64)` and `Build Configuration: Debug`.
- The searches under **Done when** give the expected results.
- Files changed: 8, all in **Read first**.
- Beyond **Done when**: none.
- Deviations: none.
- Not checked: a Linux build.
- UI changes: none. The smoke run notes that the six pictures have no approved Reference Picture yet, so it compared none of them.

## Open questions

None.
