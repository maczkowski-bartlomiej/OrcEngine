#include "CirclesTest.hpp"

namespace {

constexpr size_t ROTATING_CIRCLE = 10;

}

CirclesTest::CirclesTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name), m_grid(layerContext.fontResources.getResource("arial_font"))
{
	orc::Ref<orc::Texture> gradientTexture = m_layerContext.textureResources.getResource("gradient_texture");

	{
		orc::Circle circle(orc::Vector2f(100.0f, 75.0f), 35.0f, orc::Color(0, 0, 255));
		m_grid.add(std::move(circle), "Blue Color");
	}

	{
		orc::Circle circle(orc::Vector2f(300.0f, 75.0f), 35.0f);
		circle.setTexture(gradientTexture);
		m_grid.add(std::move(circle), "Textured");
	}

	{
		orc::Circle circle(orc::Vector2f(500.0f, 75.0f), 35.0f, orc::Color(0, 255, 0));
		circle.setTexture(gradientTexture);
		m_grid.add(std::move(circle), "Textured + Green Color");
	}

	{
		orc::Circle circle(orc::Vector2f(700.0f, 75.0f), -35.0f, orc::Color(255, 255, 255));
		m_grid.add(std::move(circle), "White + Negative Radius");
	}

	{
		orc::Circle circle(orc::Vector2f(100.0f, 225.0f), 35.0f, orc::Color(255, 255, 255, 255));
		circle.setInnerRadius(0.3f);
		circle.setTexture(gradientTexture);
		m_grid.add(std::move(circle), "Textured + Inner Radius");
	}

	{
		orc::Circle circle(orc::Vector2f(300.0f, 225.0f), 35.0f, orc::Color(255, 0, 0));
		circle.setInnerRadius(2.0f);
		m_grid.add(std::move(circle), "Red + Inner Radius Max");
	}

	{
		orc::Circle circle(orc::Vector2f(500.0f, 225.0f), 35.0f, orc::Color(255, 0, 0));
		circle.setInnerRadius(-0.2f);
		m_grid.add(std::move(circle), "Red + Negative Inner Radius");
	}

	{
		orc::Circle circle(orc::Vector2f(700.0f, 225.0f), 35.0f, orc::Color(0, 255, 0));
		circle.setTexture(gradientTexture);
		circle.setBorderThickness(0.2f);
		circle.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(circle), "Green + Textured + Red Border");
	}

	{
		orc::Circle circle(orc::Vector2f(100.0f, 375.0f), 35.0f, orc::Color(0, 255, 0));
		circle.setBorderThickness(20.0f);
		circle.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(circle), "Green + Max Red border");
	}

	{
		orc::Circle circle(orc::Vector2f(300.0f, 375.0f), 35.0f, orc::Color(0, 255, 0));
		circle.setBorderThickness(-0.2f);
		circle.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(circle), "Green + Negative Red border");
	}

	{
		orc::Circle circle(orc::Vector2f(500.0f, 375.0f), 35.0f, orc::Color(255, 255, 255));
		circle.setBorderThickness(0.05f);
		circle.setTexture(gradientTexture);
		m_grid.add(std::move(circle), "Textured + Border + Rotating");
	}
}

void CirclesTest::update(float deltaTime)
{
	m_grid.getDrawable(ROTATING_CIRCLE).rotate(45.0f * deltaTime);
}

void CirclesTest::draw()
{
	m_grid.draw(m_layerContext.renderer);
}
