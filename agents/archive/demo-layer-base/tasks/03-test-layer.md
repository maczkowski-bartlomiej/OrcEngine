# 03 · Give all Test Layers one base class and one order

Session: demo-layer-base · Effort: medium · Blocked by: 01

## Why

Nine layers repeat the same hooks, and a layer that forgets the navigation call stops the Smoke Test's tour. The order is kept in `LAYER_NAMES` and again in the neighbour names each layer passes, and the two differ.

## Read first

- `TestProject/source/DemoUtilities.cpp` lines 1-97 (edit): `LAYER_NAMES`, `advanceSmokeTest`, `renderNavigationMenu`, `handleLayerNavigation`
- `TestProject/include/DemoUtilities.hpp` lines 1-20 (edit): declarations
- `TestProject/source/Menu.cpp` lines 1-67 (edit): registration and hooks
- `TestProject/source/main.cpp` lines 24-30 (edit): `onEngineStart` registers `Menu`
- `OrcEngine/include/Orc/Engine/GameLayer.hpp` lines 13-35 (read): the hooks, `m_layerContext`, `m_camera`
- `TestProject/include/LayerSwitchCheck.hpp` lines 9-38 (read): takes a name too; stays on the raw hooks
- `agents/docs/smoke-test.md` lines 17-23 (edit): rules about the tour
- `agents/docs/test-project.md` lines 7-26 (edit): key types and "Adding a layer"

Also edited, listed under **Change**: the header and source of the other eight layers, and `agents/docs/rendering.md` line 17.

## Callers

- `handleLayerNavigation`, `renderNavigationMenu`: one call each in `AnimationTest.cpp`, `AudioTest.cpp`, `CameraTest.cpp`, `CirclesTest.cpp`, `InputTest.cpp`, `Menu.cpp`, `RectanglesTest.cpp`, `ScriptTest.cpp`, `SpritesTest.cpp` (all in `TestProject/source/`). All 18 calls go away; `TestLayer.cpp` makes the only ones.
- The constructors `X(orc::LayerContext&)` of the nine layers: `createRef<X>` in `Menu.cpp` lines 28-35 (eight) and `main.cpp` line 28 (`Menu`).

## Change

`TestProject/include/TestLayer.hpp`, `TestProject/source/TestLayer.cpp` (new; CMake finds them by itself):

```cpp
class TestLayer : public orc::GameLayer
{
public:
	// The name must be in LAYER_NAMES
	TestLayer(orc::LayerContext& layerContext, std::string_view name);

	void onAttach() final;
	void onUpdate(float deltaTime) final;
	void onRender() final;
	void onGuiRender() final;

protected:
	virtual void update(float deltaTime) {}
	virtual void draw() {}  // inside the open scene
	virtual void renderGui() {}
	...
};

// Gives the manager and the layer the same name
template <typename T>
void addTestLayer(orc::LayerContext& layerContext, std::string_view name);
```

- `onAttach`: logs `Switching to {}.` and sets the title. `onUpdate`: navigation, then `update`. `onRender`: clear color `orc::Color(25, 25, 25, 255)`, `beginScene(m_camera)`, `draw`, `endScene`. `onGuiRender`: `renderGui`, then the navigation menu last, because the order of `ImGui::Begin` decides which new window is on top.
- The layer keeps its name as `std::string` and gets its two neighbours once, in the constructor.
- Short comment on the class: why the hooks are `final` (a layer cannot forget the navigation, which would stop the tour).

`DemoUtilities`:
- `LAYER_NAMES` becomes AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest. Add a comment: the only order of the layers, and `Menu` must not be the first (reason below, smoke-test card).
- New `LayerNeighbours getLayerNeighbours(std::string_view name)` with `struct LayerNeighbours { std::string_view previous; std::string_view next; }`. It wraps around at both ends and calls `ORC_FATAL_CHECK` with the name when it is missing from `LAYER_NAMES`.
- `handleLayerNavigation` and `renderNavigationMenu` keep their signatures. `createShowcaseLabel` and `drawGrid` belong to task 04.

