Status: done
verify: exit 0

- `test`: exit 0 (run a second time: all six pictures byte-identical). `docs`: exit 0, all cards under 4096 bytes. Build log: no warnings.
- Scratch script with `pillow` (deleted after use): exit 0. Exactly six files, 800x600, mode RGB; log frames 65, 70, 75, 85, 90, 95, each during the second visit.
- 17 files changed (6 new); all are named in the task.
- Searches: no `glad` in `OrcEngine/include/`; the only pixel read is `glReadPixels` in `Framebuffer::read`. `end` calls `read`, `copyToWindow`, `bindWindow` in that order. Without a request, no framebuffer object is created (by reading the code).
- Pictures, all opened: upright, no ImGui, background (25, 25, 25):
  - CameraTest: two zombies, centre and lower right.
  - CirclesTest: labelled grid with 11 cells; "Red + Inner Radius Max" is empty, as a ring without width is.
  - InputTest: the soldier aims to the upper right.
  - RectanglesTest: labelled grid with 12 rectangles.
  - SpritesTest: labelled grid with 6 soldiers and zombies.
  - ScriptTest: help text, green square, red ring, soldier, cyan line.
- Beyond the task: `request` is also fatal for an empty callback, which would otherwise be ignored silently. `architecture.md` "Data" now names the pictures as an output.
- Deviations: none.
- UI changes to look at: in a visible window, the captured frames must not flicker (checklist in `spec.md`). Not checked here: the run is hidden.

## Open questions

- `OrcEngine/source/Orc/Graphics/PictureCapture.cpp` line 37: when a game calls `setClearColor` in `onUpdate` of the captured frame, the picture gets the new color, while an uncaptured frame would still show the old one. The demo sets it in `onRender`, so it is not affected. Is this acceptable?
