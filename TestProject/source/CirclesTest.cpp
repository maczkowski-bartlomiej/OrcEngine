#include "CirclesTest.hpp"

namespace {

constexpr size_t ROTATING_CIRCLE = 10;

}

CirclesTest::CirclesTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name), m_grid(layerContext.fontResources.getResource("arial_font"))
{
	orc::Ref<orc::Texture> gradientTexture = m_layerContext.textureResources.getResource("gradient_texture");

	{
		orc::Circle shape(orc::Vector2f(100.0f, 75.0f), 35.0f, orc::Color(0, 0, 255));
		m_grid.add(std::move(shape), "Blue Color");
	}

	{
		orc::Circle shape(orc::Vector2f(300.0f, 75.0f), 35.0f);
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured");
	}

	{
		orc::Circle shape(orc::Vector2f(500.0f, 75.0f), 35.0f, orc::Color(0, 255, 0));
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured + Green Color");
	}

	{
		orc::Circle shape(orc::Vector2f(700.0f, 75.0f), -35.0f, orc::Color(255, 255, 255));
		m_grid.add(std::move(shape), "White + Negative Radius");
	}

	{
		orc::Circle shape(orc::Vector2f(100.0f, 225.0f), 35.0f, orc::Color(255, 255, 255, 255));
		shape.setInnerRadius(0.3f);
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured + Inner Radius");
	}

	{
		orc::Circle shape(orc::Vector2f(300.0f, 225.0f), 35.0f, orc::Color(255, 0, 0));
		shape.setInnerRadius(2.0f);
		m_grid.add(std::move(shape), "Red + Inner Radius Max");
	}

	{
		orc::Circle shape(orc::Vector2f(500.0f, 225.0f), 35.0f, orc::Color(255, 0, 0));
		shape.setInnerRadius(-0.2f);
		m_grid.add(std::move(shape), "Red + Negative Inner Radius");
	}

	{
		orc::Circle shape(orc::Vector2f(700.0f, 225.0f), 35.0f, orc::Color(0, 255, 0));
		shape.setTexture(gradientTexture);
		shape.setBorderThickness(0.2f);
		shape.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(shape), "Green + Textured + Red Border");
	}

	{
		orc::Circle shape(orc::Vector2f(100.0f, 375.0f), 35.0f, orc::Color(0, 255, 0));
		shape.setBorderThickness(20.0f);
		shape.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(shape), "Green + Max Red border");
	}

	{
		orc::Circle shape(orc::Vector2f(300.0f, 375.0f), 35.0f, orc::Color(0, 255, 0));
		shape.setBorderThickness(-0.2f);
		shape.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(shape), "Green + Negative Red border");
	}

	{
		orc::Circle shape(orc::Vector2f(500.0f, 375.0f), 35.0f, orc::Color(255, 255, 255));
		shape.setBorderThickness(0.05f);
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured + Border + Rotating");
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
