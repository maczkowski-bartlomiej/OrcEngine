Status: done
verify: exit 0

- Step 2, new check on the old engine code: `build` exit 0, `test` exit 1, with
  `[17:04:30 Scripting.cpp:55] [FATAL] System.InvalidOperationException: Smoke test: OnUpdate was called while the script is detached`
- After the change the same check passes, and each visit to `Menu` has 5 updates and 5 renders. The log has "Scripting: shutdown verified" and no warning.
- `docs`: exit 1, only because `agents/docs/engine.md` has 4746 bytes (limit 4096). Left for the task that tightens the cards.
- A search for `setActiveLayer` in the code and the root documents finds nothing.

Files changed: 9, all in **Read first** or **Callers**.

Beyond **Done when**: a one-line comment on `requestActiveLayer` in the header.

Deviations: `agents/docs/engine.md`, "Inside a layer": added `applyRequestedLayer` to the list of private lifecycle steps, which was incomplete without it.

UI changes: none in what is drawn. A switch by menu button or Left/Right now shows one frame later.

Not run by any check yet (task 03): several requests in one frame, a request during a switch, a request when the window closes.

## Open questions

None.
