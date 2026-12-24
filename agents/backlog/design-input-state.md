# Input keeps keys and buttons in two copies and lets layers feed it

Type: design
Modules: input, window-camera, scripting-sdk
Found: 2026-12-24, design review

## Problem

- **Two copies:** keys and mouse buttons are the same state machine, written twice, with the range check in up to eight places. One private template can hold it.
- **Pairs:** the press and release methods differ only in a bool.
- **Open feed:** layers get a mutable `Input`, so a layer can call `beginFrame` and erase "Just Pressed" for the rest of the frame. Only `Window` needs these methods. Chosen direction: `LayerContext` and the script context hold a `const Input`. The Smoke Test sets the mouse point through `LayerContext` (`advanceSmokeTest` in `TestProject/source/DemoUtilities.cpp`), so with a `const Input` there it needs another way.
- **Dead code:** `Input::reset` and `Event::Invalid` have no use, and `glfwKeyToOrcKey` takes modifiers it ignores. The modifier mapping is a loop with a switch where six assignments do.
- **Names:** the glossary says Modifiers and forbids SpecialKeys, but the code and `CODING_STANDARDS.md` use `SpecialKeys`. Decided: rename it to `Modifiers` in C++, C# and the standards.

## Where

- `OrcEngine/source/Orc/Input/Input.cpp`: all queries, the setters, `reset`
- `OrcEngine/include/Orc/Input/Input.hpp`: `Input`
- `OrcEngine/source/Orc/Input/Keyboard.cpp`: `glfwKeyToOrcKey`, the modifier mapping
- `OrcEngine/include/Orc/Input/Keyboard.hpp`: `Keyboard`
- `OrcEngine/include/Orc/Input/Mouse.hpp`: `Mouse`
- `OrcEngine/include/Orc/Events/Event.hpp`: `Event`
- `OrcEngine/include/Orc/Engine/LayerContext.hpp`: `input`
- `OrcEngine/source/Orc/Graphics/Window.cpp`: `setCallbacks`
- `OrcEngine/source/Orc/Script/ScriptInterop.hpp`: `NativeScriptContext`
- `OrcEngine.Scripting/Orc/SpecialKeys.cs`: `SpecialKeys`

## Cost

A change to what "Just Pressed" means has to be made for keys and for buttons. A layer can break the input of the frame without an error. About 110 lines less.

## Decide

- `Keyboard` and `Mouse` are classes used only as namespaces. Do `Key` and `MouseButton` move directly into `orc`, as in C#?
