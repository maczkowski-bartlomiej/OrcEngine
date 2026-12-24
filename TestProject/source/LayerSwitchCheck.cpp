#include "LayerSwitchCheck.hpp"

#include "DemoUtilities.hpp"

#include <cstddef>
#include <iterator>

namespace {

constexpr std::string_view A = LayerSwitchCheck::NAMES[0];
constexpr std::string_view B = LayerSwitchCheck::NAMES[1];
constexpr std::string_view C = LayerSwitchCheck::NAMES[2];

struct Step
{
	std::string_view layer;
	std::string_view hook;
	std::string_view requestedLayer = {};
	bool closesWindow = false;
};

// Every call the three layers get, in order, and what the layer does in that call
constexpr Step STEPS[] = {
	{.layer = A, .hook = "onAttach"},

	// Two requests in one frame, the last wins (steps 2-6)
	{.layer = A, .hook = "onUpdate", .requestedLayer = B},
	{.layer = A, .hook = "onRender"},
	{.layer = A, .hook = "onGuiRender", .requestedLayer = C},
	{.layer = A, .hook = "onDetach"},
	{.layer = C, .hook = "onAttach"},

	// Back to the active layer in one frame (steps 7-10)
	{.layer = C, .hook = "onUpdate", .requestedLayer = B},
	{.layer = C, .hook = "onRender"},
	{.layer = C, .hook = "onGuiRender", .requestedLayer = C},
	{.layer = C, .hook = "onUpdate", .requestedLayer = B},
	{.layer = C, .hook = "onRender"},
	{.layer = C, .hook = "onGuiRender"},

	// A request in onAttach (steps 13-19)
	{.layer = C, .hook = "onDetach"},
	{.layer = B, .hook = "onAttach", .requestedLayer = C},
	{.layer = B, .hook = "onUpdate"},
	{.layer = B, .hook = "onRender"},
	{.layer = B, .hook = "onGuiRender"},

	// A layer requests itself in its own onDetach (steps 18-24)
	{.layer = B, .hook = "onDetach", .requestedLayer = B},
	{.layer = C, .hook = "onAttach"},
	{.layer = C, .hook = "onUpdate"},
	{.layer = C, .hook = "onRender"},
	{.layer = C, .hook = "onGuiRender"},
	{.layer = C, .hook = "onDetach"},
	{.layer = B, .hook = "onAttach"},

	// A request in the frame in which the window closes (steps 25-29)
	{.layer = B, .hook = "onUpdate", .requestedLayer = A},
	{.layer = B, .hook = "onRender"},
	{.layer = B, .hook = "onGuiRender", .closesWindow = true},
	{.layer = B, .hook = "onEvent"},
	{.layer = B, .hook = "onDetach"},
};

// Shared by the three layers
size_t nextStep = 0;

}

LayerSwitchCheck::LayerSwitchCheck(orc::LayerContext& layerContext, std::string_view name)
	: orc::GameLayer(layerContext)
	, m_name(name)
{
}

LayerSwitchCheck::~LayerSwitchCheck()
{
}

void LayerSwitchCheck::onAttach()
{
	record("onAttach");
}

void LayerSwitchCheck::onDetach()
{
	record("onDetach");
}

void LayerSwitchCheck::onUpdate(float deltaTime)
{
	demo::fixMousePoint(m_layerContext.input);
	record("onUpdate");
}

void LayerSwitchCheck::onEvent(orc::Event event)
{
	// A resize can come at any time, so it is not a step
	if (event == orc::Event::WindowClosed)
	{
		record("onEvent");
	}
}

void LayerSwitchCheck::onRender()
{
	record("onRender");
}

void LayerSwitchCheck::onGuiRender()
{
	record("onGuiRender");
}

void LayerSwitchCheck::record(std::string_view hook)
{
	const size_t number = nextStep + 1;
	ORC_FATAL_CHECK(nextStep < std::size(STEPS), "Layer switch step {}: got {} {}, expected no more calls.", number, m_name, hook);

	const Step& step = STEPS[nextStep];
	ORC_FATAL_CHECK(step.layer == m_name && step.hook == hook, "Layer switch step {}: got {} {}, expected {} {}.", number, m_name, hook, step.layer, step.hook);

	// Before the actions, because close calls onEvent at once
	++nextStep;

	if (!step.requestedLayer.empty())
	{
		m_layerContext.gameLayerManager.requestActiveLayer(step.requestedLayer);
	}

	if (step.closesWindow)
	{
		m_layerContext.window.close();
	}

	if (number == std::size(STEPS))
	{
		ORC_LOG_INFO("Smoke test: layer switches in order");
	}
}
