#include "DemoUtilities.hpp"

#include "LayerSwitchCheck.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <filesystem>
#include <string>

#ifdef _MSC_VER
#include <crtdbg.h>
#endif

#include <imgui.h>

namespace demo {

namespace {

// The only order of the layers: navigation menu, Left/Right and the tour of the Smoke Test.
// Menu must not be the first: the Smoke Test starts on Menu and first requests the first name. A request for the active layer does nothing, so that visit would be twice as long and SmokeTestScript would fail.
constexpr std::array<const char*, 9> LAYER_NAMES = {"AnimationTest", "AudioTest", "CameraTest", "CirclesTest", "InputTest", "Menu", "RectanglesTest", "SpritesTest", "ScriptTest"};

// The layers whose picture the Smoke Test saves; scripts/pictures.py has the same list.
// The others are missing because a picture has no ImGui: AnimationTest and AudioTest draw nothing without it, and Menu is only navigation.
constexpr std::array<std::string_view, 6> PICTURE_LAYERS = {"CameraTest", "CirclesTest", "InputTest", "RectanglesTest", "SpritesTest", "ScriptTest"};

// Opens every layer in turn, twice, and then requests the first layer of LayerSwitchCheck. Leaks often show only on the second visit.
// LayerSwitchCheck closes the window at the end of its steps.
void advanceSmokeTest(orc::LayerContext& layerContext)
{
	// Every frame, because the poll at the end of a frame can overwrite it with the real mouse. SmokeTestScript checks this point.
	layerContext.input.setMousePosition(600.0f, 100.0f);

	constexpr size_t FRAMES_PER_LAYER = 5;
	constexpr size_t ROUNDS = 2;

	static size_t frame = 0;
	if (++frame % FRAMES_PER_LAYER != 0)
	{
		return;
	}

	const size_t visit = frame / FRAMES_PER_LAYER - 1;

	// visit is the layer requested next, so number visit - 1 of the tour is drawn for the last time in this frame
	if (visit > (ROUNDS - 1) * LAYER_NAMES.size())
	{
		const std::string_view layer = LAYER_NAMES[(visit - 1) % LAYER_NAMES.size()];
		if (std::find(PICTURE_LAYERS.begin(), PICTURE_LAYERS.end(), layer) != PICTURE_LAYERS.end())
		{
			layerContext.pictureCapture.request([layer](const orc::Picture& picture) {
				const orc::FilePath folder = "pictures";
				std::filesystem::create_directories(folder);
				picture.saveToFile(folder / (std::string(layer) + ".png"));
				ORC_LOG_INFO("Smoke test: saved the picture of {} in frame {}", layer, frame);
			});
		}
	}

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
	// std::getenv is standard C++ and safe here: the demo only reads the variable and never changes it.
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)
#endif
	return std::getenv(name) != nullptr;
#ifdef _MSC_VER
#pragma warning(pop)
#endif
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

LayerNeighbours getLayerNeighbours(std::string_view name)
{
	const auto it = std::find(LAYER_NAMES.begin(), LAYER_NAMES.end(), name);
	ORC_FATAL_CHECK(it != LAYER_NAMES.end(), "Layer {} is missing from LAYER_NAMES.", name);

	const size_t index = static_cast<size_t>(it - LAYER_NAMES.begin());
	const size_t count = LAYER_NAMES.size();
	return LayerNeighbours{.previous = LAYER_NAMES[(index + count - 1) % count], .next = LAYER_NAMES[(index + 1) % count]};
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

orc::Text createGridLabel(const orc::Ref<orc::Font>& font, std::string_view label, const orc::Vector2f& position)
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
