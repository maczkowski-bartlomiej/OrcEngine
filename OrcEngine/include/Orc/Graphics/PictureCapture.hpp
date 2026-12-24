#pragma once

#include <functional>

#include "Core/Memory.hpp"
#include "Core/Types.hpp"
#include "Graphics/Picture.hpp"

namespace orc {

class Framebuffer;

// Captures what the engine draws in one frame, without ImGui
class PictureCapture
{
public:
	using Callback = std::function<void(const Picture&)>;

	PictureCapture();
	~PictureCapture();

	PictureCapture(const PictureCapture&) = delete;
	PictureCapture& operator=(const PictureCapture&) = delete;
	PictureCapture(PictureCapture&&) = delete;
	PictureCapture& operator=(PictureCapture&&) = delete;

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

}
