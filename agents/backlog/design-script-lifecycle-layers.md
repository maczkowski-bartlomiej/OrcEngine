# A script lifecycle call passes through layers that only forward it

Type: design
Modules: scripting-interop, scripting-sdk
Found: 2026-12-24, design review

## Problem

- **C++:** `orc::Script` calls `Scripting::onAttach`, `onDetach`, `onUpdate`, `onRender` and `destroyScript`, which only forward to the Lifecycle Table. Both sides repeat null guards, against "Assume Valid State". `Script` can hold the table and its handle itself.
- **C#:** the entry points `OnAttach`, `OnDetach`, `OnUpdate` and `OnRender` are four copies. They silently skip a null handle or a wrong type, against the Fail-Fast Crash Contract.
- **Startup state:** `Scripting` keeps the assembly path, the hostfxr path and three `void*` exports as members, although only its construction uses them.
- **Dead code:** `ScriptRuntime.ScriptAssembly`, `ScriptContext.NativeContext`, `orc::Script::getHandle`, the string overloads of `RegisterWrapper` and `UnregisterWrapper`, and the property around `s_pendingContext`.
- **Redundant branches:** the glue that sets a texture or font, and `textCreateGlue`, branch on null although both branches do the same.

## Where

- `OrcEngine/source/Orc/Script/Scripting.cpp`: the lifecycle methods, the startup code, `textCreateGlue`
- `OrcEngine/include/Orc/Script/Scripting.hpp`: `Scripting`
- `OrcEngine/source/Orc/Script/Script.cpp`: `Script`
- `OrcEngine.Scripting/Internal/ScriptRuntime.cs`: the lifecycle entry points, `RegisterWrapper`, `UnregisterWrapper`
- `OrcEngine.Scripting/Orc/Script.cs`: `PendingContext`
- `OrcEngine.Scripting/Orc/ScriptContext.cs`: `NativeContext`

## Cost

A new lifecycle call has to be forwarded in every layer. An invalid handle is skipped instead of reported. About 115 lines less.

## Decide

- Nothing is open.
