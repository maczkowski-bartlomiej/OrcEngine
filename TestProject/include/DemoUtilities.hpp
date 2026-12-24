#pragma once

#include <string_view>

#include <Orc/Orc.hpp>

namespace demo {

// True when scripts/smoke.py started the demo.
bool isSmokeTest();

struct LayerNeighbours
{
	std::string_view previous;
	std::string_view next;
};

// The layers before and after the name in LAYER_NAMES; wraps around at both ends. A name that is not in the list is fatal.
LayerNeighbours getLayerNeighbours(std::string_view name);

void renderNavigationMenu(orc::GameLayerManager& gameLayerManager);

void drawGrid(orc::Renderer& renderer);

orc::Text createShowcaseLabel(const orc::Ref<orc::Font>& font, std::string_view label, const orc::Vector2f& position);

void handleLayerNavigation(orc::LayerContext& layerContext, std::string_view prevLayer, std::string_view nextLayer);

}
