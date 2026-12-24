#pragma once

#include "LabeledGrid.hpp"
#include "TestLayer.hpp"

class SpritesTest : public TestLayer
{
public:
	SpritesTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;

	demo::LabeledGrid<orc::Sprite> m_grid;
};
