# Custom meshes need four shallow classes with hidden ordering rules

Type: design
Modules: rendering
Found: 2026-12-24, design review

## Problem

To draw a custom mesh, a game combines `VertexArray`, `VertexBuffer`, `IndexBuffer` and `BufferLayout` and has to know rules that nothing checks:

- The layout must be set before the buffer is added; later calls do nothing.
- A second vertex buffer overwrites the attributes of the first.
- Integer, bool and matrix attributes are sent as float attributes and do not work.
- A mesh without an index buffer dereferences null when it is drawn.

`Renderer` binds and draws through the raw IDs itself. Outside the engine's own quad batch, nothing uses these classes, so nothing tests them.

Decided: custom meshes with custom shaders stay a feature. Chosen direction: one `Mesh` that gets its vertices, float layout and indices in the constructor.

The demo of this issue can use `colored_mesh_shader` from `TestProject/assets/shaders.xml` and adapt it.

## Where

- `OrcEngine/include/Orc/Graphics/VertexArray.hpp`: `VertexArray`
- `OrcEngine/include/Orc/Graphics/VertexBuffer.hpp`: `VertexBuffer`
- `OrcEngine/include/Orc/Graphics/IndexBuffer.hpp`: `IndexBuffer`
- `OrcEngine/include/Orc/Graphics/BufferLayout.hpp`: `BufferLayout`, `Element::name` (stored, never read)
- `OrcEngine/source/Orc/Graphics/Renderer.cpp`: the constructor and `draw` for a vertex array

## Cost

A wrong attribute type or a second buffer renders wrong without a message. About 200 lines less.

## Decide

- Does the quad batch use `Mesh` too, with a dynamic vertex buffer, or a few OpenGL calls of its own?
- Which Test Layer shows a custom mesh with its own shader? The standards ask for a use of every feature, and there is none today.
