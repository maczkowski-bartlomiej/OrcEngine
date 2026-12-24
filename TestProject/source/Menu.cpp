#include "Menu.hpp"

#include <cstdlib>

#include "DemoUtilities.hpp"

#include "AnimationTest.hpp"
#include "AudioTest.hpp"
#include "CameraTest.hpp"
#include "CirclesTest.hpp"
#include "InputTest.hpp"
#include "RectanglesTest.hpp"
#include "ScriptTest.hpp"
#include "SpritesTest.hpp"

Menu::Menu(orc::LayerContext& layerContext)
	: orc::GameLayer(layerContext)
{
	const char* smokeTestEnv = std::getenv("ORC_SMOKE_TEST_SECONDS");
	if (smokeTestEnv)
	{
		try
		{
			m_smokeTestSeconds = std::stof(smokeTestEnv);
		}
		catch (...)
		{
			m_smokeTestSeconds = -1.0f;
		}
	}

	if (m_smokeTestSeconds > 0.0f)
	{
		addScript("TestProject.Scripts.SmokeTestScript");
	}

	m_layerContext.gameLayerManager.addLayer("AnimationTest", orc::createRef<AnimationTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("AudioTest", orc::createRef<AudioTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("CameraTest", orc::createRef<CameraTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("CirclesTest", orc::createRef<CirclesTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("InputTest", orc::createRef<InputTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("RectanglesTest", orc::createRef<RectanglesTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("ScriptTest", orc::createRef<ScriptTest>(m_layerContext));
	m_layerContext.gameLayerManager.addLayer("SpritesTest", orc::createRef<SpritesTest>(m_layerContext));
}

Menu::~Menu()
{
}

void Menu::onAttach()
{
	ORC_LOG_INFO("Switching to Menu.");
	m_layerContext.window.setTitle("Menu");
}

void Menu::onDetach()
{
}

void Menu::onUpdate(float deltaTime)
{
	if (m_smokeTestSeconds > 0.0f)
	{
		m_elapsedSeconds += deltaTime;
		if (m_elapsedSeconds >= m_smokeTestSeconds)
		{
			m_layerContext.window.close();
			return;
		}
	}

	demo::handleLayerNavigation(m_layerContext, "InputTest", "RectanglesTest");
}

void Menu::onRender()
{
	m_layerContext.renderer.setClearColor(orc::Color(25, 25, 25, 255));
	m_layerContext.renderer.beginScene(m_camera);
	m_layerContext.renderer.endScene();
}

void Menu::onGuiRender()
{
	demo::renderNavigationMenu(m_layerContext.gameLayerManager);
}
