# NativeBindings writes every binding a third time

Type: design
Modules: scripting-interop, scripting-sdk
Found: 2026-12-24, design review

## Problem

About 88 methods of `NativeBindings` only call `EnsureMainThread` and forward to the table. Everything but the thread check is a pass-through. One accessor can hold the check, for example a property `Api` that calls `EnsureMainThread` and returns the table by reference; the SDK classes then call the table entry directly.

The UTF-8 marshalling (count, stack or heap buffer, encode, terminate) is written three times, in `Fatal` and in two helpers with delegates, and `Log` nests closures around them. One disposable helper can replace all of it.

## Where

- `OrcEngine.Scripting/Internal/NativeBindings.cs`: `EnsureMainThread`, `Fatal`, `Log`, all forwarding methods, the UTF-8 helpers
- `OrcEngine.Scripting/Orc/`: the callers
- `agents/docs/scripting-interop.md`: the steps for a new binding

## Cost

Every new binding needs one more method that does nothing. A fix to the marshalling has to be made three times. About 580 lines less, no change to the public C# API.

## Decide

- Nothing is open. Do this one before the other scripting issues: they all touch these methods.
