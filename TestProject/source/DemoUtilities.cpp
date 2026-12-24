#include "DemoUtilities.hpp"

#include "LayerSwitchCheck.hpp"

#include <array>
#include <cstdlib>

#ifdef _MSC_VER
#include <crtdbg.h>
#endif

#include <imgui.h>

namespace demo {

namespace {

constexpr std::array<const char*, 9> LAYER_NAMES = {"AnimationTest", "AudioTest", "CameraTest", "CirclesTest", "Menu", "InputTest", "RectanglesTest", "SpritesTest", "ScriptTest"};

// Opens every layer in turn, twice, and then requests the first layer of LayerSwitchCheck. Leaks often show only on the second visit.
// LayerSwitchCheck closes the window at the end of its steps.
void advanceSmokeTest(orc::LayerContext& layerContext)
{
	constexpr size_t FRAMES_PER_LAYER = 5;
	constexpr size_t ROUNDS = 2;

	static size_t frame = 0;
	if (++frame % FRAMES_PER_LAYER != 0)
	{
		return;
	}

	const size_t visit = frame / FRAMES_PER_LAYER - 1;
	if (visit < ROUNDS * LAYER_NAMES.size())
	{
		layerContext.gameLayerManager.requestActiveLayer(LAYER_NAMES[visit % LAYER_NAMES.size()]);
	}
	else
	{
		ORC_LOG_INFO("Smoke test: every layer opened {} times", ROUNDS);
		layerContext.gameLayerManager.requestActiveLayer(LayerSwitchCheck::NAMES.front());
	}
}

bool isVariableSet(const char* name)
{
	return std::getenv(name) != nullptr;
}

}

bool isSmokeTest()
{
	return isVariableSet("ORC_SMOKE_TEST");
}

bool isHiddenRun()
{
	return isVariableSet("ORC_HIDDEN_RUN");
}

void disableCrashDialogs()
{
#ifdef _MSC_VER
	_set_abort_behavior(0, _WRITE_ABORT_MSG);
	_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif
}

void renderNavigationMenu(orc::GameLayerManager& gameLayerManager)
{
	ImGui::Begin("Navigation Menu");
	{
		for (const char* name : LAYER_NAMES)
		{
			if (ImGui::Button(name, {200, 50}))
			{
				gameLayerManager.requestActiveLayer(name);
			}
		}
	}
	ImGui::End();
}

void drawGrid(orc::Renderer& renderer)
{
	renderer.drawLine(orc::Vector2f(200.0f, 0.0f), orc::Vector2f(200.0f, 600.0f), orc::Color(255));
	renderer.drawLine(orc::Vector2f(400.0f, 0.0f), orc::Vector2f(400.0f, 600.0f), orc::Color(255));
	renderer.drawLine(orc::Vector2f(600.0f, 0.0f), orc::Vector2f(600.0f, 600.0f), orc::Color(255));

	renderer.drawLine(orc::Vector2f(0.0f, 150.0f), orc::Vector2f(800.0f, 150.0f), orc::Color(255));
	renderer.drawLine(orc::Vector2f(0.0f, 300.0f), orc::Vector2f(800.0f, 300.0f), orc::Color(255));
	renderer.drawLine(orc::Vector2f(0.0f, 450.0f), orc::Vector2f(800.0f, 450.0f), orc::Color(255));
}

orc::Text createShowcaseLabel(const orc::Ref<orc::Font>& font, std::string_view label, const orc::Vector2f& position)
{
	orc::Text text(font, label);
	text.setScale(0.25f, 0.25f);
	text.setOrigin(text.getGlobalRect().getSize().x / 2.0f, 0.0f);
	text.setPosition(position);
	return text;
}

void handleLayerNavigation(orc::LayerContext& layerContext, std::string_view prevLayer, std::string_view nextLayer)
{
	if (isSmokeTest())
	{
		advanceSmokeTest(layerContext);
	}
	else if (layerContext.input.wasKeyJustPressed(orc::Keyboard::Key::Left))
	{
		layerContext.gameLayerManager.requestActiveLayer(prevLayer);
	}
	else if (layerContext.input.wasKeyJustPressed(orc::Keyboard::Key::Right))
	{
		layerContext.gameLayerManager.requestActiveLayer(nextLayer);
	}
}

}
