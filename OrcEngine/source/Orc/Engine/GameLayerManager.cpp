#include "Engine/GameLayerManager.hpp"

#include <string>
#include <utility>

#include "Core/Memory.hpp"
#include "Core/Debug.hpp"
#include "Engine/GameLayer.hpp"
#include "Core/Logger.hpp"

namespace orc {

void GameLayerManager::requestActiveLayer(std::string_view name)
{
	ORC_FATAL_CHECK(!name.empty(), "Game layer name string is empty.");
	ORC_FATAL_CHECK(m_layers.contains(name), "Requested switch to non-existing game layer '{}'.", name);

	m_requestedLayer = name;
}

void GameLayerManager::addLayer(std::string_view name, Ref<GameLayer> gameLayer)
{
	ORC_FATAL_CHECK(!name.empty(), "Game layer name string is empty.");
	ORC_FATAL_CHECK(gameLayer != nullptr, "Game layer is nullptr.");
	ORC_FATAL_CHECK(m_layers.try_emplace(std::string(name), std::move(gameLayer)).second, "Game layer '{}' is already added.", name);
}

void GameLayerManager::applyRequestedLayer()
{
	if (m_requestedLayer.empty())
	{
		return;
	}

	// Emptied before any hook runs, so a request made by a hook is kept for the next frame
	const std::string name = std::exchange(m_requestedLayer, {});

	const Ref<GameLayer>& requestedLayer = m_layers.at(name);
	if (requestedLayer == m_activeLayer)
	{
		ORC_LOG_WARNING("Requested switch to already active game layer '{}'.", name);
		return;
	}

	if (m_activeLayer)
	{
		m_activeLayer->detachScripts();
		m_activeLayer->onDetach();
	}

	m_activeLayer = requestedLayer;
	m_activeLayer->syncCameraWithWindow();
	m_activeLayer->onAttach();
	m_activeLayer->attachScripts();
}

void GameLayerManager::clear()
{
	if (m_activeLayer)
	{
		m_activeLayer->detachScripts();
		m_activeLayer->onDetach();
		m_activeLayer.reset();
	}

	// After the detach calls, because onDetach can request a layer
	m_requestedLayer.clear();
	m_layers.clear();
}

const Ref<GameLayer>& GameLayerManager::getActiveLayer() const
{
	return m_activeLayer;
}

}
