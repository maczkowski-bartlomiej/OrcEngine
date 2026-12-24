# TestProject: facts for TestLayer, the grid type and the layer order

Paths: `src/` = `TestProject/source/`, `inc/` = `TestProject/include/`, `orc/` = `OrcEngine/source/Orc/`.

## Answer
The nine layers differ only in members, constructor work, update/draw/GUI extras and one missing "." in a log line. A base can take navigation, clear color, scene and menu as is (keep navigation first, menu last). One grid template over Circle/Rectangle/Sprite works. The origin rule that keeps all 29 pictures is `getGlobalRect().getSize() / 2` after setScale and before rotation.

## Facts
1. Hooks. Every `onAttach` = `ORC_LOG_INFO("Switching to X.")` + `setTitle("X")`; only AnimationTest's line has no "." (`src/AnimationTest.cpp:16`; smoke.py does not expect it). Every `onDetach` is empty. Every `onRender` = `setClearColor(25,25,25,255)`, `beginScene(m_camera)`, draws, `endScene`. No layer overrides `onEvent`. Navigation is first in every `onUpdate`, the menu last in every `onGuiRender`.
   - Order matters only for ImGui: `ImGui::Begin` order affects focus/z-order of newly shown windows (keyboard nav is on, `orc/Graphics/Gui.cpp:21`), so run the layer's GUI step before the menu. `requestActiveLayer` is deferred (`orc/Engine/GameLayerManager.cpp:13-19`), so navigation first changes nothing in behaviour; keep it.
2. Construction is safe. `Menu` is built as an argument of `addLayer("Menu", ...)` (`src/main.cpp:28`), after `Engine` is complete (`orc/Engine/EntryPoint.cpp:6-8`); its ctor registers the other layers before Menu itself is added. `LAYER_NAMES` is a `constexpr` array (`src/DemoUtilities.cpp:14`), usable at any time; logger is up. `addLayer` copies the name into a `std::string` map key (`GameLayerManager.cpp:21-26`) and never gives it to the layer; `GameLayer` has no name. So TestLayer must keep its own (`std::string`, as `LayerSwitchCheck::m_name`, or a view of a literal / `LAYER_NAMES` entry). `Window::setTitle(std::string_view)` copies (`orc/Graphics/Window.cpp:59-63`). "Menu" is written twice today (`src/main.cpp:28-29`).
3. Origin. Transform is T(pos)·R·T(-origin)·S (`orc/Graphics/Transformable.cpp:150-154`), so origin is in scaled units. `getGlobalRect()` is the axis-aligned box of the current transform (`orc/Graphics/Texturable.cpp:46-108`); `setScale` takes abs (`Transformable.cpp:76-104`), as does `Circle::setRadius` (`orc/Graphics/Shapes/Circle.cpp:57`). Texture and border never change the size.
   - Circles (11, `src/CirclesTest.cpp:13-114`): all `getGlobalRect().getSize()/2`, no scale or rotation before. Cell 4 radius -35 acts as 35. Cell 11 sets border and texture first (no effect).
   - Rectangles 1-10 (`src/RectanglesTest.cpp:13-106`): `getSize()/2` (37.5), equal to global rect before rotation. Cell 10 then `setRotation(45)` (:102).
   - Rectangles 11, 12 (:108-125): scale 0.5 / -0.5 (=0.5) first, then `getGlobalRect()/2` (18.75).
   - Sprites 1-6 (`src/SpritesTest.cpp:14-68`): scale 0.5 / -0.5 first, then `getGlobalRect()/2`; cell 3 then `setRotation(45)` (:36).
   - Would change: with `getSize()`/`getLocalRect()` (unscaled): Rectangles 11, 12 and all 6 sprites. With the global rect after rotation: Rectangle 10, Sprite 3. Recomputed later (per frame): also the rotating cells. `getSize()` exists only on Rectangle.
   - Rotating: Circle 11 45°/s via `m_circle11` (`CirclesTest.cpp:116,137`); Rectangle 4 65°/s via `m_rectangle4` (`RectanglesTest.cpp:127,148`); Sprite 4 45°/s via `m_sprite4` (`SpritesTest.cpp:70,91`).
