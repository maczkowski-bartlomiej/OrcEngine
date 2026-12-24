# 03 · Capture a frame and save the six pictures

Session: picture-check · Effort: medium · Blocked by: 02

## Why

The Smoke Test needs a picture of what each layer draws. The pixels of the hidden window cannot be trusted, so the engine draws the frame into its own framebuffer object. A game can use the same capture.

## Read first

- `OrcEngine/source/Orc/Engine/Engine.cpp` lines 50-133 (edit): constructor, `~Engine`, `Engine::run` (task 02 changed a few lines)
- `OrcEngine/include/Orc/Engine/Engine.hpp` lines 1-50 (edit): members
- `OrcEngine/include/Orc/Engine/LayerContext.hpp` lines 1-27 (edit): `LayerContext`
- `TestProject/source/DemoUtilities.cpp` lines 1-46 (edit): `LAYER_NAMES`, `advanceSmokeTest`
- `OrcEngine/include/Orc/Orc.hpp` lines 27-44 (edit): the list of public headers
- `OrcEngine/source/Orc/Graphics/StbImage.cpp` lines 1-3 (edit): the only file with an stb implementation; `scripts/lint.py` already excuses it from the namespace rule
- `OrcEngine/source/Orc/Graphics/Texture.cpp` lines 20-89 (read): the pattern for a GL handle with DSA calls and `ORC_FATAL_CHECK`

## Callers

Nothing is removed or renamed. `LayerContext{...}` is constructed only in `OrcEngine/source/Orc/Engine/Engine.cpp` line 64.

## Change

**`OrcEngine/include/Orc/Graphics/Picture.hpp`, `OrcEngine/source/Orc/Graphics/Picture.cpp`** (new)

```cpp
// The pixels of one drawn frame, without ImGui
struct Picture
{
	uint32_t width = 0;
	uint32_t height = 0;
	std::vector<uint8_t> pixels; // RGB, 3 bytes per pixel, the top row first, no padding

	void saveToFile(const FilePath& filePath) const; // PNG; the folder must exist
};
```

`saveToFile` uses `stbi_write_png` with 3 components. It returns 0 on failure, which is fatal (`ORC_FATAL_CHECK`, the message has the path).

**`OrcEngine/source/Orc/Graphics/StbImage.cpp`**: also `STB_IMAGE_WRITE_IMPLEMENTATION` and `<stb_image_write.h>`. The header lies beside `stb_image.h`: `vcpkg.json` and `CMakeLists.txt` stay as they are.

**`OrcEngine/source/Orc/Graphics/Framebuffer.hpp`, `Framebuffer.cpp`** (new, internal; not in `Orc.hpp`)

- `class Framebuffer`: `explicit Framebuffer(const Vector2u& size)`, the destructor, `void bind()`, `static void bindWindow()`, `Picture read() const`, `void copyToWindow() const`. Copy and move are deleted.
- It owns a framebuffer object with two renderbuffers, `GL_RGBA8` for colour and `GL_DEPTH24_STENCIL8`, both single-sample, made with DSA calls (`glCreateFramebuffers`, `glNamedRenderbufferStorage`, …). An incomplete one is fatal.
- `read`: `glReadPixels` as `GL_RGB`, `GL_UNSIGNED_BYTE`, with `GL_PACK_ALIGNMENT` 1 during the call and 4 again after it. GL gives the bottom row first, so turn the rows around here, not with the global `stbi_flip_vertically_on_write`.
- `copyToWindow`: `glBlitNamedFramebuffer` to framebuffer 0, colour only, `GL_NEAREST`.

**`OrcEngine/include/Orc/Graphics/PictureCapture.hpp`, `OrcEngine/source/Orc/Graphics/PictureCapture.cpp`** (new)

```cpp
// Captures what the engine draws in one frame, without ImGui
class PictureCapture
{
public:
	using Callback = std::function<void(const Picture&)>;

	PictureCapture();
	~PictureCapture();
	// copy and move deleted

	// Captures the next frame that is drawn: the current one when called in onUpdate or a script's OnUpdate.
	// The callback runs once, after the layer and its scripts have drawn. A second request before that is fatal.
	void request(Callback callback);

private:
	friend class Engine; // a game must not begin or end a capture

	void begin(const Vector2u& framebufferSize);
	void end();

	Callback m_requested;
	Callback m_active;
	UniquePtr<Framebuffer> m_framebuffer; // only between begin and end
};
```

- `Framebuffer` is forward-declared in the header; the destructor is defined in the `.cpp`.
- `begin`: without a request, or with a width or height of 0 (minimized window), it does nothing, so the request waits. Otherwise move `m_requested` to `m_active`, create and bind the framebuffer, and clear colour and depth. The clear is needed because `Renderer::clear` ran before `onUpdate`, on the window. The clear color is then the one that the window was cleared with.
- `end`: without an active capture it does nothing. Otherwise read the picture, copy it to the window, bind the window again, drop the framebuffer, and then call the callback. A request made in the callback is for the next frame.

**`OrcEngine/include/Orc/Orc.hpp`**: `Graphics/Picture.hpp` and `Graphics/PictureCapture.hpp`, in alphabetical order after `IndexBuffer.hpp`.

**`OrcEngine/include/Orc/Engine/LayerContext.hpp`**: `PictureCapture& pictureCapture;` after `renderer`, with its forward declaration. The initializer in `Engine.cpp` line 64 names its fields, so add it there in the same place.

