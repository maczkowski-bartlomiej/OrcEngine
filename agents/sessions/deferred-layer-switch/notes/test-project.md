# Demo layer switching and Smoke Test

## Answer
Every layer calls `demo::handleLayerNavigation` in `onUpdate`; in a smoke run it drives `advanceSmokeTest` (a switch every 5 calls). `onGuiRender` menu buttons switch too. New checks: `ORC_FATAL_CHECK` in a layer or a thrown exception in a script; both fail `smoke.py`. Deferred switching leaves the frame counts unchanged.

## Facts
1. Tour (`DemoUtilities.cpp:12,15-36`): one `static frame`, +1 per `onUpdate`. At frame 5(v+1), v=0..17, it requests `LAYER_NAMES[v%9]` = Animation, Audio, Camera, Circles, Menu, Input, Rectangles, Sprites, ScriptTest. The requested layer gets frames 5v+6..5v+10. Menu starts (`main.cpp:29`): frames 1-5, 26-30, 71-75 (leaves at 5, 30, 75); other layers 10 frames. Frame 95: log line, `window.close()`; **ScriptTest is active**. `close` calls `Engine::onEvent` synchronously (`Window.cpp:51-57`), the frame finishes, then the loop ends; `~Engine` calls `clear()` (`Engine.cpp:80`). No request ever names the already active layer.
   - Today the switch is immediate inside `onUpdate`: the old layer then still runs `updateScripts`, `onRender`, `renderScripts`, `onGuiRender` after `onDetach` (`Engine.cpp:113-124`). For Menu that means SmokeTestScript `OnUpdate`/`OnRender` after detach at frames 5, 30, 75, so an "attached" check in the script fails before the fix.
   - Deferred: request at 5k, applied at start of 5k+1; the same counts.
2. No dependency on immediacy found. Every `onAttach` only logs and sets the title; every `onDetach` is empty. Code after `handleLayerNavigation` in `onUpdate` (input movement in Camera/Input) touches only the layer's own state. `onEngineStart` does nothing after its request (`main.cpp:28-29`). Layer constructors and scripts never read the active layer. SmokeTestScript `OnAttach` (camera, `small_texture`) would run inside frame 1 instead of before `run`; the engine is fully built by then.
3. Yes, both fail it. Script exception: caught in `ScriptRuntime.cs` (OnAttach 207-227, OnDetach 230, OnUpdate 253, OnRender 276) -> `NativeBindings.Fatal` (`NativeBindings.cs:29`) -> `fatalGlue` (`Scripting.cpp:53-55`) -> `ORC_FATAL`. `ORC_FATAL_CHECK` (`Debug.hpp:8-23`): logs FATAL (flushed, `Logger.cpp:67`), `ORC_DEBUGBREAK`, `std::abort`. `smoke.py:37-45` then reports a non-zero exit (or the 30 s timeout if a debug dialog waits), the `[FATAL]` line and missing `EXPECTED` lines. `ORC_LOG_ERROR` alone also fails it.
4. A smoke-only layer outside `LAYER_NAMES`: header/source in `TestProject/include|source` (globbed, `CMakeLists.txt:162-165`; scripts `*.cs` by the SDK default of the csproj). Register with `addLayer` (in `Menu.cpp:14-30` under `isSmokeTest()`). `advanceSmokeTest` cycles only `LAYER_NAMES`, so something must call `setActiveLayer(<name>)` explicitly (a new step there, or a redirect from another smoke path) and it must be left again: calling `handleLayerNavigation` makes its frames count in the 5-frame windows; not calling it pauses the counter and it must switch away itself. A menu button appears only for `LAYER_NAMES`. An `EXPECTED` line in `smoke.py:15-20` proves the check ran.
5. `agents/docs/test-project.md`: deferred switching alone makes no line untrue. With a smoke-only layer: line 9 ("constructs and registers every other layer") stays true only if Menu registers it; lines 22-24 ("Adding a layer": name in `LAYER_NAMES`, ring) need the exception; line 39 ("opens every layer twice", "every layer must call it in `onUpdate`") becomes untrue.

## Code map (paths under `TestProject/` unless noted)
| path:line | symbol | does / callers / checks |
|---|---|---|
| source/DemoUtilities.cpp:12 | `LAYER_NAMES` (9) | menu buttons, tour |
| source/DemoUtilities.cpp:15 | `void advanceSmokeTest(orc::LayerContext&)` | 5 frames, 2 rounds, close; from 84; smoke line "every layer opened 2 times" |
| source/DemoUtilities.cpp:40 | `bool demo::isSmokeTest()` | env `ORC_SMOKE_TEST`; Menu.cpp:17, :82 |
| source/DemoUtilities.cpp:45 | `void demo::renderNavigationMenu(orc::GameLayerManager&)` | request at :53; every `onGuiRender`; not clicked in smoke |
| source/DemoUtilities.cpp:80 | `void demo::handleLayerNavigation(orc::LayerContext&, std::string_view prev, std::string_view next)` | every `onUpdate`; Left/Right :86-93, ignored in smoke |
| source/Menu.cpp:14, :36, :46 | `Menu::Menu`, `onAttach`, `onUpdate` | adds SmokeTestScript (:19, smoke only), `addLayer` x8 (:22-29) |
| source/main.cpp:24 | `void orc::onEngineStart(orc::Engine&)` | adds Menu :28, requests it :29 |
| source/ScriptTest.cpp:8, :15, :25 | ctor, `onAttach`, `onUpdate` | `addScript(ScriptTestScript)`; prev=next="Menu" |
| include/*.hpp | layer classes | override onAttach, onDetach, onUpdate, onRender, onGuiRender as public; none touches `m_scripts`/`m_isAttached` |
| TestProject.Scripts/SmokeTestScript.cs:10, :39, :61, :126 | `OnAttach`, `OnUpdate`, `OnRender`, `static void Check(bool, string)` | no `OnDetach` override; logs "lifecycle OK" :121 |
| TestProject.Scripts/ScriptTestScript.cs:18, :47, :119, :128 | ctor, `OnUpdate`, `OnRender`, `OnDestroy` | no OnAttach/OnDetach |
| OrcEngine/source/Orc/Engine/Engine.cpp:102, :142 | `void Engine::run()`, `void Engine::onEvent(Event)` | `run` holds a `Ref` to the active layer for the frame; `onEvent` uses `getActiveLayer` :149 |
| OrcEngine/source/Orc/Engine/GameLayerManager.cpp:12, :37, :44, :56 | `void setActiveLayer(std::string_view)`, `void addLayer(std::string_view, Ref<GameLayer>)`, `void clear()`, `const Ref<GameLayer>& getActiveLayer() const` | switch now: detachScripts, onDetach, syncCamera, onAttach, attachScripts |
| OrcEngine/source/Orc/Engine/GameLayer.cpp:21, :31, :40 | `addScript`, `attachScripts`, `detachScripts` | `m_isAttached` |
| scripts/smoke.py:15, :23 | `EXPECTED`, `main()` | run by `[[test]]` in `agents/workflow.toml` |

## Unsure
- Exit behaviour of `abort`/`__debugbreak` on Windows (exit code or dialog) was not run; either way `smoke.py` fails.
- Events such as resize cannot be injected between a request and its switch by any demo code seen.
