#pragma once

#include "TestLayer.hpp"

class CameraTest : public TestLayer
{
public:
	CameraTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void update(float deltaTime) override;
	void draw() override;
	void renderGui() override;

	orc::Sprite m_sprite1;
	orc::Sprite m_sprite2;
};
