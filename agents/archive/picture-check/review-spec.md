# Review: Spec

No blocking finding. All findings are low.

## (a) Missing or partial

None in the code. Open by design, for the human before the merge: `TestProject/reference/` has no PNG yet, and the PR text must list the approve command.

## (b) Not asked for

1. `scripts/pictures.py:120`: a `compare [preset]` command, and a `[preset]` argument for `approve`. The spec names only a function and one command: "`compare` and `approve` in `scripts/pictures.py` (new): plain functions that take folders" and "`scripts/pictures.py approve <layer>`". Task 04 asked for both; harmless.
2. `OrcEngine/source/Orc/Graphics/PictureCapture.cpp:18`: a request with an empty callback is fatal. The spec says only "It passes a callback that gets the pixels in the same frame". It fits fail-fast; harmless.

## (c) Looks implemented, but differs

3. `scripts/smoke.py:62-69`: `compare` is skipped when the run has any other problem, such as one `[ERROR]` line or a wrong warning count, also when all six pictures were saved. Picture differences are then not shown until the other problem is fixed. Spec: "After it, it calls `compare` in `scripts/pictures.py`" and "The run did not save a picture (every platform)". The run still fails, so nothing passes wrongly. Task 05 chose this on purpose; the spec text does not say it.
4. `TestProject/source/DemoUtilities.cpp:34`: the mouse point is set only in the `onUpdate` of a Test Layer, so the `LayerSwitchCheck` frames at the end of the tour keep the last polled position. Spec: "a fixed mouse point, set every frame". No effect on pictures or checks: all six are saved before those frames.
5. `OrcEngine/source/Orc/Graphics/PictureCapture.cpp:37`: the second clear uses the clear color at that moment. When a game calls `setClearColor` in `onUpdate`, the captured frame, which also goes to the window, has another background than an uncaptured one. Spec: "The engine captures the same frame" and "copies the captured frame to the window". The demo sets the color in `onRender`, so it is not affected. Already in `open-questions.md` (03) for the human.

## (d) Concrete examples without a test at a public seam

None to raise. The lines and limits in "Output of the comparison" have no committed test, but the spec accepts that: "The session adds no unit tests: the project keeps having none. Accepted: nothing notices when a later change breaks the comparison." The task 04 report lists a one-time check of each case. The demo run covers the fixed frame time, the mouse point and the six saved pictures.

## How checked

By reading the diff, the code around it and the task reports, and by opening two saved pictures (CameraTest, ScriptTest). `ai.py` and the demo were not run again.
