# Engine: Config cleanup and shaderResources

## Answer
(1) `Config.hpp:14-18` and `Engine.hpp:34` + `Engine.cpp:148-151`; nothing reads or calls them (`version::*` in the start log is separate). (2) `Config.hpp:23` loses its value; `Engine` gets a `ShaderResources m_shaderResources`, loads it if the path is non-empty, clears it before the window; `LayerContext` gets `shaderResources`. `Engine.cpp:68` is the only place that builds a `LayerContext`. The script context lists members by name and needs no change (C++ or C#).

## Facts
- Order: window (GL context, GLAD) `Engine.cpp:52`, renderer `:55`; loads `:64-66`. Put `if (!config.shadersPath.empty()) m_shaderResources.loadResources(config.shadersPath);` there. Clear with `:91-93`, before `m_window.reset()` `:99`; layers (holding `Ref<Shader>`) already die at `:85`. Designated initializers at `:69-78` must follow the member order of `LayerContext`.
- Loading before any draw works: the `Renderer` constructor compiles its own shader before the first frame (`Renderer.cpp:21`).
- Manifest: `<RESOURCE name="" path="vertex" path2="fragment"/>`, paths relative to the working directory. Missing file, attribute or shader file is fatal; an empty document is not (`ResourceHolder.cpp:69-91`, `Shader.cpp:106`). The demo has no `assets/shaders.xml` today.
- Compile or link error: `ORC_FATAL` with "Vertex shader compilation", "Fragment shader compilation" or "Shader link failure" plus the GL info log (`Shader.cpp:125-168`). Neither the name nor the path of the shader is in the message.
- `Shader()` leaves program 0 (`Shader.hpp`); move constructor and move assignment exist (`Shader.cpp:17-33`), copy is deleted. `compile` deletes the old program first, so reload is safe.
- `Renderer::draw(vertexArray, shader, transform)` sets `mat4 u_viewProjectionMatrix` and `mat3 u_transform` (`Renderer.cpp:262-276`); a missing one is silent. It binds no textures, needs an index buffer, draws `GL_TRIANGLES` with uint32 indices inside a scene; blend on, depth test off.
- Attribute location = index in the `BufferLayout`, from 0, one vertex buffer only, float types only (`VertexArray.cpp:28-55`). `setLayout` before `addVertexBuffer`.

## Minimal shader pair (layout `{Float3 a_position, Float4 a_color}`)
```glsl
#version 460 core
layout (location = 0) in vec3 a_position;
layout (location = 1) in vec4 a_color;
uniform mat4 u_viewProjectionMatrix;
uniform mat3 u_transform;
out vec4 v_color;
void main() {
	vec3 p = u_transform * vec3(a_position.xy, 1.0);
	v_color = a_color;
	gl_Position = u_viewProjectionMatrix * vec4(p.xy, a_position.z, 1.0);
}
// fragment
#version 460 core
in vec4 v_color;
out vec4 o_color;
void main() { o_color = v_color; }
```

## Proof in the Smoke Test
- Log lines: "Loading shaders." and `"Resources:\n\tType: Shaders\n\tManifest: {}\n\tLoaded: {}"` (`ResourceHolder.cpp:66,98`). The manifest is printed as configured.
- `EXPECTED` (`scripts/smoke.py:21`) is matched as a plain substring of the whole log (`:54-56`), so a multi-line entry works: `"Type: Shaders\n\tManifest: assets/shaders.xml\n\tLoaded: 1"` (count = entries in the demo's Manifest).
- The demo then needs `config.shadersPath` set (`TestProject/source/main.cpp:19`), a new `assets/shaders.xml` and shader files under `assets/` (decision 44). This proves loading and compiling only. Proving use needs `getResource` plus a mesh draw in a Test Layer; a picture check of it needs a Reference Picture approved by the human.

## Code map
| Place | Symbol | What it does / change | Callers, tests |
|---|---|---|---|
| `OrcEngine/include/Orc/Engine/Config.hpp:12-33` | `struct Config` | remove `:14-18` (then `<string>` at `:4` may be unused); `:23` `FilePath shadersPath;` | filled by `TestProject/source/main.cpp:12` (sets none of these) |
| `OrcEngine/include/Orc/Engine/Engine.hpp:33-34` | `LayerContext& getLayerContext(); const LayerContext& getLayerContext() const;` | remove the const one | non-const: `main.cpp:42,43` |
| `OrcEngine/include/Orc/Engine/Engine.hpp:52-54` | resource members | add `ShaderResources m_shaderResources;` | |
| `OrcEngine/source/Orc/Engine/Engine.cpp:25,64-78,81-106,148-151` | `Engine(const Config&)`, `~Engine`, const getter | load, init, clear; delete getter | `EntryPoint.cpp` |
| `OrcEngine/include/Orc/Engine/LayerContext.hpp:15-27` | `struct LayerContext` (window, renderer, pictureCapture, audio, gameLayerManager, fontResources, textureResources, animationResources, input, scripting) | add `ShaderResources& shaderResources;`; header already includes `ResourceHolder.hpp` | every layer constructor takes `LayerContext&` |
| `OrcEngine/include/Orc/Engine/ResourceHolder.hpp:18-36` | `Resources<T>`: `const Ref<T>& getResource(std::string_view) const; void loadResources(const FilePath&); void clear();`, `ShaderResources` | no change | instantiated `ResourceHolder.cpp:199` |
| `OrcEngine/include/Orc/Graphics/Renderer.hpp` | `void draw(const Ref<VertexArray>&, const Ref<Shader>&, const Matrix& transform);` | no change | no demo caller |
| `OrcEngine/source/Orc/Script/Scripting.cpp:892-903` | `createScript(std::string_view, LayerContext&, Camera&)` | builds `NativeScriptContext` (renderer, input, audio, camera, textureResources, fontResources; 48 bytes, `ScriptInterop.hpp:96-105`, mirror `OrcEngine.Scripting/Internal/NativeScriptContext.cs`) | no change |

## Lines in `agents/docs/*.md` that become untrue
- `engine.md:41`: "`ShaderResources` and `Config::shadersPath` are unused by `Engine`".
- `engine.md:23`: construction order lacks shaders.
- `architecture.md:16`: `Resources` lists "fonts, textures and animations" only.
- Nothing else: `engine.md:10,24,36` and `rendering.md:33` stay true. No card names the version fields, `gameName` or the const getter. (Lines about shader folders and post-build copies change with the deployment tasks, not these two.)

## Unsure
- Nothing was built or run; GL behaviour is from reading the code.
- `decisions.md` does not say whether this session adds a custom mesh demo (`design-single-mesh-class.md` is later), so how far the proof goes is the Planner's call.
