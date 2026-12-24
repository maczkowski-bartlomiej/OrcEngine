# C# value types exist twice and write their equality by hand

Type: design
Modules: scripting-interop, scripting-sdk, input
Found: 2026-12-24, design review

## Problem

`InteropVector2f`, `InteropVector3f`, `InteropColor`, `InteropFloatRect` and `InteropSpecialKeys` mirror the public C# structs field by field, with conversion operators. The public structs already have the same sequential layout, and runtime marshalling is off, so the table can use them directly. The C++ interop structs stay, because `orc::Color` has constructors.

The public structs also write `Equals`, `==`, `!=` and `GetHashCode` by hand, which a `record struct` gives for free.

## Where

- `OrcEngine.Scripting/Internal/InteropTypes.cs`: the five mirror types
- `OrcEngine.Scripting/Internal/NativeApiTable.cs`: the signatures that use them
- `OrcEngine.Scripting/Orc/Vector2f.cs`: `Vector2f`
- `OrcEngine.Scripting/Orc/Vector3f.cs`: `Vector3f`
- `OrcEngine.Scripting/Orc/Color.cs`: `Color`
- `OrcEngine.Scripting/Orc/FloatRect.cs`: `FloatRect`
- `OrcEngine.Scripting/Orc/SpecialKeys.cs`: `SpecialKeys`

## Cost

A new field, such as a seventh modifier, has to be added in up to five places of one file and again in the mirror. A missed one is a silent bug. About 175 lines less.

## Decide

- `record struct` changes the text of `ToString` and treats NaN as equal to NaN. Is that fine, or does `ToString` keep its current format?
