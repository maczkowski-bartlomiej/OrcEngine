#pragma once

#include "TestLayer.hpp"

class Menu : public TestLayer
{
public:
	Menu(orc::LayerContext& layerContext, std::string_view name);
};
