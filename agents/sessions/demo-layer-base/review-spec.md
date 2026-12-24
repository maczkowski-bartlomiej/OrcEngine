# Review: spec

Diff: `main` to `cff90b0`. Read from the code, the task reports and the log of the last Smoke Test; nothing was built or run for this review.

## (a) Missing or partial

None.

## (b) Not asked for

None. `default_base` in `agents/workflow.toml` (3521f61) was changed before this session and is not counted.

## (c) Looks implemented, but wrong

None.

## (d) Runtime examples without an automated test

The spec rules these out: "No new automated test and no change to `scripts/smoke.py`." They are listed because the brief asks for them; none needs a fix unless the human changes that decision.

1. `TestProject/source/DemoUtilities.cpp:17`: "The order: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest." The log of the last run shows this order, but `EXPECTED` in `scripts/smoke.py` does not check the `Switching to <name>.` lines.
2. `TestProject/source/DemoUtilities.cpp:66`: "the ring wraps around at both ends." The Smoke Test ignores Left/Right, so wrong neighbours would pass. Only the throwaway capture script checked it (report of task 03).
3. `TestProject/source/DemoUtilities.cpp:62`: "A name missing from `LAYER_NAMES` stops the demo at startup." Tried once by hand with a wrong name (report of task 03); no test repeats it.
4. `TestProject/source/CameraTest.cpp:8`, `:9` and `:28`: "`CameraTest` moves 250 px/s and rotates pi/4 radians/s, both times `deltaTime`; its zoom factor is `1.1^scroll`, without `deltaTime`." The code matches, but the Smoke Test sends no keys or scroll. The report of task 06 says this was not tested, so the click-through is its only check.
5. `TestProject/TestProject.Scripts/ScriptTestScript.cs:68` and `:72`: "Q turns the picture counterclockwise and E clockwise in both demos". The signs match `CameraTest` and `Camera.cpp`; this too is left to the click-through.
