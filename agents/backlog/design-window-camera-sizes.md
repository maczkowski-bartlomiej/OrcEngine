# Window sizes, the event callback and the camera view have more than one way in

Type: design
Modules: window-camera, engine, scripting-sdk
Found: 2026-12-24, design review

## Problem

- **Sizes:** two resize handlers refresh the Window Size and the Framebuffer Dimensions in different ways, and startup assumes the requested size. Decided: always read the real size, with one function for startup and both GLFW callbacks.
- **Getters:** each size has three getters. `getSize` and `getFramebufferSize` are enough.
- **Event callback:** a game can set `VideoSettings::eventCallback`, but `Engine` replaces it without a message. Chosen direction: the constructor of `Window` takes the callback, and the field, the setter and the null guards go. The close handler repeats `close`.
- **Camera view:** `Camera` takes a rectangle, but a `left` or `top` other than 0 moves the pivot off center. Chosen direction: it takes only a view size, named so, because the glossary keeps "Viewport" for the renderer.
- **Camera rotation:** `Camera` uses radians and does not wrap, Drawables use degrees and wrap. Decided: degrees everywhere, in C++ and C#.
- **Small things:** `Gui::end` sets `DisplaySize`, which the GLFW backend has already set in `NewFrame`. `initGLAD` creates the whole window. `m_viewMatrix` is only a local value. `Gui` has commented-out font code.

## Where

- `OrcEngine/source/Orc/Graphics/Window.cpp`: `initGLAD`, `updateFramebufferDimensions`, `onWindowResize`, `onFramebufferResize`, `close`, `setCallbacks`, `setVsync`
- `OrcEngine/include/Orc/Graphics/Window.hpp`: `VideoSettings`, `setEventCallback`, the size getters
- `OrcEngine/source/Orc/Graphics/Camera.cpp`: the constructors, `setViewportSize`, `rotate`, `setRotation`, `recalculateViewMatrix`
- `OrcEngine/source/Orc/Graphics/Gui.cpp`: `Gui`, `end`
- `OrcEngine/source/Orc/Engine/GameLayer.cpp`: `GameLayer`, `syncCameraWithWindow`
- `OrcEngine/source/Orc/Engine/Engine.cpp`: `Engine`, `onEvent`
- `OrcEngine.Scripting/Orc/Camera.cs`: `Rotation`, `Rotate`
- `TestProject/source/CameraTest.cpp`: `onUpdate`
- `TestProject/TestProject.Scripts/ScriptTestScript.cs`: `CAMERA_ROTATION_SPEED`

## Cost

When the system gives a smaller window than requested, the camera is wrong until the first resize. A game's own callback is dropped without a message. Mixing up the two rotation units is easy. About 113 lines less.

## Decide

- Nothing is open. No resize event may be sent during startup, because the renderer does not exist yet.
