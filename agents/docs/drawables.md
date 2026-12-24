# Drawables

## Purpose

What a game draws (Sprite, Rectangle, Circle, Text), with their textures, fonts and animation.

## Key types

- `Transformable` (`OrcEngine/source/Orc/Graphics/Transformable.cpp`): position, origin, scale, rotation; lazy `mat3`.
- `Texturable` (`OrcEngine/source/Orc/Graphics/Texturable.cpp`): one quad; texture, texture rect, UVs, cached positions and global bounds. Base of Sprite, Rectangle (`OrcEngine/source/Orc/Graphics/Shapes/Rectangle.cpp`), Circle (`OrcEngine/source/Orc/Graphics/Shapes/Circle.cpp`).
- `Sprite` (`OrcEngine/source/Orc/Graphics/Sprite.cpp`): tint and an owned `Animator` (`OrcEngine/source/Orc/Graphics/Animator.cpp`).
- `Text` (`OrcEngine/source/Orc/Graphics/Text.cpp`): derives only `Transformable`; a vector of glyph quads.
- `Font` (`OrcEngine/source/Orc/Graphics/Font.cpp`), `Texture` (`OrcEngine/source/Orc/Graphics/Texture.cpp`): glyph atlas; move-only GL texture.
- Tests: none; demos in `TestProject/source/`.

## Relationships

- Renderer copies vertices and overwrites `textureIndex`; `shapeType` picks the shader branch (0 sprite/line, 1 rectangle, 2 circle, 3 glyph): `OrcEngine/source/Orc/Graphics/Renderer.cpp`, `TestProject/shaders/composite2d.frag.glsl`.
- `Resources<T>` loads XML manifests; fonts always at size 48 (`OrcEngine/source/Orc/Engine/ResourceHolder.cpp`).
- C# `new`s drawables, deletes via `Transformable*`, and passes `const Ref<T>*` for textures and fonts; no Animator binding (`OrcEngine/source/Orc/Script/Scripting.cpp`).

## Rules

- Pixels, +y down (`OrcEngine/source/Orc/Graphics/Camera.cpp`). Matrix is position * rotation * -origin * scale, so origin is in scaled pixels. Degrees (Camera uses radians), wrapped to [0,360); negative scale is made positive, so no mirroring (`OrcEngine/source/Orc/Graphics/Transformable.cpp`).
- Stale geometry: only transform setters dirty a `Texturable`. `setSize`, `setRadius`, `setTextureRect` (so animation too) do not: after the first `getVertices`/`getGlobalRect`, quad size and bounds stay old until a transform setter runs (`OrcEngine/source/Orc/Graphics/Texturable.cpp`).
- Texture rects are image pixels from top-left; no flip on load. `setTexture` resets the rect to the whole image (`OrcEngine/source/Orc/Graphics/Texturable.cpp`, `OrcEngine/source/Orc/Graphics/Texture.cpp`).
- Sprite local rect is the texture rect including `left`/`top`, but its quad starts at 0,0: global bounds of a sub-rect sprite are offset (`OrcEngine/source/Orc/Graphics/Sprite.cpp`).
- Rectangle border thickness is a 0..1 fraction in UV space: uneven on non-squares, wrong with a sub-rect. Circle border and `innerRadius` (hole) are fractions of the radius. Unset origin puts a circle's position at its box's top-left. Borders default to white (`TestProject/shaders/composite2d.frag.glsl`, `OrcEngine/source/Orc/Graphics/Shapes/Circle.cpp`, `OrcEngine/include/Orc/Graphics/Vertex.hpp`).
- Drawables share textures and fonts through `Ref` (`shared_ptr`). They must die before the window's GL context (`OrcEngine/source/Orc/Graphics/Texture.cpp`, `OrcEngine/source/Orc/Engine/Engine.cpp`).
- Nothing in the engine calls `Animator::update`; game code must. `durationMs` is the whole cycle; at most one frame advances per call. A finished one-shot switches to the default (which then repeats) or holds the last frame (`OrcEngine/source/Orc/Graphics/Animator.cpp`).
- Text: codes 0..126 only, byte by byte (UTF-8 gives several `?`); no kerning or wrap. Line height is the requested font size, not the face metric (`OrcEngine/source/Orc/Graphics/Text.cpp`, `OrcEngine/include/Orc/Graphics/Font.hpp`). Atlas height is not bounds-checked (`OrcEngine/source/Orc/Graphics/Font.cpp`).
- Fatal: unloadable image or font, non-RGB/RGBA image (grayscale too), unknown animation name, drawing a Sprite without texture or Text without font (`OrcEngine/source/Orc/Graphics/Texture.cpp`, `OrcEngine/source/Orc/Graphics/Animator.cpp`, `OrcEngine/source/Orc/Graphics/Renderer.cpp`). A default `Font` has no atlas; laying out `Text` with it dereferences null (`OrcEngine/source/Orc/Graphics/Text.cpp`).