The nine layers:
- Each derives from `TestLayer`, takes `(orc::LayerContext& layerContext, std::string_view name)` and passes both on. Constructor bodies stay as they are.
- Delete `onAttach`, `onDetach` and the empty destructors. Rename what is left of `onUpdate`, `onRender`, `onGuiRender` to `update`, `draw`, `renderGui` (`override`, not public) without the shared lines, and delete those that become empty.
- The bodies that stay are moved unchanged: camera keys and help text (task 06), audio panels (task 05), grid cells and draw loops (task 04).
- `AnimationTest` and `ScriptTest` keep their own header and source, even with only a constructor.
- `Menu.cpp`: the eight layers are registered with `addTestLayer`; the smoke block stays. `main.cpp`: `Menu` too, and "Menu" is written once there (a local constant).

Cards:
- `smoke-test.md`: `TestLayer` drives the tour through `handleLayerNavigation`, so a layer cannot forget it. New rule: `Menu` is never the first of `LAYER_NAMES`, because the run starts on `Menu` and first requests the first name; a request for the active layer does nothing, so that visit would have 10 updates and `SmokeTestScript` fails at any number other than 5.
- `test-project.md`: `TestLayer` under Key types, with its three steps; the helpers line (`TestLayer` calls the navigation, not each layer); "Adding a layer" becomes: header and source, derive from `TestLayer`, `addTestLayer` in `Menu.cpp`, name in `LAYER_NAMES` (missing: the demo stops at startup). `LAYER_NAMES` gives menu, tour and ring; `ScriptTest` is in the ring.
- `rendering.md` line 17: Game Layers open their own scene in `onRender`; in the demo `TestProject/source/TestLayer.cpp` does it.

Follow "Constructors, Constness, Linkage & Type Safety" and "Formatting & File Layout" in `CODING_STANDARDS.md` (tabs, Allman braces, calls on one line).

## Tests

There are no unit tests; these are runs with an expected result. Put the results in the report.

- `Smoke Test`: `verify` passes. It attaches, updates and draws all nine layers twice, and `SmokeTestScript` checks 5 updates per visit to `Menu`.
- `tour in LAYER_NAMES order`: in `build/windows-debug/logs/TestProject.log` the `Switching to` lines are Menu, then twice: AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest. Each ends with a ".".
- `ring wraps around`: run `uv run --no-project agents/scratch/capture_layers.py after` (from task 01; the human allowed it). The Right walk from ScriptTest prints AnimationTest, AudioTest, CameraTest, CirclesTest, InputTest, Menu, RectanglesTest, SpritesTest, ScriptTest, AnimationTest. The Left walk then prints ScriptTest, SpritesTest, RectanglesTest, Menu, InputTest, CirclesTest, CameraTest, AudioTest, AnimationTest, ScriptTest. Task 06 replaces these pictures.
- `missing name is fatal`: change the name given to `addTestLayer` for `AudioTest` to "AudioTestX" for one build and one `test`. The run fails and the log has a FATAL line with "AudioTestX". Undo it, then run `verify`.

## Done when

- A search for `handleLayerNavigation`, `renderNavigationMenu`, `setClearColor`, `beginScene` and `setTitle` in `TestProject/source` finds them only in `DemoUtilities.cpp` and `TestLayer.cpp`.
- A search for `public orc::GameLayer` in `TestProject/include` finds only `TestLayer.hpp` and `LayerSwitchCheck.hpp`.
- `onAttach`, `onUpdate`, `onRender` and `onGuiRender` are `final` in `TestLayer.hpp`, and no other layer except `LayerSwitchCheck` declares them.
- `LayerSwitchCheck` and `scripts/smoke.py` are unchanged.
- `TestLayer::onRender` sets the clear color to exactly `orc::Color(25, 25, 25, 255)`.
- The three cards say what **Change** lists.

## Test filter

None: the full suite.

## Out of scope

`createShowcaseLabel`, `drawGrid`, `GridItem` and the draw loops (task 04); the content of the audio GUI (task 05); camera speeds, signs and help text (task 06); lines 32-33 of the test-project card (task 02).

## Stop if

- A layer needs something between `beginScene` and `endScene`, or in `onDetach`, that the three steps cannot express.
- `SmokeTestScript` reports a number of updates other than 5.
