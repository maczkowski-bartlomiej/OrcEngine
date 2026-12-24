#pragma once

#include <vector>

#include "TestLayer.hpp"

class CirclesTest : public TestLayer
{
public:
	CirclesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	struct GridItem
	{
		orc::Circle shape;
		orc::Text label;
	};

	std::vector<GridItem> m_items;
	orc::Circle* m_circle11 = nullptr;
};
