#include "ScriptTest.hpp"

ScriptTest::ScriptTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name)
{
	addScript("TestProject.Scripts.ScriptTestScript");
}
