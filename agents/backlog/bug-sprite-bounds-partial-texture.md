# The global bounds of a sprite that shows part of a texture are in the wrong place

Type: bug
Modules: drawables
Found: 2026-12-24, session map-project

## Problem

`Sprite::getLocalRect` returns the texture rect, including its `left` and `top`. The quad itself starts at 0,0. For a texture rect that does not start at 0,0, `getGlobalRect` is therefore shifted away from what is drawn.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Graphics/Sprite.cpp`: `Sprite::getLocalRect`, `Sprite::updateVerticesPositions`
- `OrcEngine/source/Orc/Graphics/Texturable.cpp`: `Texturable::calculateGlobalRect`

## Cost

Hit tests and collisions with sprites from a sprite sheet or an animation use the wrong area.

## Decide

- Should the local rect of a sprite start at 0,0, like that of a rectangle and a circle?
