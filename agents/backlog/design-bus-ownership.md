# A Bus is an owned object although it owns nothing

Type: design
Modules: audio, scripting-interop, scripting-sdk
Found: 2026-12-24, design review

## Problem

`Audio::getBus` returns a `UniquePtr<Bus>`, but `Bus` only holds a pointer that belongs to FMOD. For that, the interop has a destroy function, and the C# `Bus` has `IDisposable`, leak tracking and a disposed check in six members. A script that forgets to dispose a bus aborts at shutdown, although nothing leaked.

Chosen direction: `Bus` is a small value in C++ and a plain wrapper without `Dispose` in C#. The glossary (Bus, Native Wrapper) and the section "Native Ownership, Disposal & Thread Safety" of `CODING_STANDARDS.md` describe today's shape and change with it.

`Audio` also keeps a list of banks only to unload them before it releases the FMOD system, which probably does that by itself.

## Where

- `OrcEngine/include/Orc/Audio/Bus.hpp`: `Bus`
- `OrcEngine/include/Orc/Audio/Audio.hpp`: `getBus`, `m_banks`
- `OrcEngine/source/Orc/Audio/Audio.cpp`: `getBus`, `~Audio`
- `OrcEngine/source/Orc/Script/Scripting.cpp`: `audioGetBusGlue`, `busDestroyGlue`
- `OrcEngine.Scripting/Orc/Bus.cs`: `Bus`
- `TestProject/include/AudioTest.hpp`: the map of buses
- `TestProject/TestProject.Scripts/SmokeTestScript.cs`: the use of `Bus`
- `./GLOSSARY.md`: Bus, Native Wrapper

## Cost

Scripts manage a lifetime that does not exist, and a mistake there aborts the game. About 50 lines less, 12 more without the bank list.

## Decide

- How does the FMOD pointer cross to C# without a public constructor that takes a raw pointer?
- Does the FMOD documentation confirm that releasing the system unloads the banks? If not, the bank list stays.
