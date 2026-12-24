#include "Graphics/Framebuffer.hpp"

#include <algorithm>
#include <cstddef>

#include <glad/glad.h>

#include "Core/Debug.hpp"

namespace orc {

Framebuffer::Framebuffer(const Vector2u& size)
	: m_size(size)
{
	const GLsizei width = static_cast<GLsizei>(size.x);
	const GLsizei height = static_cast<GLsizei>(size.y);

	glCreateRenderbuffers(1, &m_colorBufferID);
	glNamedRenderbufferStorage(m_colorBufferID, GL_RGBA8, width, height);

	glCreateRenderbuffers(1, &m_depthStencilBufferID);
	glNamedRenderbufferStorage(m_depthStencilBufferID, GL_DEPTH24_STENCIL8, width, height);

	glCreateFramebuffers(1, &m_rendererID);
	glNamedFramebufferRenderbuffer(m_rendererID, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, m_colorBufferID);
	glNamedFramebufferRenderbuffer(m_rendererID, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthStencilBufferID);

	const GLenum status = glCheckNamedFramebufferStatus(m_rendererID, GL_FRAMEBUFFER);
	ORC_FATAL_CHECK(status == GL_FRAMEBUFFER_COMPLETE, "Failed to create a framebuffer of {}x{}\n\tStatus: {}", size.x, size.y, status);
}

Framebuffer::~Framebuffer()
{
	glDeleteFramebuffers(1, &m_rendererID);
	glDeleteRenderbuffers(1, &m_depthStencilBufferID);
	glDeleteRenderbuffers(1, &m_colorBufferID);
}

void Framebuffer::bind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, m_rendererID);
}

void Framebuffer::bindWindow()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Picture Framebuffer::read() const
{
	const size_t rowSize = static_cast<size_t>(m_size.x) * 3;
	Picture picture{.width = m_size.x, .height = m_size.y, .pixels = std::vector<uint8_t>(rowSize * m_size.y)};

	glBindFramebuffer(GL_READ_FRAMEBUFFER, m_rendererID);
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	glReadPixels(0, 0, static_cast<GLsizei>(m_size.x), static_cast<GLsizei>(m_size.y), GL_RGB, GL_UNSIGNED_BYTE, picture.pixels.data());
	glPixelStorei(GL_PACK_ALIGNMENT, 4);

	// GL gives the bottom row first
	for (size_t top = 0, bottom = m_size.y - 1; top < bottom; ++top, --bottom)
	{
		uint8_t* topRow = picture.pixels.data() + top * rowSize;
		std::swap_ranges(topRow, topRow + rowSize, picture.pixels.data() + bottom * rowSize);
	}

	return picture;
}

void Framebuffer::copyToWindow() const
{
	const GLint width = static_cast<GLint>(m_size.x);
	const GLint height = static_cast<GLint>(m_size.y);
	glBlitNamedFramebuffer(m_rendererID, 0, 0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
}

}
