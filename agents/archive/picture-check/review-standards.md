# Standards review: picture-check

## Must fix

1. `OrcEngine/source/Orc/Graphics/Framebuffer.hpp:20`: `void bind();` is not `const`. `CODING_STANDARDS.md`, "Logical Constness": OpenGL bind methods are marked `const`.

2. `TestProject/TestProject.Scripts/SmokeTestScript.cs:15`: `private static readonly Vector2f FIXED_MOUSE_POINT`. `CODING_STANDARDS.md`, C# "Naming Conventions": private static fields are `s_camelCase`; `UPPER_SNAKE_CASE` is for constants, and this is a static field, not a `const`. Should be `s_fixedMousePoint`.

3. `agents/docs/test-project.md:23` ("Adding a layer"): the steps do not say that a layer which draws goes into `PICTURE_LAYERS` and `LAYERS` (`scripts/pictures.py`), so the card is now incomplete. `AGENTS.md`, "Module cards": a change that makes a card untrue updates it in the same commit. A link to `reference-pictures.md` is enough; the card is at 4084 of 4096 bytes, so tighten it too.

4. `agents/backlog/bug-slow-exit-after-fatal.md:13-14`: both `## Where` entries name no symbol, only a description. `agents/backlog/README.md`, "File shape": `## Where` names the file and the symbol.

## Fix now

None.

## Backlog

None.
