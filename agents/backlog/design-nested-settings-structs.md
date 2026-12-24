# The settings structs are nested in the subsystem classes

Type: design
Modules: audio, graphics, engine
Found: 2026-10-22, session ideas

## Problem

`AudioSettings` and `VideoSettings` are declared inside `Audio` and `Window`. `Config` needs only the settings, but has to include the headers of both subsystems to get them.

## Where

- `OrcEngine/include/Orc/Audio/Audio.hpp`: `Audio::AudioSettings`
- `OrcEngine/include/Orc/Graphics/Window.hpp`: `Window::VideoSettings`
- `OrcEngine/include/Orc/Engine/Config.hpp`: `Config`

## Cost

Every file that includes `Config.hpp` also includes the audio and window headers.

## Decide

- Do the settings structs stay inside their class, or do they get headers of their own?
- Does extracting them really reduce what `Config.hpp` includes?
- What does it change for the names a game uses, such as `orc::Audio::AudioSettings`?
