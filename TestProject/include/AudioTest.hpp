#pragma once

#include <map>

#include "TestLayer.hpp"

class AudioTest : public TestLayer
{
public:
	AudioTest(orc::LayerContext& layerContext, std::string_view name);

private:
	void renderGui() override;

	enum class Buses
	{
		Master,
		Music,
		Sfx
	};

	std::map<Buses, orc::UniquePtr<orc::Bus>> m_buses;
};
