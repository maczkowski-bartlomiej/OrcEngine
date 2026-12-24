# Drawables repeat their quad, bounds and update-flag code

Type: design
Modules: drawables
Found: 2026-12-24, design review

## Problem

- **Quad:** `Sprite`, `Circle` and `Rectangle` each override `updateVerticesPositions` with the same code; the size is always that of `getLocalRect`. Color, border color and border thickness are written to the four vertices by copied loops. `Texturable` can build the positions once and offer one helper for the vertex fields.
- **Bounds:** the global rect code of `Texturable` and `Text` is the same apart from the source of the rect. The "update when needed" check is repeated in both as well.
- **Flags:** nine setters of `Transformable` each set two flags and call the callback.
- **Dead code:** the constructor `Texturable(Ref<Texture>)`, the shape type loop in `Sprite`, the default constructor of `Animation`, and the initializer list of `Color()`.

Decided: `Rectangle::setSize` makes a negative size positive, as `Circle::setRadius` and `setScale` already do.

## Where

- `OrcEngine/source/Orc/Graphics/Texturable.cpp`: `getGlobalRect`, `getVertices`
- `OrcEngine/source/Orc/Graphics/Text.cpp`: `getGlobalRect`, `getLocalRect`, `getVertices`
- `OrcEngine/source/Orc/Graphics/Transformable.cpp`: all setters
- `OrcEngine/source/Orc/Graphics/Sprite.cpp`: `updateVerticesPositions`
- `OrcEngine/source/Orc/Graphics/Shapes/Circle.cpp`: `updateVerticesPositions`, the border setters
- `OrcEngine/source/Orc/Graphics/Shapes/Rectangle.cpp`: `updateVerticesPositions`, `setSize`, the border setters
- `OrcEngine/include/Orc/Graphics/Color.hpp`: `Color`

## Cost

A new Drawable or setter must know the protected flags. A missed flag draws an outdated shape. About 120 lines less.

## Decide

- Nothing is open. `getInverseTransformMatrix` has no caller but stays: the human keeps unused features.
