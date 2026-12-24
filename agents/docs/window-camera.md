# Window and camera

## Purpose

The one GLFW window and GL context, the 2D `Camera`, and the Dear ImGui backend.

## Key types

- `Window`, `VideoSettings` (`OrcEngine/source/Orc/Graphics/Window.cpp`): GLFW, context, GLAD, callbacks.
- `Camera` (`OrcEngine/source/Orc/Graphics/Camera.cpp`): view and projection matrices.
- `Gui` (`OrcEngine/source/Orc/Graphics/Gui.cpp`): ImGui lifetime and per-frame begin/end.
- Tests: none; demo `TestProject/source/CameraTest.cpp`.

## Relationships

- `Window` pushes input into `Input` and events into `Engine` (`OrcEngine/source/Orc/Engine/Engine.cpp`).
- C# gets the layer camera and no window binding (`OrcEngine/source/Orc/Script/Scripting.cpp`).

## Rules

Window (`OrcEngine/source/Orc/Graphics/Window.cpp`):
- One `Window` only: it runs `glfwInit`/`glfwTerminate` itself, so destroying a second one kills the first. A second would also take over the current context.
- Any GLFW error after init is fatal.
- No profile, fullscreen, MSAA or resizable hints. Size and `visible` are set at creation and have no setter; only title and vsync change later (`OrcEngine/include/Orc/Graphics/Window.hpp`).
- Window size (screen coordinates, as the mouse position) feeds camera and ImGui; framebuffer size feeds the viewport. Window size starts as the requested one and is read back only on resize.
- Minimized gives size 0 with no guard: the camera projection divides by zero until restore (`OrcEngine/source/Orc/Graphics/Camera.cpp`).
- `close()` and the close button only send `WindowClosed`; nothing reads `glfwWindowShouldClose`. `setEventCallback` replaces `VideoSettings::eventCallback`, and `Engine` takes it.

ImGui:
- `Gui` installs its callbacks after `Window`'s and chains to them (`OrcEngine/source/Orc/Graphics/Gui.cpp`). A GLFW input callback set later bypasses ImGui unless it chains.
- ImGui capture does not block the game: `Input` gets every key, click and scroll; nothing checks `WantCaptureMouse`/`Keyboard` (`OrcEngine/source/Orc/Graphics/Window.cpp`).
- Keyboard navigation is on (`OrcEngine/source/Orc/Graphics/Gui.cpp`).

Camera (`OrcEngine/source/Orc/Graphics/Camera.cpp`):
- view = T(c) * S(zoom) * R(-rotation) * T(-position) * T(-c), c = half the view size.
- Position is an offset in pixels, +y down: (0,0) shows the rect from the origin. Zoom and rotation pivot on world point position + c (screen centre).
- c ignores the view's `left`/`top`; non-zero values move the pivot off centre. The engine passes 0 (`OrcEngine/source/Orc/Engine/GameLayer.cpp`).
- Rotation is radians, unwrapped; positive turns the picture counterclockwise.
- `zoom(factor)` and C# `ApplyZoom(factor)` multiply the zoom, like `scale` (`OrcEngine.Scripting/Orc/Camera.cs`). A zoom of 0 or less is fatal.
- No screen-to-world or world-to-screen conversion exists (`OrcEngine/include/Orc/Graphics/Camera.hpp`).
- Position starts at 0 only through `GLM_FORCE_CTOR_INIT` (`OrcEngine/include/Orc/Core/Types.hpp`).

Debug builds: nothing here differs except the break inside fatal errors (`OrcEngine/include/Orc/Core/Debug.hpp`).