**`OrcEngine/include/Orc/Engine/Engine.hpp`, `Engine.cpp`**: `UniquePtr<PictureCapture> m_pictureCapture`, created after the renderer and reset before it. In `run`: `begin(m_window->getFramebufferSize())` between `updateScripts` and `onRender`, `end()` between `renderScripts` and `m_gui->begin()`.

**`TestProject/source/DemoUtilities.cpp`**

- Beside `LAYER_NAMES`, a list `PICTURE_LAYERS`: CameraTest, CirclesTest, InputTest, RectanglesTest, SpritesTest, ScriptTest. A comment says that `scripts/pictures.py` has the same list (task 04) and why the others are missing: without ImGui, AnimationTest and AudioTest draw nothing, and Menu is only navigation.
- `advanceSmokeTest`: `visit` is the index of the layer that is requested next, so the layer that ends its visit now is number `visit - 1` of the tour (visit 0 ends the first `Menu`). When `visit - 1` is in the last round and its layer is in `PICTURE_LAYERS`, request a picture. The callback saves it to `pictures/<layer>.png`, relative to the working directory, `build/<preset>`. The function creates the folder first (`std::filesystem::create_directories`). ScriptTest is the last layer of the tour and ends its second visit at `visit == 18`, in the `else` branch: put the request before the `if`.
- After saving, the callback logs `ORC_LOG_INFO("Smoke test: saved the picture of {} in frame {}", <layer>, frame)`. `frame` is the static counter of `advanceSmokeTest`, read inside the callback, so the line shows the frame that was drawn and not the one of the request.
- The mouse point (first statement) belongs to task 02; leave it.

**Docs**

- `agents/docs/engine.md`: `PictureCapture` in the construction and destruction order and in the frame order. Rules with their reasons: the capture is never read from the window, because OpenGL does not guarantee the pixels of a hidden window; no ImGui, because its windows show live values; RGB only, because blending also writes alpha; the captured frame is copied to the window, so that a visible window does not flicker.
- `agents/docs/architecture.md`: the capture in "Start" and "Frame", if it fits in one clause each.
- `agents/docs/rendering.md` (3806 of 4096 bytes): one short line that `PictureCapture` redirects drawing to a `Framebuffer` for one frame; details in the engine card.
- `agents/docs/smoke-test.md`: which layers are captured, in which frame, and the folder. Task 05 owns the "Pass" rule of this card, task 04 the rule about approval.
- `GLOSSARY.md`, after "Renderer" or beside "Reference Picture": **Picture**: "The pixels of one drawn frame without ImGui, in RGB with the top row first." _Avoid_: Screenshot, snapshot, image dump. The file already has uncommitted changes of this session ("Smoke Test", "Reference Picture"): keep them.

## Tests

In the demo run. No unit test: the project has none for C++, and the pixels need a GL context.

- **Six pictures:** delete `build/windows-debug/pictures`, run `ai.py test`. The folder then holds exactly `CameraTest.png`, `CirclesTest.png`, `InputTest.png`, `RectanglesTest.png`, `SpritesTest.png` and `ScriptTest.png`.
- **Last frame of the second visit:** `build/windows-debug/logs/TestProject.log` has exactly six lines `Smoke test: saved the picture of …`: CameraTest in frame 65, CirclesTest 70, InputTest 75, RectanglesTest 85, SpritesTest 90, ScriptTest 95. (A visit has 5 frames, and layer `i` of `LAYER_NAMES` ends its second visit in frame `5 * (11 + i)`.) Each line comes after the second `Switching to <layer>.`, and before any later `Switching to` line.
- **Format:** each is 800x600 and has 3 channels without alpha. Check with a script in `agents/scratch/` that declares `pillow` (`Image.open(path).mode == "RGB"`).
- **Content:** open each picture with the Read tool. It is upright, shows no ImGui window, and its background is (25, 25, 25). InputTest shows the soldier turned towards the upper right. ScriptTest shows what the script draws, not only the background. Write one line per picture into the report.
- **Nothing else changed:** `ai.py verify` exits 0, so the script checks and the layer switches still pass.

## Done when

- The tests above pass, and the build shows no new warning (`agents/scratch/logs/build.log`).
- A search for `glad` in `OrcEngine/include/` finds nothing.
- Without a request, `run` creates no framebuffer object.
- **Window pixels are never read:** a search for `glReadPixels|glReadnPixels|glReadBuffer|glCopyTex|glGetTextureImage` in `OrcEngine/source/`, `OrcEngine/include/` and `TestProject/source/` finds only the `glReadPixels` in `Framebuffer::read`, and `PictureCapture::end` calls `read` before `bindWindow`.
- **The captured frame reaches the window:** `PictureCapture::end` calls `copyToWindow` for every capture. Whether a visible window flickers can only be checked by the human (checklist in `spec.md`): name it in the report under the UI changes to look at.
- `ai.py docs` finds no broken path; a card over 4096 bytes is tightened now, because `finish` fails on it.

## Test filter

None: no step has a filter.

## Out of scope

- Deleting old pictures before a run, comparing, and failing on a missing one (tasks 04 and 05).
- A C# binding.
- Pictures of the other layers, or with ImGui.

## Stop if

- `stb_image_write.h` is not in `STB_INCLUDE_DIRS`.
- A picture is empty, or misses what the layer draws in the window, and the order of the calls in `run` does not explain it.
- The capture needs a change to `Renderer`'s blend state or to a shader.
