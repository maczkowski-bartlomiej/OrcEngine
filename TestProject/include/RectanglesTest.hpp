#pragma once

#include <vector>

#include "TestLayer.hpp"

class RectanglesTest : public TestLayer
{
public:
	RectanglesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	struct GridItem
	{
		orc::Rectangle shape;
		orc::Text label;
	};

	std::vector<GridItem> m_items;
	orc::Rectangle* m_rectangle4 = nullptr;
};
