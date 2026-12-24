#pragma once

#include "Core/Types.hpp"
#include "Graphics/Picture.hpp"

namespace orc {

// Something to draw into instead of the window, with colour, depth and stencil
class Framebuffer
{
public:
	explicit Framebuffer(const Vector2u& size);
	~Framebuffer();

	Framebuffer(const Framebuffer&) = delete;
	Framebuffer& operator=(const Framebuffer&) = delete;
	Framebuffer(Framebuffer&&) = delete;
	Framebuffer& operator=(Framebuffer&&) = delete;

	void bind() const;
	static void bindWindow();

	Picture read() const;
	void copyToWindow() const;

private:
	Vector2u m_size;
	RendererID m_rendererID = 0;
	RendererID m_colorBufferID = 0;
	RendererID m_depthStencilBufferID = 0;
};

}
