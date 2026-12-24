clean

| Spec item | Task · test |
|---|---|
| Request only records, applied next frame; old layer finishes its frame (Menu to AnimationTest; old code must fail) | 02 · Tests 1-4 (step 2 sees the failure; 5 updates and renders) |
| Script never called while detached, no `OnAttach` while attached | 02 · Tests 1 |
| `getActiveLayer` old until the switch; old layer gets earlier events | 03 · steps 25-29 (WindowClosed goes to B) |
| Last request wins, no warning (B, then C) | 03 · steps 2-6; Done when: exactly one `[WARNING]` |
| Empty or unknown name fatal at the request | no test, accepted in spec "Test seams" (review); 02 · Change keeps both checks |
| Request in `onAttach` waits; one full frame; B attached once | 03 · steps 13-19 |
| Request for itself in `onDetach` waits one full frame | 03 · steps 18-24 |
| Request in a Script's `OnAttach`/`OnDetach` waits | no test, accepted in spec "Test seams" (review); 02 · Change step 2 |
| First layer's `onAttach` at the start of the first frame | 02 · Done when (only caller is `run`; request calls no hook) |
| Private members, `clear`, friends; no access by games | 01 · Done when, build |
| `applyRequestedLayer` private | 02 · Done when |
| Virtual hooks stay public | left as is (01 · Change) |
| Rename to `requestActiveLayer`, no alias | 02 · Done when (search for `setActiveLayer`) |
| Active check at apply time; warning only (A: B, then A) | 03 · steps 7-10, `EXPECTED` line for `LayerSwitchC`; steps 18-24 |
| Switch before the clock is read, first layer too | 02 · Done when (before `clock.restart()`) |
| Two checks; `LayerSwitchCheck` not in `LAYER_NAMES` | 02 · Tests; 03 · Change, Tests, Done when (smoke run only) |
| Name stored, not `Ref`; no layer alive past `verifyShutdown` | 02 · Change, Stop if (`verifyShutdown`) |
| One class registered as `LayerSwitchA`, `B`, `C` | 03 · Change, table |
| Request when the window closes: never attached, one detach, clean shutdown | 03 · steps 25-29, "Scripting: shutdown verified", exit code 0 |
| Out of scope items; click-through checklist ("as the base") | unchanged behavior, no test needed |

Contradictions (checks 2 and 3): none.
