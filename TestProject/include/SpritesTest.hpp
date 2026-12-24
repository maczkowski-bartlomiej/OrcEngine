#pragma once

#include <vector>

#include "TestLayer.hpp"

class SpritesTest : public TestLayer
{
public:
	SpritesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	struct GridItem
	{
		orc::Sprite shape;
		orc::Text label;
	};

	std::vector<GridItem> m_items;
	orc::Sprite* m_sprite4 = nullptr;
};
