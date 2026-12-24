Status: done
verify: exit 0

- `docs`: exit 1, only the size limit: `test-project.md` 4776 bytes (this task), `engine.md` 4746 bytes (not touched here). Left for the task that tightens the cards.
- Both new lines are in the log. `[WARNING]` search, exactly one line: `[17:08:03 GameLayerManager.cpp:41] [WARNING] Requested switch to already active game layer 'LayerSwitchC'.`
- Seen failing once, with step 24 changed to expect A (`build` exit 0, `test` failed), then changed back: `[17:07:43 LayerSwitchCheck.cpp:118] [FATAL] Layer switch step 24: got LayerSwitchB onAttach, expected LayerSwitchA onAttach.`
- `LayerSwitchCheck` is registered only in the `isSmokeTest()` block of `Menu`.
- 6 files changed (2 new: `LayerSwitchCheck.hpp`, `LayerSwitchCheck.cpp`); none outside the task.
- Beyond Done when: nothing.
- Deviations: the two new C++ files were first written with a shell heredoc instead of the editor tool; all later edits used the editor tool.
- UI changes: none in a normal run. A smoke run shows empty frames of the three layers before it closes.

## Open questions

- The first `build` failed once with `LNK1104: cannot open file 'TestProject.exe'`. No `TestProject.exe` process was running when I checked afterwards, and the same build then passed. I did not find what held the file.
