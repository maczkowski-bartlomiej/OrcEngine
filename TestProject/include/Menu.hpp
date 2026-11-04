#pragma once

#include <Orc/Orc.hpp>

class Menu : public orc::GameLayer
{
public:
	explicit Menu(orc::LayerContext& layerContext);
	~Menu() override;

	void onAttach() override;
	void onDetach() override;

	void onUpdate(float deltaTime) override;

	void onRender() override;
	void onGuiRender() override;

private:
	float m_smokeTestSeconds = -1.0f;
	float m_elapsedSeconds = 0.0f;
};
