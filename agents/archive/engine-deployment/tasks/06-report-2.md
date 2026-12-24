Status: done
verify: exit 0

- `docs`: exit 1, only for card size: `test-project.md` 4150 bytes and `build.md` 4593 bytes, limit 4096. `build.md` is not changed by this task.
- missingShaderManifestIsFatal (by hand, run again in this attempt): `test` exit 1, the log has "Failed to load XML file" with `assets/missing.xml`. Reverted.
- emptyShadersPathLoadsNothing (by hand): `test` exit 1, the only error is the missing "Type: Shaders" entry; the log has no "Loading shaders.". Reverted.
- Every search in **Done when** gives the expected result. The three new files are the only change in `TestProject/assets`.
- Files changed: 13 (10 edited, 3 new), without the Orchestrator's `progress.md`. All are named in the task.
- The changes left by attempt 1 all belong to the task; no temporary test edit was left in the tree.
- Work beyond **Done when**: none.
- Deviation: `test-project.md` is 54 bytes over the limit the task sets. No existing prose was trimmed, as the implementer role says; the task after the last one tightens cards.
- UI changes: none. Nothing draws with the new shader.

## Open questions

- The smoke run compared no pictures: `TestProject/reference` holds no PNG, so all six picture layers are "not approved yet". The human approves them.
- `agents/docs/test-project.md:1` (4150 bytes) and `agents/docs/build.md:1` (4593 bytes) must be tightened to 4096 bytes before `docs` passes.
