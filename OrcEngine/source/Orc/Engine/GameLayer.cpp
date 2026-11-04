#include "Engine/GameLayer.hpp"

#include "Graphics/Camera.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/Window.hpp"
#include "Script/Scripting.hpp"

namespace orc {

GameLayer::GameLayer(LayerContext& layerContext)
	: m_layerContext(layerContext)
	, m_camera(0.0f, 0.0f, static_cast<float>(m_layerContext.window.getWidth()), static_cast<float>(m_layerContext.window.getHeight()))
{
}

void GameLayer::syncCameraWithWindow()
{
	m_camera.setViewportSize(0.0f, 0.0f, static_cast<float>(m_layerContext.window.getWidth()), static_cast<float>(m_layerContext.window.getHeight()));
}

void GameLayer::addScript(std::string_view typeName)
{
	Script script = m_layerContext.scripting.createScript(typeName, m_layerContext, m_camera);
	if (m_isAttached)
	{
		script.onAttach();
	}
	m_scripts.push_back(std::move(script));
}

void GameLayer::attachScripts()
{
	m_isAttached = true;
	for (auto& script : m_scripts)
	{
		script.onAttach();
	}
}

void GameLayer::detachScripts()
{
	for (auto& script : m_scripts)
	{
		script.onDetach();
	}
	m_isAttached = false;
}

void GameLayer::updateScripts(float deltaTime)
{
	for (auto& script : m_scripts)
	{
		script.onUpdate(deltaTime);
	}
}

void GameLayer::renderScripts()
{
	if (!m_scripts.empty())
	{
		m_layerContext.renderer.beginScene(m_camera);
		for (auto& script : m_scripts)
		{
			script.onRender();
		}
		m_layerContext.renderer.endScene();
	}
}

}
