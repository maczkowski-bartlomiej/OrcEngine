# Engine: what the deferred layer switch touches

Paths: `src/` = `OrcEngine/source/Orc/`, `inc/` = `OrcEngine/include/Orc/`.

## Answer
Code changes: `GameLayerManager` (.hpp/.cpp), `GameLayer.hpp` (access, friends), `Engine::run`. `GameLayer.cpp`, `Engine::onEvent`, `EntryPoint.cpp`, `Window.cpp`, `Script`/`Scripting` need none. No code outside the engine calls a member that becomes private. Two traps: `clear` must also drop the pending `Ref`, and the "already active" early return must not swallow a later request (E1, E3).

## Code map (tests: only `scripts/smoke.py`, "smoke"; no unit tests)
| Place | Symbol / signature | Does; callers; test reach |
|---|---|---|
| `inc/Engine/GameLayerManager.hpp:13-26` | `class GameLayerManager`; `m_activeLayer`, `m_layers` | gets pending member, private apply, private `clear`, friend `Engine` |
| `src/Engine/GameLayerManager.cpp:12-35` (hpp:16) | `void setActiveLayer(std::string_view name)` | fatal checks 14-17, warning 19-23, switch 25-34 (moves to apply). Callers: `TestProject/source/main.cpp:29`, `DemoUtilities.cpp:29` (smoke), `:53` (menu button), `:88`, `:92` (Left/Right); smoke reaches only 29 and main |
| `GameLayerManager.cpp:37-42` | `void addLayer(std::string_view, Ref<GameLayer>)` | unchanged; `main.cpp:28`, `Menu.cpp:22-29` |
| `GameLayerManager.cpp:44-54` (hpp:19) | `void clear()` | detaches active, empties map; only `Engine.cpp:80`; smoke (shutdown) |
| `GameLayerManager.cpp:56-59` | `const Ref<GameLayer>& getActiveLayer() const` | `Engine.cpp:113`, `:149` only |
| `src/Engine/Engine.cpp:102-130` | `void Engine::run()` | `m_running=true` 106; loop: restart 109, `renderer->clear` 111, `Ref` copy 113, update 116-117, render 119-120, gui 122-124, audio 127, `display` 128. Apply goes at loop start. Caller `EntryPoint.cpp:9`; smoke |
| `Engine.cpp:76-100` | `Engine::~Engine()` | `clear` 80, layerContext 82, `verifyShutdown` 84; smoke |
| `Engine.cpp:142-163` | `void Engine::onEvent(Event)` | viewport; active layer: `syncCameraWithWindow` 154, `onEvent` 156; close sets `m_running=false`. Bound at :51; smoke reaches close only |
| `inc/Engine/GameLayer.hpp:13-43` | `class GameLayer` | hooks 19-26 stay public; `addScript` 30 stays public; `m_layerContext`, `m_camera` stay protected. Needs friends (none exist in `inc/` today) |
| `GameLayer.hpp:28`, `GameLayer.cpp:16` | `void syncCameraWithWindow()` | `GameLayerManager.cpp:32`, `Engine.cpp:154` |
| `GameLayer.hpp:33-34`, `cpp:31-47` | `void attachScripts()`, `void detachScripts()` | set/clear `m_isAttached`; manager cpp:34 and :27,:48; smoke |
| `GameLayer.hpp:35-36`, `cpp:49-68` | `void updateScripts(float)`, `void renderScripts()` | `Engine.cpp:117`, `:120`; smoke. `renderScripts` opens its own scene |
| `GameLayer.hpp:41-42` | `std::vector<Script> m_scripts`, `bool m_isAttached` | protected to private; no subclass uses them |
| `cpp:21-29` | `void addScript(std::string_view typeName)` | attaches at once if `m_isAttached`; `Menu.cpp:19`, `ScriptTest.cpp:8` (constructors) |
| `src/Script/Script.cpp:48-78` | `orc::Script::onAttach/onDetach/onUpdate(float)/onRender` | forward to `Scripting` if handle set; only callers are `GameLayer.cpp` |
| `src/Script/Scripting.cpp:919-949`, `:892`, `:951` | `Scripting::onAttach/onDetach/onUpdate/onRender(void*)`, `createScript`, `verifyShutdown` | call the managed table (`OrcEngine.Scripting/Internal/ScriptRuntime.cs:66-69`); no layer logic; smoke |
| `src/Graphics/Window.cpp:44-57` | `display()`, `close()` | display: `beginFrame`, poll, swap; `close` calls the callback synchronously. Resize emits: `onWindowResize`, `onFramebufferResize`; close callback in `setCallbacks` |

## Edge cases (present order, and what the change must keep)
- E1 `~Engine`: `clear` detaches scripts, then `onDetach`, resets active, empties map. A pending `Ref` left set keeps a layer and its scripts alive, so `verifyShutdown` (`Engine.cpp:84`) aborts. Drop it, never attach it.
- E2 Request during `clear`: today it re-enters (detach again, attach new; `clear` then resets the new one without detaching it; an `onDetach` that always requests recurses). New: only recorded, so reset pending AFTER the detach calls.
- E3 Same layer: today compares with active only. New: active A, request B then A must cancel B (last wins). In apply, `m_activeLayer` is still A during A's `onDetach`, so a "go back to A" request there would hit the early return, yet the decisions say it applies next frame. Apply must move pending to a local, reset the member first, and the comparison must account for the switch in progress.
- E4 `addScript` in `onAttach` (or ctor): `m_isAttached` is still false (cpp:34 runs after :33), attached once by `attachScripts`; duplicate per activation remains. In `onDetach`: scripts already detached, added unattached. After a request, in the old layer's `onUpdate`: still attached, so attached now and detached next frame. C# has no `addScript` or switch binding, so the script list cannot change while iterated by script code.
- E5 `close` before `run`: lost, `run` sets `m_running=true` (unchanged). Close after a request: loop ends, pending never applied (E1). `close` in `onAttach`/`onDetach` of apply: frame still finishes; the event reaches `m_activeLayer` (old during its `onDetach`, new before its scripts attach), as today.
- E6 `run` never called: first layer never attached, `clear` must not call `onDetach` on it. In `onEngineStart`, `getActiveLayer` is now null (no engine or demo code reads it there).
- E7 Events between request and switch go to the old layer; new one is synced by apply. Old `onGuiRender` can request again (key plus button, last wins).
- E8 Frame delta: apply before or after `clock.restart` decides which frame's `elapsed` includes `onAttach` time; today it lands in the following frame (after restart keeps that). `renderer->clear` still uses the previous clear colour either way.
- Smoke covers plain switches and one shutdown only: not two requests per frame, requests during attach/detach, or same-layer requests.

## Card lines made untrue
- `agents/docs/engine.md:29` (old detached layer finishes the frame): untrue.
- `engine.md:32` (never switch inside `onAttach`/`onDetach`): untrue.
- `engine.md:26` (frame list) and `engine.md:33` (order, no timing): incomplete, add the apply step at frame start.
- `agents/docs/architecture.md:23` (Frame): incomplete for the same reason.
- Still true: `engine.md:18,25,28,34,37`, `scripting-interop.md:19`, `scripting-sdk.md:22`, `CODING_STANDARDS.md:107`. `AGENTS.md`: no line.

## Unsure
- Not settled: does the "already active" warning still fire when it cancels a pending request, or for repeating the pending one? (`CODING_STANDARDS.md:107` cites that warning.)
- E8 placement is for the Planner. Nothing was built or run.
