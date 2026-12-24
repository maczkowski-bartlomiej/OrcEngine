#include "RectanglesTest.hpp"

namespace {

constexpr size_t ROTATING_RECTANGLE = 3;

}

RectanglesTest::RectanglesTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name), m_grid(layerContext.fontResources.getResource("arial_font"))
{
	orc::Ref<orc::Texture> gradientTexture = m_layerContext.textureResources.getResource("gradient_texture");

	{
		orc::Rectangle shape(orc::Vector2f(100.0f, 75.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 255));
		m_grid.add(std::move(shape), "Blue Color");
	}

	{
		orc::Rectangle shape(orc::Vector2f(300.0f, 75.0f), orc::Vector2f(75.0f, 75.0f));
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured");
	}

	{
		orc::Rectangle shape(orc::Vector2f(500.0f, 75.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured + Green Color");
	}

	{
		orc::Rectangle shape(orc::Vector2f(700.0f, 75.0f), orc::Vector2f(75.0f, 75.0f));
		shape.setTexture(gradientTexture);
		m_grid.add(std::move(shape), "Textured + Rotating");
	}

	{
		orc::Rectangle shape(orc::Vector2f(100.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 255, 90));
		shape.setBorderThickness(0.05f);
		m_grid.add(std::move(shape), "Blue Opacity + Default Border");
	}

	{
		orc::Rectangle shape(orc::Vector2f(300.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 0));
		shape.setBorderThickness(-0.2f);
		m_grid.add(std::move(shape), "Black + Negative Border");
	}

	{
		orc::Rectangle shape(orc::Vector2f(500.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 255, 255));
		shape.setTexture(gradientTexture);
		shape.setBorderThickness(0.05f);
		shape.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(shape), "Textured + Red Border");
	}

	{
		orc::Rectangle shape(orc::Vector2f(700.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		shape.setTexture(gradientTexture);
		shape.setBorderThickness(0.2f);
		shape.setBorderColor(orc::Color(0, 0, 255));
		m_grid.add(std::move(shape), "Green + Textured + Blue Border");
	}

	{
		orc::Rectangle shape(orc::Vector2f(100.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		shape.setBorderThickness(20.0f);
		shape.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(shape), "Green + Red Border Max");
	}

	{
		orc::Rectangle shape(orc::Vector2f(300.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 0, 255));
		shape.setBorderThickness(0.05f);
		m_grid.add(std::move(shape), "Pink + Border + 45 degrees").setRotation(45.0f);
	}

	{
		orc::Rectangle shape(orc::Vector2f(500.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 255, 0));
		shape.setBorderThickness(0.05f);
		shape.setScale(orc::Vector2f(0.5f, 0.5f));
		m_grid.add(std::move(shape), "Yellow + Border + 0.5 scale");
	}

	{
		orc::Rectangle shape(orc::Vector2f(700.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 0, 0));
		shape.setScale(orc::Vector2f(-0.5f, -0.5f));
		m_grid.add(std::move(shape), "Red + 0.5 Negative Scaled");
	}
}

void RectanglesTest::update(float deltaTime)
{
	m_grid.getDrawable(ROTATING_RECTANGLE).rotate(65.0f * deltaTime);
}

void RectanglesTest::draw()
{
	m_grid.draw(m_layerContext.renderer);
}
