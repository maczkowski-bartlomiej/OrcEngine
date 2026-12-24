#pragma once

#include <string>
#include <string_view>

#include <Orc/Orc.hpp>

// Checks the order of layer switches. It runs only in the Smoke Test and is registered three times, as LayerSwitchA, LayerSwitchB and LayerSwitchC.
class LayerSwitchCheck : public orc::GameLayer
{
public:
	LayerSwitchCheck(orc::LayerContext& layerContext, std::string_view name);
	~LayerSwitchCheck() override;

	void onAttach() override;
	void onDetach() override;

	void onUpdate(float deltaTime) override;
	void onEvent(orc::Event event) override;

	void onRender() override;
	void onGuiRender() override;

private:
	// Compares the call with the next step of the table and does the actions of that step
	void record(std::string_view hook);

	std::string m_name;
};
