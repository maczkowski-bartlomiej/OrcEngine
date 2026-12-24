#pragma once

#include <string_view>

#include <Orc/Orc.hpp>

namespace demo {

// True when scripts/smoke.py started the demo.
bool isSmokeTest();

// True when scripts/demo.py started the demo: the window stays hidden and a crash opens no dialog.
bool isHiddenRun();

// Sends the messages of the C++ runtime to stderr instead of a dialog that waits for a click.
void disableCrashDialogs();

// Puts the mouse at the fixed point of the Smoke Test. Every layer calls it in every onUpdate of that run, because the poll at the end of a frame can overwrite the point with the real mouse.
void fixMousePoint(orc::Input& input);

struct LayerNeighbours
{
	std::string_view previous;
	std::string_view next;
};

// The layers before and after the name in LAYER_NAMES; wraps around at both ends. A name that is not in the list is fatal.
LayerNeighbours getLayerNeighbours(std::string_view name);

void renderNavigationMenu(orc::GameLayerManager& gameLayerManager);

void drawGrid(orc::Renderer& renderer);

orc::Text createGridLabel(const orc::Ref<orc::Font>& font, std::string_view label, const orc::Vector2f& position);

void handleLayerNavigation(orc::LayerContext& layerContext, std::string_view prevLayer, std::string_view nextLayer);

}
