Status: done
verify: exit 0

- `docs`: exit 0.
- Both checks proven, each with a build and `ai.py test` (exit 1), then reverted:
  - `fixedFrameTime` 1/30: `Smoke test: the frame time is 0.033333335, not 0.016666668`
  - mouse point (601, 100): `Smoke test: the mouse is at Vector2f(601, 100), not Vector2f(600, 100)`
- Files changed: 11. Outside **Read first**: the three cards the task names and `agents/docs/layers.md`.
- Beyond **Done when**: nothing.
- Deviations:
  - `agents/docs/layers.md` line 24 said that the time of `onAttach` is part of the first `deltaTime`; that is untrue with a fixed frame time, so the card now names the exception.
  - The cards say "every frame of a Test Layer" for the mouse point: `LayerSwitchCheck` is a plain `GameLayer` and does not call `advanceSmokeTest`.
  - The unused read `_ = Context.Input.MousePosition;` in `SmokeTestScript` was removed: the new check reads it.
- UI changes: none. Without `ORC_SMOKE_TEST` the demo keeps real time and the real mouse (by reading the code; not run).

## Open questions

- After a `[FATAL]` line the demo ends slowly: the three failing runs took 19 s, 21 s and more than 30 s. The last one hit the timeout of `scripts/smoke.py`, which adds the misleading line "the demo did not close itself within 30 s". It ends in `OrcEngine/source/Orc/Script/Scripting.cpp:55`; I did not look for the cause.
