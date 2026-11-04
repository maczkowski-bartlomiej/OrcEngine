#include "ScriptTest.hpp"

#include "DemoUtilities.hpp"

ScriptTest::ScriptTest(orc::LayerContext& layerContext)
	: orc::GameLayer(layerContext)
{
	addScript("TestProject.Scripts.ScriptTestScript");
}

ScriptTest::~ScriptTest()
{
}

void ScriptTest::onAttach()
{
	ORC_LOG_INFO("Switching to ScriptTest.");
	m_layerContext.window.setTitle("ScriptTest");
}

void ScriptTest::onDetach()
{
}

void ScriptTest::onUpdate(float deltaTime)
{
	demo::handleLayerNavigation(m_layerContext, "Menu", "Menu");
}

void ScriptTest::onRender()
{
	m_layerContext.renderer.setClearColor(orc::Color(25, 25, 25, 255));
	m_layerContext.renderer.beginScene(m_camera);
	m_layerContext.renderer.endScene();
}

void ScriptTest::onGuiRender()
{
	demo::renderNavigationMenu(m_layerContext.gameLayerManager);
}
