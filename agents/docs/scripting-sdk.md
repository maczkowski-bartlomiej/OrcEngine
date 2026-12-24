# scripting-sdk

## Purpose

The public C# API (`Orc` namespace, .NET 10) that a Script is written against. Boundary mechanics: `agents/docs/scripting-interop.md`.

## Key types

- `Script`, `ScriptContext` (`OrcEngine.Scripting/Orc/Script.cs`, `OrcEngine.Scripting/Orc/ScriptContext.cs`): callbacks; `Context` is usable from the constructor on. Subclasses need a public parameterless constructor.
- `Sprite`, `Rectangle`, `Circle`, `Text`, `Bus`: `IDisposable` Native Wrappers that own a native object (`OrcEngine.Scripting/Orc/Sprite.cs`, `OrcEngine.Scripting/Orc/Bus.cs`).
- `Texture`, `Font`, `Camera`, `Renderer`, `Input`, `Audio`, `*Resources`: non-owning, never disposed (`OrcEngine.Scripting/Orc/Texture.cs`, `OrcEngine.Scripting/Orc/Camera.cs`).
- Tests: `TestProject/TestProject.Scripts/SmokeTestScript.cs`.

## Relationships

- Each wrapper calls `NativeBindings` (`OrcEngine.Scripting/Internal/NativeBindings.cs`). Value types convert to `Interop*` by implicit operators (`OrcEngine.Scripting/Internal/InteropTypes.cs`).

## Rules

Lifetime:
- Second `Dispose` does nothing; later member use or `Draw` throws `ObjectDisposedException` (`OrcEngine.Scripting/Orc/Rectangle.cs`).
- `OnAttach` repeats on layer switches, so creating wrappers there needs disposal in `OnDetach`, or reuse (`OrcEngine/source/Orc/Engine/GameLayerManager.cpp`). Every `GetBus` is a new owned `Bus`.

New wrapper or property:
- Copy `OrcEngine.Scripting/Orc/Circle.cs`: create returns `InteropDrawableHandles`, then `RegisterWrapper`; `Dispose` flags, unregisters, destroys through the transformable handle, nulls all.
- A property calls `ThrowIfDisposed`, then `NativeBindings`. Pass the handle matching the C++ class that declares it (object, transformable, texturable); `Text` has no texturable one (`OrcEngine/source/Orc/Script/Scripting.cpp`).
- `Transformable`/`Texturable` constructors are internal: game code cannot subclass them (`OrcEngine.Scripting/Orc/Transformable.cs`).

Behaviour:
- `Camera.ApplyZoom(f)` multiplies the zoom; a zoom of 0 or less aborts. Camera angles are radians, drawable angles degrees (`OrcEngine/source/Orc/Graphics/Camera.cpp`).
- `BorderThickness` and `InnerRadius` are fractions, not pixels; values outside 0..1 are accepted, not clamped (`TestProject/shaders/composite2d.frag.glsl`).
- `new Color()` is white, `default(Color)` is transparent black (`OrcEngine.Scripting/Orc/Color.cs`).
- Draw only in `OnRender`, inside its Scene Scope (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- Unknown resource, bus or audio event name aborts; it cannot be caught (`OrcEngine/source/Orc/Audio/Audio.cpp`, `OrcEngine/source/Orc/Engine/ResourceHolder.cpp`).
- Null: names, `Draw` arguments and `Sprite`'s texture throw; `Text` strings become empty; `Texture`/`Font` setters accept null (`OrcEngine.Scripting/Orc/Text.cs`).
- `TextString`, `Font`, `Texture` getters return the C# cache, not native state (`OrcEngine.Scripting/Orc/Texturable.cs`).
- `Logger.Fatal` logs twice on purpose: the first line shows where in the script it happened (`OrcEngine.Scripting/Orc/Logger.cs`).

Per-frame cost:
- String calls allocate closures: `Logger`, `Play`, `GetBus`, `GetResource`, `Text` creation, `TextString` set. `GetBus`/`GetResource` also allocate wrappers: cache them (`OrcEngine.Scripting/Internal/NativeBindings.cs`).

Enums: `Key`, `MouseButton` currently match C++ name for name (`OrcEngine/include/Orc/Input/Keyboard.hpp`, `OrcEngine/include/Orc/Input/Mouse.hpp`).

Not exposed to scripts (`OrcEngine.Scripting/Orc/ScriptContext.cs`): animation, ImGui, window, layer switching, events, custom mesh draw, `Random`, `Clock`. `Logger` has only `Info`, `Warning`, `Fatal` (`OrcEngine.Scripting/Orc/Logger.cs`).
