# rendering

## Purpose

`Renderer` batches 2D quads (shapes, sprites, glyphs, lines) into one draw call, and draws custom meshes unbatched (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).

## Key types

- `Renderer` (`OrcEngine/include/Orc/Graphics/Renderer.hpp`): scene scope, batch, texture slots, viewport and clear.
- `Vertex` (`OrcEngine/include/Orc/Graphics/Vertex.hpp`): the one batched vertex format.
- `Shader` (`OrcEngine/source/Orc/Graphics/Shader.cpp`), `VertexArray`, `VertexBuffer`, `IndexBuffer`, `BufferLayout` (all in `OrcEngine/include/Orc/Graphics/`): GL wrappers.
- Tests: none; the demos are in `TestProject/source/`.

## Relationships

- `OrcEngine/source/Orc/Engine/Engine.cpp` owns the renderer: `clear()` each frame, `setViewport` (framebuffer size) at start and on resize, destroyed before the window.
- Game Layers open their own scene in `onRender` (in the demo, `TestProject/source/TestLayer.cpp` does it) and set the clear color, which applies from the next `clear()`.
- Scripts draw in a second scene, over the layer's (`OrcEngine/source/Orc/Engine/GameLayer.cpp`), through glue in `OrcEngine/source/Orc/Script/Scripting.cpp`.
- `PictureCapture` redirects drawing to a `Framebuffer` for one frame; see [engine](engine.md).
- `Camera` supplies view-projection, copied at `beginScene` (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).

## Rules

- `Vertex` members, the `BufferLayout` in `OrcEngine/source/Orc/Graphics/Renderer.cpp` and `location`s in `TestProject/shaders/composite2d.vert.glsl` match by order, not name. Nothing checks it.
- `OrcEngine/source/Orc/Graphics/VertexArray.cpp` numbers attributes from 0 for each buffer (a second buffer overwrites the first) and sends all as float attributes; matrix types do not work.
- `shapeType` in `TestProject/shaders/composite2d.frag.glsl`: 0 sprite and line, 1 rectangle, 2 circle (uses `localPosition`), 3 glyph (red channel is alpha). Rectangle borders assume UVs span 0..1. The plain numbers in C++ and in the shader are on purpose: four fixed values, and the shader cannot use a C++ enum.
- Quad vertex order is top-left, top-right, bottom-left, bottom-right (`OrcEngine/source/Orc/Graphics/Texturable.cpp`, `OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- 32 texture slots, and 32.0 means untextured. Repeated in `OrcEngine/include/Orc/Graphics/Renderer.hpp`, `OrcEngine/include/Orc/Graphics/Vertex.hpp`, `OrcEngine/source/Orc/Graphics/Text.cpp` and `TestProject/shaders/composite2d.frag.glsl`. Hardware units are only logged.
- Flush: `endScene`, a 33rd texture, a full batch, a custom-mesh draw, or public `flush()`. `MAX_QUADS` is 2000 but the `>=` test holds 1999 (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- Scenes do not nest; submitting outside one aborts; `endScene` without one does not (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- Draw order is submission order; depth test is off (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- `beginScene` sets blend and depth state only. The `u_textures` samplers are set once, in the constructor (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- Vertices are copied on submit; textures are held by `Ref` until flush (`OrcEngine/source/Orc/Graphics/Renderer.cpp`).
- A custom-mesh shader gets `u_viewProjectionMatrix` and a `mat3 u_transform` (`OrcEngine/source/Orc/Graphics/Renderer.cpp`); a missing uniform is silent (`OrcEngine/source/Orc/Graphics/Shader.cpp`).
- Shaders load from the folder "shaders" in the working directory (`OrcEngine/source/Orc/Graphics/Renderer.cpp`). They live in `TestProject/shaders/`; `CMakeLists.txt` copies them in a post-build step of `TestProject`, which runs only when the executable links, so an edit to shaders or assets alone is not copied.
- The fragment shader indexes `u_textures` with a per-vertex value, which GLSL does not guarantee for mixed textures in one draw (`TestProject/shaders/composite2d.frag.glsl`).
