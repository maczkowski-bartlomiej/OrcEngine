# A new size, radius or texture rect is ignored until the drawable moves

Type: bug
Modules: drawables, scripting-sdk
Found: 2026-12-24, session map-project

## Problem

`setSize`, `setRadius` and `setTextureRect` do not mark the vertex positions as out of date; only the transform setters do. After the first draw or `getGlobalRect`, the quad and its bounds keep the old size until the position, origin, rotation or scale is set. Animations are affected when their frames differ in size, and so are the C# properties.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Graphics/Texturable.cpp`: `Texturable::setTextureRect`, `Texturable::getVertices`, `Texturable::getGlobalRect`
- `OrcEngine/source/Orc/Graphics/Shapes/Rectangle.cpp`: `Rectangle::setSize`
- `OrcEngine/source/Orc/Graphics/Shapes/Circle.cpp`: `Circle::setRadius`

## Cost

A game that resizes a shape sees nothing happen, or the change arrives later with an unrelated move.

## Decide

- Should these setters mark the positions as out of date, like the transform setters do?