4. Template works: `Renderer::draw(const Sprite&|const Rectangle&|const Circle&)` (`OrcEngine/include/Orc/Graphics/Renderer.hpp:43-45`); `getPosition()` is `Transformable`'s and returns the set position whatever the origin (`Transformable.cpp:141-144`). All 29 labels = position + (0,-55) (y 75/225/375 -> 20/170/320, same x). Sprite copy/move rebinds its Animator (`orc/Graphics/Sprite.cpp:26-64`); Circle/Rectangle copy by default. A drawn Sprite needs a texture (`orc/Graphics/Renderer.cpp:192`). Take `&items[i].shape` only after the last push (or reserve first, as today: 11/12/6); growth would dangle it. Draw order: shape, label per cell, then `drawGrid`.

## Code map
| path:line | symbol / signature | does; callers, checks |
|---|---|---|
| `orc/../GameLayer` (`OrcEngine/include/Orc/Engine/GameLayer.hpp:13-48`) | `explicit GameLayer(LayerContext&)`; virtual `onAttach()`, `onDetach()`, `onUpdate(float)`, `onEvent(Event)`, `onRender()`, `onGuiRender()`; `addScript(std::string_view)`; protected `m_layerContext`, `m_camera` | scripts update/render after the hooks in their own scene (`orc/Engine/GameLayer.cpp:208-227`) |
| `inc/{AnimationTest,AudioTest,CameraTest,CirclesTest,InputTest,Menu,RectanglesTest,ScriptTest,SpritesTest}.hpp` | `explicit X(orc::LayerContext&)`, `~X() override`, 5 overrides (no onEvent) | created only in `Menu::Menu` / `main.cpp` |
| `src/Menu.cpp:15-36` | `Menu::Menu` | smoke only: `addScript("TestProject.Scripts.SmokeTestScript")`, 3 `LayerSwitchCheck`; then `addLayer("Name", createRef<X>(m_layerContext))` x8 (:28-35) |
| `src/Menu.cpp:42-67` | hooks | only shared code; nav ("InputTest","RectanglesTest") :54 |
| `src/AnimationTest.cpp:14-40` | hooks | only shared; nav ("SpritesTest","AudioTest") :26 |
| `src/ScriptTest.cpp:5-40` | ctor `addScript("TestProject.Scripts.ScriptTestScript")` :8 | only shared; nav ("Menu","Menu") :27 |
| `src/AudioTest.cpp:5-149`, `inc/AudioTest.hpp` | `enum class Buses`, `std::map<Buses, orc::UniquePtr<orc::Bus>> m_buses` | ctor gets buses :8-10; GUI: "Audio testing" 7 buttons :41-72 (7th "Play not existing event" plays "bad_event"), then SFX :74, Music :98, Master :123 panels (Pause, Resume, Stop, "Volume" slider, 2 texts), menu :148; nav :29 |
| `src/CameraTest.cpp:5-107` | `orc::Sprite m_sprite1, m_sprite2` | ctor sets them; update: nav :32, zoom 1.01 :37-42, Q/E ±0.1 :44-51, WASD 10 :52-67; draws both; GUI help :81-91 (second "Q" :84), "Camera info" :93-104 |
| `src/InputTest.cpp:5-142` | `orc::Sprite m_player; static constexpr float SPEED = 50.0f` | update moves and aims; draws player; 3 ImGui windows; nav ("CirclesTest","Menu") :30 |
| `src/{Circles,Rectangles,Sprites}Test.cpp`, their `.hpp` | private `struct GridItem { orc::<Shape> shape; orc::Text label; }; std::vector<GridItem> m_items; <Shape>* m_…` | textures `gradient_texture` (Sprites: `zombie_texture`, `soldier_texture`), font `arial_font`; nav Circles :135 ("CameraTest","InputTest"), Rect :146 ("Menu","SpritesTest"), Sprites :89 ("RectanglesTest","AnimationTest") |
| `src/LayerSwitchCheck.cpp:68-137` | `LayerSwitchCheck(orc::LayerContext&, std::string_view)`; `NAMES` in `inc/LayerSwitchCheck.hpp:13` | stays on raw `GameLayer` |
| `src/DemoUtilities.cpp:14` | `constexpr std::array<const char*, 9> LAYER_NAMES` (anonymous namespace; Menu at index 4, InputTest 5) | tour and menu |
| `src/DemoUtilities.cpp:18-39` | `void advanceSmokeTest(orc::LayerContext&)` | static frame counter, FRAMES_PER_LAYER=5 (:20), ROUNDS=2, then `LayerSwitchCheck::NAMES.front()` |
| `src/DemoUtilities.cpp:43-46` | `bool isSmokeTest()` | `std::getenv` :45 (C4996; TestProject builds `/W4 /wd4100`, `cmake/OrcWarnings.cmake`); callers `Menu.cpp:18`, `:85` here |
| `src/DemoUtilities.cpp:48-81`; `inc/DemoUtilities.hpp:12-16` | `void renderNavigationMenu(orc::GameLayerManager&)`; `void drawGrid(orc::Renderer&)`; `orc::Text createShowcaseLabel(const orc::Ref<orc::Font>&, std::string_view, const orc::Vector2f&)` | label: scale 0.25, top-centred. drawGrid: 3 grid callers; label: 29 calls |
| `src/DemoUtilities.cpp:83-97` | `void handleLayerNavigation(orc::LayerContext&, std::string_view prev, std::string_view next)` | smoke: tour and no keys; else Left/Right; 9 callers |
| `scripts/smoke.py:15-51` | `EXPECTED`, warning count | no `ERROR`/`FATAL`; a missing name in `LAYER_NAMES` must be fatal. No layer log line is expected |
| `TestProject/TestProject.Scripts/SmokeTestScript.cs:8-9,50-57` | `FRAMES_PER_VISIT = 5` | checks each Menu visit (comment names FRAMES_PER_LAYER in DemoUtilities.cpp) |
| `TestProject/TestProject.Scripts/ScriptTestScript.cs:66-73,81` | Q `Rotate(-)`, E `Rotate(+)`; zoom `Pow(1.1f, scroll)` | to swap signs; 250·dt moves, π/4 rad/s (:8) |
| `TestProject.Scripts.csproj:7` | `AllowUnsafeBlocks` | remove |
| `CMakeLists.txt:162-171,197-199` | globs `source/*.cpp`, `include/*.hpp`; POST_BUILD `copy_directory` assets | new files need no edit; deleted assets stay in old build folders |

