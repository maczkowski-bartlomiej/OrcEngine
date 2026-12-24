#include "TestLayer.hpp"

TestLayer::TestLayer(orc::LayerContext& layerContext, std::string_view name)
	: orc::GameLayer(layerContext), m_name(name), m_neighbours(demo::getLayerNeighbours(name))
{
}

void TestLayer::onAttach()
{
	ORC_LOG_INFO("Switching to {}.", m_name);
	m_layerContext.window.setTitle(m_name);
}

void TestLayer::onUpdate(float deltaTime)
{
	demo::handleLayerNavigation(m_layerContext, m_neighbours.previous, m_neighbours.next);

	update(deltaTime);
}

void TestLayer::onRender()
{
	m_layerContext.renderer.setClearColor(orc::Color(25, 25, 25, 255));

	m_layerContext.renderer.beginScene(m_camera);
	draw();
	m_layerContext.renderer.endScene();
}

void TestLayer::onGuiRender()
{
	renderGui();

	// Last, because the order of ImGui::Begin decides which new window is on top
	demo::renderNavigationMenu(m_layerContext.gameLayerManager);
}
