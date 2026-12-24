# The Quad Batcher has a second copy for Text and repeated vertex defaults

Type: design
Modules: rendering, drawables
Found: 2026-12-24, design review

## Problem

- **Text:** `draw` for `Text` repeats the capacity check, the Texture Slot and the copy of `submitQuad`. Both use `>=`, so a batch holds 1999 quads instead of 2000.
- **Defaults:** `Text` writes six vertex fields four times with the values they already have, and `drawLine` does the same.
- **Samplers:** the constructor of `Renderer` binds the shader and uploads the slots 0 to 31. `layout(binding = 0)` in the shader does this without code.
- **Small things:** `v_position` is passed to the fragment shader and never used, and the blend state is set in the constructor and again in `beginScene`.

Decided: a circle border is as thick as it is set. Today the shader makes it one unit thinner, so a very thin border disappears; a rectangle has no such offset. Without the offset, the vertex field `radius` has no use left and goes too.

## Where

- `OrcEngine/source/Orc/Graphics/Renderer.cpp`: `submitQuad`, `draw` for `Text`, `drawLine`, `beginScene`, the constructor
- `OrcEngine/source/Orc/Graphics/Text.cpp`: `updateVertices`
- `OrcEngine/source/Orc/Graphics/Shapes/Circle.cpp`: `setRadius`
- `OrcEngine/include/Orc/Graphics/Vertex.hpp`: `Vertex`
- `TestProject/shaders/composite2d.vert.glsl`: `v_position`, the radius attribute
- `TestProject/shaders/composite2d.frag.glsl`: `u_textures`, the circle border

## Cost

A change to batching has to be made twice, and a new vertex field in eight places. About 52 lines less.

## Decide

- Nothing is open.
