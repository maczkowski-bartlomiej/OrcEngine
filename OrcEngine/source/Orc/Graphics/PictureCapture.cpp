#include "Graphics/PictureCapture.hpp"

#include <utility>

#include <glad/glad.h>

#include "Core/Debug.hpp"
#include "Graphics/Framebuffer.hpp"

namespace orc {

PictureCapture::PictureCapture() = default;

PictureCapture::~PictureCapture() = default;

void PictureCapture::request(Callback callback)
{
	ORC_FATAL_CHECK(callback != nullptr, "Cannot request a picture without a callback.");
	ORC_FATAL_CHECK(m_requested == nullptr && m_active == nullptr, "Cannot request a picture: another request is still waiting.");
	m_requested = std::move(callback);
}

void PictureCapture::begin(const Vector2u& framebufferSize)
{
	// A minimized window has no size: the request waits
	if (!m_requested || framebufferSize.x == 0 || framebufferSize.y == 0)
	{
		return;
	}

	m_active = std::exchange(m_requested, nullptr);

	m_framebuffer = createUniquePtr<Framebuffer>(framebufferSize);
	m_framebuffer->bind();

	// Renderer::clear ran before onUpdate, on the window
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void PictureCapture::end()
{
	if (!m_active)
	{
		return;
	}

	const Picture picture = m_framebuffer->read();
	m_framebuffer->copyToWindow();
	Framebuffer::bindWindow();
	m_framebuffer.reset();

	// Not active any more when the callback runs, so it can request the next frame
	const Callback callback = std::exchange(m_active, nullptr);
	callback(picture);
}

}
