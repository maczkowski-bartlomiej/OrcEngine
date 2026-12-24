#pragma once

#include "LabeledGrid.hpp"
#include "TestLayer.hpp"

class CirclesTest : public TestLayer
{
public:
	CirclesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	demo::LabeledGrid<orc::Circle> m_grid;
};
