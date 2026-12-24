# The four C# drawables copy their lifetime code and hold three pointers

Type: design
Modules: scripting-sdk, scripting-interop
Found: 2026-12-24, design review

## Problem

`Sprite`, `Rectangle`, `Circle` and `Text` repeat the same fields, `ThrowIfDisposed`, `Dispose` and leak registration; only the type name differs. The copies agree today. A shared base can own all of it.

Each drawable also keeps up to three pointers to one C++ object (object, transformable, texturable) and must know which one each call takes. One `Transformable*` is enough: the glue can cast it down, because the C++ classes use single inheritance.

`Sprite(texture, position)` sets its texture twice, through a binding of its own and again through the property. The plain constructor plus the properties does the same without `spriteCreateWithTexture`.

## Where

- `OrcEngine.Scripting/Orc/Transformable.cs`: `Transformable`
- `OrcEngine.Scripting/Orc/Texturable.cs`: `Texturable`
- `OrcEngine.Scripting/Orc/Sprite.cs`: `Sprite`
- `OrcEngine.Scripting/Orc/Rectangle.cs`: `Rectangle`
- `OrcEngine.Scripting/Orc/Circle.cs`: `Circle`
- `OrcEngine.Scripting/Orc/Text.cs`: `Text`, also its two equal constructor bodies
- `OrcEngine/source/Orc/Script/ScriptInterop.hpp`: `InteropDrawableHandles`
- `OrcEngine/source/Orc/Script/Scripting.cpp`: the create, draw and texture glue
- `agents/docs/scripting-sdk.md`: the recipe to copy `Circle.cs`

## Cost

Using the wrong pointer of the three compiles and corrupts memory. A change to disposal has to be made four times; a missed one is a leak or a use after free. About 160 lines less.

## Decide

- Does the lifetime code go into `Transformable`, or into a new base class named `Drawable`, after the glossary term?
