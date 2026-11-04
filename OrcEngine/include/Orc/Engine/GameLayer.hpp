#pragma once

#include <string_view>
#include <vector>

#include "Engine/LayerContext.hpp"
#include "Events/Event.hpp"
#include "Graphics/Camera.hpp"
#include "Script/Script.hpp"

namespace orc {

class GameLayer
{
public:
	explicit GameLayer(LayerContext& layerContext);
	virtual ~GameLayer() = default;

	virtual void onAttach() {}
	virtual void onDetach() {}

	virtual void onUpdate(float deltaTime) {}
	virtual void onEvent([[maybe_unused]]Event event) {}

	virtual void onRender() {}
	virtual void onGuiRender() {}

	void syncCameraWithWindow();

	void addScript(std::string_view typeName);

	// Engine lifecycle dispatch hooks
	void attachScripts();
	void detachScripts();
	void updateScripts(float deltaTime);
	void renderScripts();

protected:
	LayerContext& m_layerContext;
	Camera m_camera;
	std::vector<Script> m_scripts;
	bool m_isAttached = false;
};

}
