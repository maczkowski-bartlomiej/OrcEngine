#pragma once

#include "TestLayer.hpp"

class InputTest : public TestLayer
{
public:
	InputTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;
	void renderGui() override;

	orc::Sprite m_player;
	static constexpr float SPEED = 50.0f;
};
