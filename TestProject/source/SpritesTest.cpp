#include "SpritesTest.hpp"

namespace {

constexpr size_t ROTATING_SPRITE = 3;

}

SpritesTest::SpritesTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name), m_grid(layerContext.fontResources.getResource("arial_font"))
{
	orc::Ref<orc::Texture> zombieTexture = m_layerContext.textureResources.getResource("zombie_texture");
	orc::Ref<orc::Texture> soldierTexture = m_layerContext.textureResources.getResource("soldier_texture");

	{
		orc::Sprite sprite(soldierTexture, orc::Vector2f(100.0f, 75.0f));
		sprite.setScale(0.5f);
		m_grid.add(std::move(sprite), "Soldier Texture");
	}

	{
		orc::Sprite sprite(zombieTexture, orc::Vector2f(300.0f, 75.0f));
		sprite.setScale(0.5f);
		m_grid.add(std::move(sprite), "Zombie Texture");
	}

	{
		orc::Sprite sprite(soldierTexture, orc::Vector2f(500.0f, 75.0f));
		sprite.setScale(0.5f);
		m_grid.add(std::move(sprite), "Soldier + Rotated 45").setRotation(45.0f);
	}

	{
		orc::Sprite sprite(soldierTexture, orc::Vector2f(700.0f, 75.0f));
		sprite.setScale(0.5f);
		m_grid.add(std::move(sprite), "Soldier + Rotating");
	}

	{
		orc::Sprite sprite(soldierTexture, orc::Vector2f(100.0f, 225.0f));
		sprite.setScale(0.5f);
		sprite.setColor(orc::Color(255, 0, 0));
		m_grid.add(std::move(sprite), "Soldier + Red color");
	}

	{
		orc::Sprite sprite(zombieTexture, orc::Vector2f(300.0f, 225.0f));
		sprite.setScale(-0.5f);
		m_grid.add(std::move(sprite), "Zombie + negative 0.5 scaled");
	}
}

void SpritesTest::update(float deltaTime)
{
	m_grid.getDrawable(ROTATING_SPRITE).rotate(45.0f * deltaTime);
}

void SpritesTest::draw()
{
	m_grid.draw(m_layerContext.renderer);
}
