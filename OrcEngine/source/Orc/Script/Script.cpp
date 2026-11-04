#include "Script/Script.hpp"
#include "Script/Scripting.hpp"

namespace orc {

Script::Script(Scripting* scripting, void* handle) noexcept
	: m_scripting(scripting)
	, m_handle(handle)
{
}

Script::~Script()
{
	if (m_scripting && m_handle)
	{
		m_scripting->destroyScript(m_handle);
		m_handle = nullptr;
		m_scripting = nullptr;
	}
}

Script::Script(Script&& other) noexcept
	: m_scripting(other.m_scripting)
	, m_handle(other.m_handle)
{
	other.m_scripting = nullptr;
	other.m_handle = nullptr;
}

Script& Script::operator=(Script&& other) noexcept
{
	if (this != &other)
	{
		if (m_scripting && m_handle)
		{
			m_scripting->destroyScript(m_handle);
		}

		m_scripting = other.m_scripting;
		m_handle = other.m_handle;

		other.m_scripting = nullptr;
		other.m_handle = nullptr;
	}
	return *this;
}

void Script::onAttach()
{
	if (m_scripting && m_handle)
	{
		m_scripting->onAttach(m_handle);
	}
}

void Script::onDetach()
{
	if (m_scripting && m_handle)
	{
		m_scripting->onDetach(m_handle);
	}
}

void Script::onUpdate(float deltaTime)
{
	if (m_scripting && m_handle)
	{
		m_scripting->onUpdate(m_handle, deltaTime);
	}
}

void Script::onRender()
{
	if (m_scripting && m_handle)
	{
		m_scripting->onRender(m_handle);
	}
}

}
