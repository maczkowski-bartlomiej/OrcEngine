# 06 · Config cleanup and shader Manifest for games

Session: engine-deployment · Effort: medium · Blocked by: 04

## Why

A game can set a name, a version or `shadersPath` in `Config`, and nothing happens. Games and the later custom mesh demo need their own shaders like any other resource.

## Read first

- `OrcEngine/include/Orc/Engine/Config.hpp` lines 1-35 (edit): `Config`
- `OrcEngine/include/Orc/Engine/LayerContext.hpp` lines 15-27 (edit): `LayerContext`
- `OrcEngine/include/Orc/Engine/Engine.hpp` lines 31-55 (edit): `getLayerContext`, the resource members
- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 60-151 (edit): loading, `LayerContext`, `~Engine`, the const getter
- `OrcEngine/source/Orc/Engine/ResourceHolder.cpp` lines 63-99 (read): `Resources<Shader>::loadResources`; no change
- `TestProject/source/main.cpp` lines 13-35 (edit): the demo's `Config`
- `scripts/smoke.py` lines 20-29 (edit): `EXPECTED`
- `OrcEngine/shaders/composite2d.vert.glsl` lines 1-41 (read): the style of a shader

## Callers

- `majorVersion`, `minorVersion`, `patchVersion`, `gameName`: only `Config.hpp`. The start log uses `orc::version`, which stays.
- `Config::shadersPath`: only `Config.hpp`; docs `engine.md:41`.
- `Engine::getLayerContext() const`: no caller; `main.cpp:42,43` calls the other one on a non-const `Engine`.
- `LayerContext{...}`: built only in `Engine.cpp:68`. Its designated initializers must follow the order of the members.
- `ShaderResources`: `ResourceHolder.hpp:34`; already instantiated in `ResourceHolder.cpp`.

## Change

- `Config.hpp`: remove the three version fields, `gameName` and `#include <string>`. `FilePath shadersPath;` has no value; a comment says that it is the Manifest of the game's own shaders and that empty means none.
- `LayerContext.hpp`: `ShaderResources& shaderResources;` between `fontResources` and `textureResources`.
- `Engine.hpp`, `Engine.cpp`: a member `ShaderResources m_shaderResources`. After the fonts: load it only if `config.shadersPath` is not empty. Pass it into `LayerContext`. Clear it in `~Engine` with the other resources, before the window and its GL context. Remove the const `getLayerContext`.
- The demo:
  - New `TestProject/assets/shaders.xml` with one entry: `<RESOURCE name="colored_mesh_shader" path="assets/shaders/colored_mesh.vert.glsl" path2="assets/shaders/colored_mesh.frag.glsl"/>`.
  - New `TestProject/assets/shaders/colored_mesh.vert.glsl` and `colored_mesh.frag.glsl`, in the style of the engine's shaders. Vertex: `a_position` (`vec3`, location 0), `a_color` (`vec4`, location 1), uniforms `mat4 u_viewProjectionMatrix` and `mat3 u_transform`, which `Renderer::draw` for a mesh sets; the transform applies to x and y, z passes through. Fragment: writes the color. `notes/engine.md` has a minimal pair.
  - `main.cpp`: `config.shadersPath = "assets/shaders.xml";`.
  - These three files are the only change in `TestProject/assets`; the human allowed them.
- `scripts/smoke.py`: `EXPECTED` gets `"Type: Shaders\n\tManifest: assets/shaders.xml\n\tLoaded: 1"`. It is matched as a plain part of the whole log, so an entry of several lines works.
- Docs, at most 4096 bytes per card (`engine.md` has 4018, `test-project.md` about 4030 after task 04):
  - `engine.md`: line 23 names shaders in the construction order; line 41 becomes the rule: `shadersPath` is empty by default and then nothing is loaded; when it is set, a missing file is fatal, because a wrong path would otherwise go unnoticed.
  - `architecture.md:14`: `Resources` also holds shaders.
  - `test-project.md`: `colored_mesh_shader` is loaded at startup and nothing draws with it yet.
- `agents/backlog/design-single-mesh-class.md`: after the "Decided:" line, add that its demo can use `colored_mesh_shader` from `TestProject/assets/shaders.xml` and adapt it.

## Tests

- **Smoke Test, new entry in `EXPECTED`**: one shader was loaded. It also proves that the shader compiles and links: an error there ends in `ORC_FATAL` (`Shader.cpp:125-168`) before this line is logged.
- **missingShaderManifestIsFatal** (by hand): set `config.shadersPath` to `assets/missing.xml`, build, run `ai.py test`: it fails and the log has "Failed to load XML file". Revert it.
- **emptyShadersPathLoadsNothing** (by hand): remove the line from `main.cpp`, build, run `ai.py test`: it fails only because the log misses the new entry; the log has no "Loading shaders.". Revert it.

## Done when

- A search for `majorVersion|minorVersion|patchVersion|gameName` in `OrcEngine/` and `TestProject/` finds nothing.
- `Engine.hpp` declares `getLayerContext` once.
- `grep -n "shaderResources = m_shaderResources" OrcEngine/source/Orc/Engine/Engine.cpp` finds one line: layers get the store that `Engine` loads. Task 07 compiles a use of it in a game (**layerContextHasShaders**).
- `grep -n "colored_mesh_shader" agents/backlog/design-single-mesh-class.md` finds one line, and it says that the demo of that issue can use and adapt the shader.
- `git status` shows exactly three new files under `TestProject/assets` and no other change there.
- `ai.py verify` exits with 0 after both reverts.

## Test filter

none

## Out of scope

- A mesh that is drawn with the shader, and a new Test Layer.
- Shaders for C# scripts: `NativeScriptContext` stays as it is.

## Stop if

- The new shader does not compile with the pair above.
- A picture differs from its Reference Picture.
