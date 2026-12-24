# A layer switch takes effect in the middle of a frame

Type: design
Modules: engine
Found: 2026-12-24, design review

## Problem

`setActiveLayer` switches at once. After a switch in `onUpdate`, the frame loop still finishes the frame with the old layer, so its scripts get `OnUpdate` and `OnRender` after `OnDetach`. A switch inside `onDetach` runs the same `onDetach` again, and one inside `onAttach` attaches the new layer's scripts twice. The engine card lists these as rules that every caller must know.

The lifecycle steps of `GameLayer` are public as well, although only `Engine` and `GameLayerManager` call them, so a game can break their order.

Chosen direction: `setActiveLayer` only records the wanted layer, and `run` applies it at the start of the next frame. The lifecycle steps become private.

## Where

- `OrcEngine/source/Orc/Engine/GameLayerManager.cpp`: `setActiveLayer`, `clear`
- `OrcEngine/source/Orc/Engine/Engine.cpp`: `run`, `onEvent`
- `OrcEngine/include/Orc/Engine/GameLayer.hpp`: `syncCameraWithWindow`, `attachScripts`, `detachScripts`, `updateScripts`, `renderScripts`, `m_scripts`, `m_isAttached`
- `agents/docs/engine.md`: the rules about switching layers

## Cost

A script that releases something in `OnDetach` and uses it in `OnUpdate` fails on every layer switch. About 5 lines more code, a few card rules less.

## Decide

- What does `getActiveLayer` return between the request and the switch: the old layer or the requested one?
- When two switches are requested in one frame, does the last one win, or is that fatal?
