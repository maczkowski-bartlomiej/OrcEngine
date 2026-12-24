#pragma once

#include <string>
#include <string_view>
#include <unordered_map>

#include "Core/Memory.hpp"
#include "Engine/GameLayer.hpp"
#include "Core/StringViewHash.hpp"

namespace orc {

class GameLayerManager
{
public:
	// The switch happens at the start of the next frame; until then getActiveLayer returns the old layer.
	void requestActiveLayer(std::string_view name);
	void addLayer(std::string_view name, Ref<GameLayer> gameLayer);

	const Ref<GameLayer>& getActiveLayer() const;

private:
	friend class Engine;

	void applyRequestedLayer();
	void clear();

	Ref<GameLayer> m_activeLayer;
	std::string m_requestedLayer; // Empty: nothing is requested
	std::unordered_map<std::string, Ref<GameLayer>, StringViewHash, std::equal_to<>> m_layers;
};

}
