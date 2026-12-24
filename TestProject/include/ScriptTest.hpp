#pragma once

#include "TestLayer.hpp"

class ScriptTest : public TestLayer
{
public:
	ScriptTest(orc::LayerContext& layerContext, std::string_view name);
};
