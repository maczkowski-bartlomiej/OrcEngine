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

void renderNavigationMenu(orc::GameLayerManager& gameLayerManager);

void drawGrid(orc::Renderer& renderer);

orc::Text createShowcaseLabel(const orc::Ref<orc::Font>& font, std::string_view label, const orc::Vector2f& position);

void handleLayerNavigation(orc::LayerContext& layerContext, std::string_view prevLayer, std::string_view nextLayer);

}
