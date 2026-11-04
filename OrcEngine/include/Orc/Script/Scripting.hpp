#pragma once

#include <string_view>

#include "Core/Memory.hpp"
#include "Core/Types.hpp"

namespace orc {

struct ManagedLifecycleTable;
class Script;
struct LayerContext;
class Camera;

class Scripting
{
public:
	explicit Scripting(const FilePath& scriptAssemblyPath = {});
	~Scripting();

	Scripting(const Scripting&) = delete;
	Scripting& operator=(const Scripting&) = delete;
	Scripting(Scripting&&) = delete;
	Scripting& operator=(Scripting&&) = delete;

	Script createScript(std::string_view typeName, LayerContext& layerContext, Camera& camera);
	void destroyScript(void* handle);
	void onAttach(void* handle);
	void onDetach(void* handle);
	void onUpdate(void* handle, float deltaTime);
	void onRender(void* handle);
	void verifyShutdown();

private:
	void loadHostFxr();
	void initializeRuntime();

	FilePath m_scriptAssemblyPath;

	void* m_hostfxrLib = nullptr;
	void* m_hostfxrInitializeForRuntimeConfig = nullptr;
	void* m_hostfxrGetRuntimeDelegate = nullptr;
	void* m_hostfxrClose = nullptr;

	UniquePtr<ManagedLifecycleTable> m_lifecycleTable;
	FilePath m_hostfxrPath;
};

}
