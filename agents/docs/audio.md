# audio

## Purpose

A thin layer over FMOD Studio: loads banks, plays fire-and-forget Audio Events and controls mixer buses.

## Key types

- `Audio` (`OrcEngine/source/Orc/Audio/Audio.cpp`): owns the FMOD Studio system and the loaded banks.
- `Bus` (`OrcEngine/source/Orc/Audio/Bus.cpp`): non-owning, move-only wrapper of one FMOD bus pointer.
- `Audio::AudioSettings` (`OrcEngine/include/Orc/Audio/Audio.hpp`): channel count and bank paths, set through `Config`.
- `ORC_FMOD_CALL` (`OrcEngine/source/Orc/Audio/AudioUtility.hpp`): any result but `FMOD_OK` aborts.
- Tests: none automated beyond reading a bus in `TestProject/TestProject.Scripts/SmokeTestScript.cs`; `TestProject/source/AudioTest.cpp` is manual.

## Relationships

- `Engine` creates `Audio`, calls `update` once per frame (with or without an active layer), and destroys it after layers and resources (`OrcEngine/source/Orc/Engine/Engine.cpp`).
- Layers reach it through `LayerContext`; C# through glue in `OrcEngine/source/Orc/Script/Scripting.cpp` and `OrcEngine.Scripting/Orc/Audio.cs`.
- FMOD is a manually installed SDK (`cmake/FindFMOD.cmake`), linked `PUBLIC`; its libraries are copied next to the demo (`CMakeLists.txt`).

## Rules

Banks and names (`OrcEngine/source/Orc/Audio/Audio.cpp`):
- Load order: master, strings, then `bankPaths`, each with its sample data. All stay loaded until shutdown; nothing loads later.
- Master and strings banks have default paths and are mandatory (`OrcEngine/include/Orc/Audio/Audio.hpp`). Other banks must be listed by the app (`TestProject/source/main.cpp`).
- Paths look like "event:/SFX/sfx1", "bus:/" (master), "bus:/SFX", "bus:/Music". Buses and events are authored in the banks; the engine creates and pre-loads no bus. No FMOD Studio project is in the repo.
- A missing bank, or a wrong event or bus name, is fatal; there is no existence query. The demo's "Play not existing event" button aborts on purpose (`TestProject/source/AudioTest.cpp`).
- Bank paths resolve from the working directory. The demo copies assets only as a `TestProject` post-build step, so a bank change alone may not be recopied (`CMakeLists.txt`).

Playback:
- `play` starts an instance and releases it at once: no handle, so no per-sound stop, parameter, position or volume (`OrcEngine/source/Orc/Audio/Audio.cpp`).
- The engine has no loop control: looping is authored in the bank. Only `Bus::stop` or shutdown ends a playing event early (`OrcEngine/include/Orc/Audio/Audio.hpp`, `OrcEngine/source/Orc/Audio/Bus.cpp`).
- `stop` cuts every event on the bus immediately, without fade-out; `pause`/`resume` set the bus paused flag (`OrcEngine/source/Orc/Audio/Bus.cpp`).
- Volume is passed to FMOD unclamped; callers keep it in 0..1 themselves (`OrcEngine/source/Orc/Audio/Bus.cpp`, `TestProject/TestProject.Scripts/ScriptTestScript.cs`).

Lifetime and setup:
- A `Bus` must not be used after `Audio` dies. Destroying it changes nothing in FMOD: volume and pause persist.
- Each `getBus` allocates a new wrapper (`OrcEngine/source/Orc/Audio/Audio.cpp`). C# must `Dispose` it (`OrcEngine.Scripting/Orc/Bus.cs`).
- FMOD starts with normal init flags in every build type: no Live Update (`OrcEngine/source/Orc/Audio/Audio.cpp`).
- The long startup log, speaker mode included, stays on purpose, for diagnosis (`OrcEngine/source/Orc/Audio/Audio.cpp`).
