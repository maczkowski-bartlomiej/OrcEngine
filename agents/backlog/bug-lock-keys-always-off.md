# Caps Lock and Num Lock always read as off

Type: bug
Modules: input, window-camera, scripting-sdk
Found: 2026-12-24, session map-project

## Problem

GLFW reports the lock keys in its modifier bits only when the input mode `GLFW_LOCK_KEY_MODS` is on. Nothing sets it, so `capsLock` and `numLock` are always false, also in C#. InputTest shows both.

Found by reading the code; not reproduced yet.

## Where

- `OrcEngine/source/Orc/Input/Keyboard.cpp`: `glfwKeyModsToOrcSpecialKeys`
- `OrcEngine/source/Orc/Graphics/Window.cpp`: `Window::initGLAD`, `Window::setCallbacks`

## Cost

Two fields of the public API never work.

## Decide

- Turn the input mode on, or remove the two fields?
