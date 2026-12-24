# The Animator points back to its Sprite, and nothing tests it

Type: design
Modules: drawables, test-project
Found: 2026-12-24, design review

## Problem

`Animator` holds a pointer to the `Sprite` that owns it. The pointer has to follow every copy and move, so `Sprite` writes all four of those functions by hand. Chosen direction: the `Animator` does not know the `Sprite`; its update gives the current Texture Rect, and the `Sprite` applies it.

No code plays an Animation: `AnimationTest` draws an empty screen, although the demo loads `player_animation`. The feature stays, so the Test Layer has to show it. The rule in the test-project card that `player_animation` is not loaded is wrong.

## Where

- `OrcEngine/include/Orc/Graphics/Animator.hpp`: `Animator`, `setSprite`
- `OrcEngine/source/Orc/Graphics/Animator.cpp`: `update`
- `OrcEngine/source/Orc/Graphics/Sprite.cpp`: the copy and move functions
- `TestProject/source/AnimationTest.cpp`: `AnimationTest`
- `TestProject/assets/animations.xml`: `player_animation`
- `agents/docs/test-project.md`: the list of unused assets

## Cost

A new member of `Sprite` has to be added to four functions; a missed one is lost on every copy. The Animator can break without anyone noticing. About 45 lines less in the engine; the demo grows by some lines.

## Decide

- Does the game call one update on the `Sprite`, or does it update the `Animator` and pass the `Sprite`?
- Do the frames of `player_animation` fit one of the demo's textures? If not, the Test Layer needs other frames, and changes to assets need the human's OK.
