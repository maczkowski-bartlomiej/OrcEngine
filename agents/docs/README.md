# Module cards

One card per module or concept, at most 4096 bytes. Read this index, then only the cards your work touches. A new card gets a row here in the same commit.

| Card | Covers | Code |
| :--- | :--- | :--- |
| [architecture](architecture.md) | How the parts fit together: entry, start, frame, C++ to C#, rules for all modules | the whole project |
| [engine](engine.md) | Startup, shutdown, frame loop, events, XML resources | `OrcEngine/source/Orc/Engine/` |
| [layers](layers.md) | Game layers: hooks, switching, order of attach and detach | `OrcEngine/source/Orc/Engine/` |
| [rendering](rendering.md) | Quad batching, scenes, texture slots, vertex layout, shaders | `OrcEngine/source/Orc/Graphics/`, `TestProject/shaders/` |
| [drawables](drawables.md) | Sprites, shapes, text, textures, fonts, animation | `OrcEngine/source/Orc/Graphics/` |
| [scripting-interop](scripting-interop.md) | .NET hosting, C++/C# tables, adding a binding, handle ownership | `OrcEngine/source/Orc/Script/`, `OrcEngine.Scripting/Internal/` |
| [scripting-sdk](scripting-sdk.md) | Public C# API: disposal, adding a wrapper or property, differences from C++ | `OrcEngine.Scripting/Orc/` |
| [window-camera](window-camera.md) | Window, GL context, sizes, camera math, ImGui | `OrcEngine/source/Orc/Graphics/` |
| [input](input.md) | Keyboard and mouse state, adding a key, window events | `OrcEngine/source/Orc/Input/`, `OrcEngine/include/Orc/Events/` |
| [audio](audio.md) | FMOD banks, playing events, buses | `OrcEngine/source/Orc/Audio/` |
| [core](core.md) | Logging, fail-fast, clock, random, math aliases, headers | `OrcEngine/include/Orc/Core/`, `OrcEngine/source/Orc/Core/` |
| [test-project](test-project.md) | Demo layers, adding one, names it depends on, running it | `TestProject/` |
| [smoke-test](smoke-test.md) | The automated run of the demo: tour, script and layer switch checks, pass rules | `scripts/smoke.py`, `scripts/demo.py`, `TestProject/` |
| [reference-pictures](reference-pictures.md) | The pictures of the smoke run: which layers, comparison, limits, approval | `scripts/pictures.py`, `TestProject/reference/` |
| [build](build.md) | Presets, dependencies, C# build, copy steps | `CMakeLists.txt`, `CMakePresets.json`, `cmake/`, `vcpkg.json` |

## Card shape

```markdown
# <Module>

## Purpose

<What the module is for, in one to three sentences.>

## Key types

- `<Type>` (`<path/to/file>`): <what it is responsible for>
- Tests: `<path/to/tests>`

## Relationships

- <Which modules it uses, which use it, and through what.>

## Rules

- <What must stay true and is not obvious from the code.>
- <A decision that is hard to reverse, with a one-line reason.>
```

A card says what the code does not show at a glance; it does not retell the code. When a card grows past the limit, tighten it or split it by concept.
