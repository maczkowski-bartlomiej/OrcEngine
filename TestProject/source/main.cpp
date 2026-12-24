#include <Orc/Orc.hpp>

#include "DemoUtilities.hpp"
#include "Menu.hpp"

orc::Config orc::getEngineConfig()
{
	if (demo::isHiddenRun())
	{
		demo::disableCrashDialogs();
	}

	orc::Config config;

	config.logPath = "logs/TestProject.log";
	config.shadersPath = "assets/shaders.xml";
	config.scriptAssemblyPath = "TestProject.Scripts.dll";

	config.videoSettings.title = "Test Project";
	config.videoSettings.width = 800;
	config.videoSettings.height = 600;
	config.videoSettings.vsync = true;
	config.videoSettings.visible = !demo::isHiddenRun();

	// SmokeTestScript checks this value. A hidden run without the Smoke Test keeps real time.
	if (demo::isSmokeTest())
	{
		config.fixedFrameTime = 1.0f / 60.0f;
	}

	config.audioSettings.maxChannels = 512;
	config.audioSettings.bankPaths.push_back("assets/audio/Music.bank");
	config.audioSettings.bankPaths.push_back("assets/audio/SFX.bank");

	return config;
}

void orc::onEngineStart(orc::Engine& engine)
{
	ORC_LOG_INFO("Test Project v.{}.{}.{}", 0, 0, 1);

	constexpr std::string_view MENU_NAME = "Menu";
	addTestLayer<Menu>(engine.getLayerContext(), MENU_NAME);
	engine.getLayerContext().gameLayerManager.requestActiveLayer(MENU_NAME);
}
