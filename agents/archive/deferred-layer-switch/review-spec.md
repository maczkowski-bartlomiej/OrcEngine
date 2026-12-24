# Review: spec axis, deferred-layer-switch

One finding, minor. I read the diff and the code; I did not run the build or the Smoke Test.

## (a) Missing or partial requirements

None.

## (b) Behaviour that was not asked for

None.

## (c) Implemented, but looks wrong

None. The rules that the spec leaves to reading the code hold:

- Empty or unknown name is fatal at the request: `OrcEngine/source/Orc/Engine/GameLayerManager.cpp:15-16`.
- The switch comes before `clock.restart()`, for the first layer too: `OrcEngine/source/Orc/Engine/Engine.cpp:104-112`. The first `onAttach` therefore runs inside the first frame and counts into the first `deltaTime`.
- The recorded name is emptied before `detachScripts`, `onDetach`, `onAttach` and `attachScripts`: `GameLayerManager.cpp:36`.

## (d) Runtime behaviour without a test

1. `scripts/smoke.py:19` (steps in `TestProject/source/LayerSwitchCheck.cpp:24-29`), minor.
   Spec: "Several requests in one frame: the last one wins, **without a warning**."
   The step table proves that the last request wins, but nothing checks that no warning is logged. `smoke.py` only checks that the `LayerSwitchC` warning is present and that there is no `[ERROR]` or `[FATAL]` line. An extra warning for an overwritten request (B, then C) would still pass. Task 03 checked "exactly one `[WARNING]` line" once by hand (`tasks/03-report-1.md`), and the spec does not list this under "Not covered by a check".
   Possible fix: let `smoke.py` require that the log has exactly one `[WARNING]` line, the expected one. This would also fail the run on any unrelated warning, so it is a choice for the human or the coordinator.