Smoke checks cover construction, attach, update and render of all layers, not pictures, keys or GUI clicks. With the new order the tour still ends ScriptTest -> LayerSwitchA and starts AnimationTest.

## Mentions to update (Q5)
- `agents/docs/test-project.md:10` (helpers), `:24-25` (adding a layer, ring, `ScriptTest` outside), `:32` (deleted assets; `player_animation` wording), `:33` (copperplate).
- `agents/docs/smoke-test.md:20-22` (FRAMES_PER_LAYER, `handleLayerNavigation`, LAYER_NAMES).
- `agents/docs/rendering.md:17` says layers open their scene in `onRender`, citing `SpritesTest.cpp`: becomes untrue (card not in "Touches").
- Code comments: `SmokeTestScript.cs:8`. Backlog files `design-demo-layer-repetition.md`, `bug-getenv-warning.md` (move with `backlog done`).
- README.md: none of these names. `CODING_STANDARDS.md:157` `AllowUnsafeBlocks` is about the SDK; keep. `player.xml`, `copperplate.ttf`: no code or XML reference.

## Capture script (Q6), `agents/scratch/capture_script_test.py`
Starts `build/windows-debug/TestProject.exe` (cwd there, no `ORC_SMOKE_TEST`), finds its window by pid, waits for title "Menu", captures the client area with `PrintWindow(…, 3)` to PNG (stdlib only). It switches by posting `WM_KEYDOWN/UP` End then Enter (ImGui nav: last button = ScriptTest, still last after the change) until the title matches; `BUTTON` is only the point for wheel messages; closes with `WM_CLOSE`. Adaptable: loop over names, per name select the button (e.g. Home, Down x index, Enter; index from the current `LAYER_NAMES`, which changes), wait for `title == name`, sleep, capture. Windows only, needs a build.

## Unsure
- Whether Home/Down navigation reaches the menu reliably on layers with other ImGui windows (focus may be elsewhere); not run. Posted Left/Right keys are an alternative but the ring differs before and after.
- ImGui window positions come from `build/windows-debug/imgui.ini`; keep it between the two capture runs.
