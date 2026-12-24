# scripting-interop

## Purpose

Hosts .NET 10 and carries calls both ways: Script callbacks in, SDK calls out.

## Key types

- `NativeApiTable`, `ManagedLifecycleTable`, `NativeScriptContext`, `Interop*` (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`): C++ side of the layouts; C# mirrors in `OrcEngine.Scripting/Internal/`.
- `Scripting` (`OrcEngine/source/Orc/Script/Scripting.cpp`): hosting, all `*Glue` functions, table filling.
- `orc::Script` (`OrcEngine/source/Orc/Script/Script.cpp`): move-only owner of one managed `GCHandle`.
- `ScriptRuntime` (`OrcEngine.Scripting/Internal/ScriptRuntime.cs`): managed entry points, leak counts.
- `NativeBindings` (`OrcEngine.Scripting/Internal/NativeBindings.cs`): the SDK's way to native code.
- Tests: only `TestProject/TestProject.Scripts/SmokeTestScript.cs`, partial.

## Relationships

- `Engine` creates `Scripting` right after the logger; shutdown clears layers, calls `verifyShutdown`, then frees resources and subsystems (`OrcEngine/source/Orc/Engine/Engine.cpp`).
- `GameLayer` owns the scripts and dispatches to them; `renderScripts` opens its own scene (`OrcEngine/source/Orc/Engine/GameLayer.cpp`). Layer switches repeat `OnAttach`/`OnDetach` (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`).
- Load order: hostfxr, SDK assembly, `ScriptRuntime.Initialize`, then the optional consumer assembly (`OrcEngine/source/Orc/Script/Scripting.cpp`). Relative paths, the runtime config included, resolve against the working directory.
- Only the `TestProject` targets build the C# assemblies and copy `nethost` (`CMakeLists.txt`).

## Rules

- Tables and structs match by field order and signature. C# checks `NativeApiTable.structSize`, C++ checks `ManagedLifecycleTable.structSize`; a same-size reorder or wrong signature passes. C++ `static_assert`s pin sizes; C# has none, and `NativeScriptContext` and `Interop*` have no cross-side check (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`, `OrcEngine.Scripting/Internal/ScriptRuntime.cs`).
- `Key`, `MouseButton`, log levels are hand-copied; only `Backspace`=117 and `Extra5`=7 are asserted, C++ side only (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`, `OrcEngine.Scripting/Orc/Key.cs`, `OrcEngine.Scripting/Orc/Logger.cs`).
- A new binding touches: the table and its size assert (`OrcEngine/source/Orc/Script/ScriptInterop.hpp`); glue and assignment (`OrcEngine/source/Orc/Script/Scripting.cpp`, unchecked: a miss is a null call); `OrcEngine.Scripting/Internal/NativeApiTable.cs`; a wrapper calling `EnsureMainThread` (`OrcEngine.Scripting/Internal/NativeBindings.cs`); the SDK class in `OrcEngine.Scripting/Orc/`.
- A new lifecycle call also needs `OrcEngine.Scripting/Internal/ManagedLifecycleTable.cs`, assignment in `Initialize`, the C++ null check, and forwarding through `Scripting`, `Script` and `GameLayer`.
- Drawables are `new`ed in glue and freed only by `Dispose` (`transformableDestroy`); no finalizers. A new wrapper type must register and unregister, or leaks go unseen; an undisposed one aborts at shutdown (`OrcEngine.Scripting/Internal/ScriptRuntime.cs`). `Bus` likewise (`busDestroy`).
- `Texture`/`Font` are non-owning Resource Handles (`const Ref<T>*`); never free them (`OrcEngine/source/Orc/Script/Scripting.cpp`).
- `OnDestroy` runs when `orc::Script` dies; a layer still referenced at `verifyShutdown` keeps scripts alive and aborts (`OrcEngine.Scripting/Internal/ScriptRuntime.cs`).
- `Context` is injected by a `[ThreadStatic]` only during construction, then held; its camera is the layer's (`OrcEngine.Scripting/Orc/Script.cs`, `OrcEngine/source/Orc/Engine/GameLayer.cpp`).
- Native calls are main-thread only (the thread that ran `Initialize`) (`OrcEngine.Scripting/Internal/NativeBindings.cs`).
- Managed entry points catch everything and call `fatal`, which aborts; keep that on new ones. Glue checks pointers with `ORC_FATAL_CHECK` (`OrcEngine.Scripting/Internal/ScriptRuntime.cs`, `OrcEngine/source/Orc/Script/Scripting.cpp`).
- `bool` crosses as one byte only because of `DisableRuntimeMarshalling` (`OrcEngine.Scripting/AssemblyInfo.cs`).
