# 06 · Fix the camera controls and take the final pictures

Session: demo-layer-base · Effort: medium · Blocked by: 03, 04, 05

## Why

`CameraTest` moves and rotates by a fixed step per frame, so its speed depends on the frame rate. Q and E turn the picture in opposite directions in the two camera demos, and the help text names Q twice. This is the last task that changes a layer, so it also takes the pictures the human compares.

## Read first

- `TestProject/source/CameraTest.cpp` (edit): `update` (zoom, Q/E, W/S/A/D) and the window "Camera control help" in `renderGui`
- `TestProject/include/CameraTest.hpp` (edit): only if the speeds become class constants
- `TestProject/TestProject.Scripts/ScriptTestScript.cs` lines 46-81 (edit): `OnUpdate`, Q and E
- `OrcEngine/source/Orc/Graphics/Camera.cpp` lines 58-76 (read): `zoom` multiplies, `rotate` adds radians

## Callers

None: no symbol is removed or renamed.

## Change

`TestProject/source/CameraTest.cpp`:
- W, S, A, D: 250 pixels per second times `deltaTime`, same directions as now.
- Q and E: pi/4 radians (45 degrees) per second times `deltaTime`. The signs stay: Q positive, E negative. A positive camera rotation turns the picture counterclockwise (window-camera card).
- Zoom: `m_camera.zoom(std::pow(1.1f, scrollY))`, without the `if` and without `deltaTime`. Add a short comment: a scroll step is a single event, so `deltaTime` would make the zoom depend on the frame rate. With no scroll the factor is 1.
- Name the two speeds as constants with their unit; `std::numbers::pi_v<float>` is available.
- Help text: the second line becomes "E - rotate clockwise". The first stays "Q - rotate counterclockwise".

`TestProject/TestProject.Scripts/ScriptTestScript.cs`: swap the signs, so Q calls `Rotate(CAMERA_ROTATION_SPEED * deltaTime)` and E `Rotate(-CAMERA_ROTATION_SPEED * deltaTime)`. Nothing else changes there.

No card changes: the window-camera and test-project cards do not name these values.

## Tests

There are no unit tests; these are runs with an expected result. Put the results in the report.

- `Smoke Test`: `verify` passes; it opens both camera demos without keys or scroll.
- `final pictures`: after `verify`, run `uv run --no-project agents/scratch/capture_layers.py after` (from task 01; the human allowed it). Nine files in `agents/scratch/demo-layer-base/after/`, and the walks print the ring that task 03 lists. Compare each with `base/`. Expected differences, and no others: "Black + Negative Border" has no border; the menu buttons Menu and InputTest are swapped; the second help line of `CameraTest` says E; rotating shapes have another angle. In `InputTest` the soldier's angle and the mouse values also differ if the mouse was over the window.
- Checked by the human (checklist in `spec.md`); name them under UI changes in the report: 250 px/s, 45 degrees/s, one scroll step up from the start gives zoom 1.1 and one step down brings back 1.0, Q counterclockwise and E clockwise in both demos.

## Done when

- `CameraTest.cpp` has no `1.01f`, `0.1f` or `10.0f` any more, and "Q - " appears once in its help text.
- In `ScriptTestScript.cs` the negative rotation belongs to E.
- The second line of "Camera control help" in `CameraTest.cpp` is exactly "E - rotate clockwise"; the first is still "Q - rotate counterclockwise".
- `agents/scratch/demo-layer-base/after/` holds nine pictures taken after the last change, and the report lists every difference found.

## Test filter

None: the full suite.

## Out of scope

The camera of the engine, the rotation unit, and the mouse panning, audio keys and shapes of `ScriptTestScript`.

## Stop if

- A picture shows a difference that is not in the list above. Name the layer and the difference.
