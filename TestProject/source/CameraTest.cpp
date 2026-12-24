#include "CameraTest.hpp"

#include <cmath>
#include <numbers>

namespace {

constexpr float CAMERA_MOVE_SPEED = 250.0f; // pixels per second
constexpr float CAMERA_ROTATION_SPEED = std::numbers::pi_v<float> / 4.0f; // radians per second

}

CameraTest::CameraTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name)
{
	orc::Ref<orc::Texture> zombieTexture = m_layerContext.textureResources.getResource("zombie_texture");
	m_sprite1 = orc::Sprite(zombieTexture, orc::Vector2f(400.0f, 300.0f));
	m_sprite1.setOrigin(m_sprite1.getGlobalRect().getSize() / 2.0f);

	m_sprite2 = orc::Sprite(zombieTexture, orc::Vector2f(700.0f, 500.0f));
	m_sprite2.setOrigin(m_sprite2.getGlobalRect().getSize() / 2.0f);
}

void CameraTest::update(float deltaTime)
{
	const float scrollY = m_layerContext.input.getMouseScrollDelta().y;
	// A scroll step is a single event: with deltaTime the zoom would depend on the frame rate
	m_camera.zoom(std::pow(1.1f, scrollY));

	const float moveStep = CAMERA_MOVE_SPEED * deltaTime;
	const float rotationStep = CAMERA_ROTATION_SPEED * deltaTime;

	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::Q))
	{
		m_camera.rotate(rotationStep);
	}
	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::E))
	{
		m_camera.rotate(-rotationStep);
	}
	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::W))
	{
		m_camera.move(0.0f, -moveStep);
	}
	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::S))
	{
		m_camera.move(0.0f, moveStep);
	}
	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::A))
	{
		m_camera.move(-moveStep, 0.0f);
	}
	if (m_layerContext.input.isKeyPressed(orc::Keyboard::Key::D))
	{
		m_camera.move(moveStep, 0.0f);
	}
}

void CameraTest::draw()
{
	m_layerContext.renderer.draw(m_sprite1);
	m_layerContext.renderer.draw(m_sprite2);
}

void CameraTest::renderGui()
{
	ImGui::Begin("Camera control help");
	{
		ImGui::Text("Q - rotate counterclockwise");
		ImGui::Text("E - rotate clockwise");
		ImGui::Text("W - move up");
		ImGui::Text("S - move down");
		ImGui::Text("A - move left");
		ImGui::Text("D - move right");
		ImGui::Text("Scroll - zoom in/zoom out");
	}
	ImGui::End();

	ImGui::Begin("Camera info");
	{
		orc::Vector2f position = m_camera.getPosition();
		float rotation = m_camera.getRotation();
		float zoom = m_camera.getZoom();

		ImGui::Text("x = %f", position.x);
		ImGui::Text("y = %f", position.y);
		ImGui::Text("zoom = %f", zoom);
		ImGui::Text("rotation = %f", rotation);
	}
	ImGui::End();
}
