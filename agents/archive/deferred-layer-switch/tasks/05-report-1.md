Status: done
verify: exit 0

- `docs --size-only`: exit 0.
- `smoke.py` on edited copies of the demo log, with the demo replaced by a fake (`agents/scratch/smoke_second_warning.py`): a second `LayerSwitch` warning passed before the change and fails now; the present log and an unrelated warning pass.
- Files changed: 6, all in **Read first**.
- Each of the three string literals is found once in `TestProject/`, in `LayerSwitchCheck.hpp` (`LayerSwitchCheck::NAMES`).
- Beyond **Done when**: `agents/docs/smoke-test.md` also says where the names are declared.
- Deviations: none. `layers.md` and `test-project.md` stay true and are unchanged.
- UI changes: none.

## Open questions

None.
