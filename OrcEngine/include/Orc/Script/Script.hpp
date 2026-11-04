#pragma once

#include <string_view>

namespace orc {

class Scripting;

class Script
{
public:
	Script(Scripting* scripting, void* handle) noexcept;
	~Script();

	Script(const Script&) = delete;
	Script& operator=(const Script&) = delete;

	Script(Script&& other) noexcept;
	Script& operator=(Script&& other) noexcept;

	void onAttach();
	void onDetach();
	void onUpdate(float deltaTime);
	void onRender();

	[[nodiscard]] void* getHandle() const noexcept { return m_handle; }

private:
	Scripting* m_scripting = nullptr;
	void* m_handle = nullptr;
};

}
