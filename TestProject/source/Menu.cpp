#include "Menu.hpp"

#include "DemoUtilities.hpp"

#include "AnimationTest.hpp"
#include "AudioTest.hpp"
#include "CameraTest.hpp"
#include "CirclesTest.hpp"
#include "InputTest.hpp"
#include "LayerSwitchCheck.hpp"
#include "RectanglesTest.hpp"
#include "ScriptTest.hpp"
#include "SpritesTest.hpp"

Menu::Menu(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name)
{
	if (demo::isSmokeTest())
	{
		addScript("TestProject.Scripts.SmokeTestScript");

		for (std::string_view checkName : LayerSwitchCheck::NAMES)
		{
			m_layerContext.gameLayerManager.addLayer(checkName, orc::createRef<LayerSwitchCheck>(m_layerContext, checkName));
		}
	}

	addTestLayer<AnimationTest>(m_layerContext, "AnimationTest");
	addTestLayer<AudioTest>(m_layerContext, "AudioTest");
	addTestLayer<CameraTest>(m_layerContext, "CameraTest");
	addTestLayer<CirclesTest>(m_layerContext, "CirclesTest");
	addTestLayer<InputTest>(m_layerContext, "InputTest");
	addTestLayer<RectanglesTest>(m_layerContext, "RectanglesTest");
	addTestLayer<ScriptTest>(m_layerContext, "ScriptTest");
	addTestLayer<SpritesTest>(m_layerContext, "SpritesTest");
}
