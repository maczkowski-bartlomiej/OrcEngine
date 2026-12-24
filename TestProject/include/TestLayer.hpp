#pragma once

#include <string>
#include <string_view>

#include <Orc/Orc.hpp>

#include "DemoUtilities.hpp"

// Base of every layer in LAYER_NAMES. The hooks are final so that a layer cannot forget the navigation, which would stop the tour of the Smoke Test.
class TestLayer : public orc::GameLayer
{
public:
	// The name must be in LAYER_NAMES
	TestLayer(orc::LayerContext& layerContext, std::string_view name);

	void onAttach() final;
	void onUpdate(float deltaTime) final;
	void onRender() final;
	void onGuiRender() final;

protected:
	virtual void update(float deltaTime) {}
	virtual void draw() {} // inside the open scene
	virtual void renderGui() {}

private:
	std::string m_name;
	demo::LayerNeighbours m_neighbours;
};

// Gives the manager and the layer the same name
template <typename T>
void addTestLayer(orc::LayerContext& layerContext, std::string_view name)
{
	layerContext.gameLayerManager.addLayer(name, orc::createRef<T>(layerContext, name));
}
