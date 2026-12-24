# The native API table and its glue are written out by hand

Type: design
Modules: scripting-interop
Found: 2026-12-24, design review

## Problem

Each of the 89 table entries has its signature in `ScriptInterop.hpp`, the same signature on the glue function, and an assignment in `Scripting.cpp`. Nothing checks the assignment: a forgotten one is a null call at run time. Only `Scripting.cpp` includes the table, so it can be defined after the glue, with each member initialized from its function (`decltype(&fooGlue) foo = &fooGlue;`).

About 60 glue functions have one shape: check the pointer, convert the arguments, call one method, convert the result. A template over the method pointer with conversion overloads can replace them and keep the check.

## Where

- `OrcEngine/source/Orc/Script/ScriptInterop.hpp`: `NativeApiTable`
- `OrcEngine/source/Orc/Script/Scripting.cpp`: the glue functions and the table assignment
- `agents/docs/scripting-interop.md`: the steps for a new binding

## Cost

A new property costs about 12 lines of glue plus two unchecked assignments. About 400 lines less, no change to a public API.

## Decide

- Is a template for the simple glue acceptable? It saves about 300 of the 400 lines, but overloaded methods such as `setPosition` need a cast, and compiler errors get harder to read.
