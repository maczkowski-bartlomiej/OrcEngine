# Textures have two upload paths, and some RGB images load skewed

Type: design
Modules: drawables, engine
Found: 2026-12-24, design review

## Problem

Nothing sets `GL_UNPACK_ALIGNMENT`, so OpenGL expects rows padded to 4 bytes. An RGB image whose width * 3 is not a multiple of 4 should therefore load skewed. This was read from the code, not reproduced: the only RGB image of the demo is 612 pixels wide, which hides it.

`loadFromFile` and `loadFromMemory` each create the texture, set the filters and upload. They differ in one point: RGB from a file is stored as RGB8, RGB from memory as RGBA8. Decided: one shared upload with one rule for the storage format.

`Font` and `Texture` are also built in two steps, a default constructor and then a load. A default `Font` has no atlas, and laying out `Text` with it dereferences null without a log line. Chosen direction: constructors that load, and no default state.

`Font::getCharacter` has three fallbacks for states that cannot occur, because all codes from 0 to 126 are filled at load. An array and one `?` fallback are enough.

## Where

- `OrcEngine/source/Orc/Graphics/Texture.cpp`: `loadFromFile`, `loadFromMemory`
- `OrcEngine/include/Orc/Graphics/Texture.hpp`: the constructors
- `OrcEngine/source/Orc/Graphics/Font.cpp`: `loadFromFile`, `getCharacter`
- `OrcEngine/include/Orc/Graphics/Font.hpp`: the constructors, `m_characters`
- `OrcEngine/source/Orc/Engine/ResourceHolder.cpp`: `loadResources` for fonts and textures

## Cost

A likely bug that appears with the first RGB image of another width. A change to filtering or wrapping has to be made twice. About 40 lines less.

## Decide

- Which image checks the alignment fix in the demo? A new file in `TestProject/assets/` needs the human's OK; pixels made in code and loaded from memory do not.
