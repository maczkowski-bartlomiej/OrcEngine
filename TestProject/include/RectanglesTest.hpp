#pragma once

#include "LabeledGrid.hpp"
#include "TestLayer.hpp"

class RectanglesTest : public TestLayer
{
public:
	RectanglesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	demo::LabeledGrid<orc::Rectangle> m_grid;
};
