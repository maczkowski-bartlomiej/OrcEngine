# input

## Purpose

Polled keyboard and mouse state, fed by the window, plus the window `Event` enum. Input is never delivered as events.

## Key types

- `Input` (`OrcEngine/source/Orc/Input/Input.cpp`): current and previous key and button states, modifiers, cursor position, scroll.
- `Keyboard::Key`, `Mouse::Button` (`OrcEngine/include/Orc/Input/Keyboard.hpp`, `OrcEngine/include/Orc/Input/Mouse.hpp`): engine codes; `Invalid` is -1.
- GLFW mapping (`OrcEngine/source/Orc/Input/Keyboard.cpp`, `OrcEngine/source/Orc/Input/Mouse.cpp`).
- `Event` (`OrcEngine/include/Orc/Events/Event.hpp`): `WindowResized`, `WindowClosed`; no payload.
- Tests: only the manual `TestProject/source/InputTest.cpp` and queries in `TestProject/TestProject.Scripts/SmokeTestScript.cs`.

## Relationships

- Only `Window` writes state, through `beginFrame`, `setMousePosition` (seeds position, so the first delta is not a jump) and the `on*` functions (`OrcEngine/source/Orc/Graphics/Window.cpp`). They are public and layers get a non-const `Input&` (`OrcEngine/include/Orc/Engine/LayerContext.hpp`), so this is convention. One exception: in the Smoke Test the demo calls `setMousePosition` in every frame of a Test Layer (`TestProject/source/DemoUtilities.cpp`). `reset` has no caller.
- C# only reads (`OrcEngine.Scripting/Orc/Input.cs`, glue in `OrcEngine/source/Orc/Script/Scripting.cpp`). Scripts receive no `Event` (`OrcEngine.Scripting/Orc/Script.cs`).
- ImGui chains to the `Window` callbacks and nothing checks `WantCapture*`: clicks, keys and scroll used by ImGui also reach layers and scripts (`OrcEngine/source/Orc/Graphics/Gui.cpp`).

## Rules

State (`OrcEngine/source/Orc/Input/Input.cpp`):
- "Just pressed/released" compares current with the snapshot `beginFrame` takes before polling. A press and release (or the reverse) within one poll is lost entirely.
- Scroll sums over one poll; mouse delta is position minus the snapshot. `reset` leaves both positions.
- State is global, not per Game Layer: a newly switched layer sees keys still held.
- Out-of-range codes, `Invalid` included, read false and are not stored.

Feeding (`OrcEngine/source/Orc/Graphics/Window.cpp`):
- Key repeat (`GLFW_REPEAT`) is ignored.
- Modifiers are the `mods` of the last key press or release, unknown keys included; mouse events do not update them. So `capsLock`/`numLock` read false until the first key event, even when the lock is on.
- No focus callback here; GLFW itself sends releases for held keys and buttons on focus loss.
- Mouse position is in window coordinates (top left, y down): not framebuffer pixels, not world. No screen-to-world helper exists. It equals world only with Camera position 0, zoom 1, rotation 0 (`OrcEngine/source/Orc/Graphics/Camera.cpp`).

Events:
- `Window::close` and GLFW callbacks call `Engine::onEvent`; handlers read sizes from `Window` (`OrcEngine/source/Orc/Engine/Engine.cpp`).
- A new event: the enum, an emit in `Window`, engine handling in `Engine::onEvent`; layers get it through `GameLayer::onEvent` (`OrcEngine/include/Orc/Engine/GameLayer.hpp`). `Event::Invalid` is never emitted.

Adding or reordering a key or button:
- Change the enum, the GLFW `switch` (a miss silently gives `Invalid`), and `OrcEngine.Scripting/Orc/Key.cs` or `OrcEngine.Scripting/Orc/MouseButton.cs`, which carry explicit numbers. The `switch` and the numbered C# lists are written out on purpose: they can be compared line by line.
- Append at the end. Only `Backspace`=117 and `Extra5`=7 are asserted (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`): a reorder before them, or a wrong C# number, compiles and reads the wrong key.
- State arrays hold 256 keys and 16 buttons (`OrcEngine/include/Orc/Input/Input.hpp`).
- `SpecialKeys` field order is repeated in `OrcEngine/source/Orc/Script/ScriptInterop.hpp`, `OrcEngine/source/Orc/Script/Scripting.cpp`, `OrcEngine.Scripting/Internal/InteropTypes.cs` and `OrcEngine.Scripting/Orc/SpecialKeys.cs`.
