#include "RectanglesTest.hpp"

namespace {

constexpr size_t ROTATING_RECTANGLE = 3;

}

RectanglesTest::RectanglesTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name), m_grid(layerContext.fontResources.getResource("arial_font"))
{
	orc::Ref<orc::Texture> gradientTexture = m_layerContext.textureResources.getResource("gradient_texture");

	{
		orc::Rectangle rectangle(orc::Vector2f(100.0f, 75.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 255));
		m_grid.add(std::move(rectangle), "Blue Color");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(300.0f, 75.0f), orc::Vector2f(75.0f, 75.0f));
		rectangle.setTexture(gradientTexture);
		m_grid.add(std::move(rectangle), "Textured");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(500.0f, 75.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		rectangle.setTexture(gradientTexture);
		m_grid.add(std::move(rectangle), "Textured + Green Color");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(700.0f, 75.0f), orc::Vector2f(75.0f, 75.0f));
		rectangle.setTexture(gradientTexture);
		m_grid.add(std::move(rectangle), "Textured + Rotating");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(100.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 255, 90));
		rectangle.setBorderThickness(0.05f);
		m_grid.add(std::move(rectangle), "Blue Opacity + Default Border");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(300.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 0, 0));
		rectangle.setBorderThickness(-0.2f);
		m_grid.add(std::move(rectangle), "Black + Negative Border");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(500.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 255, 255));
		rectangle.setTexture(gradientTexture);
		rectangle.setBorderThickness(0.05f);
		rectangle.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(rectangle), "Textured + Red Border");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(700.0f, 225.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		rectangle.setTexture(gradientTexture);
		rectangle.setBorderThickness(0.2f);
		rectangle.setBorderColor(orc::Color(0, 0, 255));
		m_grid.add(std::move(rectangle), "Green + Textured + Blue Border");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(100.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(0, 255, 0));
		rectangle.setBorderThickness(20.0f);
		rectangle.setBorderColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(rectangle), "Green + Red Border Max");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(300.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 0, 255));
		rectangle.setBorderThickness(0.05f);
		m_grid.add(std::move(rectangle), "Pink + Border + 45 degrees").setRotation(45.0f);
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(500.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 255, 0));
		rectangle.setBorderThickness(0.05f);
		rectangle.setScale(orc::Vector2f(0.5f, 0.5f));
		m_grid.add(std::move(rectangle), "Yellow + Border + 0.5 scale");
	}

	{
		orc::Rectangle rectangle(orc::Vector2f(700.0f, 375.0f), orc::Vector2f(75.0f, 75.0f), orc::Color(255, 0, 0));
		rectangle.setScale(orc::Vector2f(-0.5f, -0.5f));
		m_grid.add(std::move(rectangle), "Red + 0.5 Negative Scaled");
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
