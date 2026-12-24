#include "Engine/Engine.hpp"

#include <filesystem>
#include <functional>
#include <string_view>
#include <thread>

#include "Audio/Audio.hpp"
#include "Core/Core.hpp"
#include "Core/Clock.hpp"
#include "Engine/Config.hpp"
#include "Core/Debug.hpp"
#include "Engine/GameLayer.hpp"
#include "Engine/GameLayerManager.hpp"
#include "Core/Logger.hpp"
#include "Core/Platform.hpp"
#include "Engine/ResourceHolder.hpp"
#include "Events/Event.hpp"
#include "Graphics/PictureCapture.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/Window.hpp"
#include "Input/Input.hpp"

namespace orc {

Engine::Engine(const Config& config)
	: m_fixedFrameTime(config.fixedFrameTime)
{
	Logger::init(config.logPath);

	ORC_LOG_INFO("Starting Orc Engine v.{}.{}.{}", version::MAJOR_VERSION, version::MINOR_VERSION, version::PATCH_VERSION);

#if defined(ORC_DEBUG)
	constexpr std::string_view BUILD_CONFIG = "Debug";
#else
	constexpr std::string_view BUILD_CONFIG = "Release";
#endif

#if defined(ORC_PLATFORM_WINDOWS)
	constexpr std::string_view PLATFORM_NAME = "Windows (x64)";
#else
	constexpr std::string_view PLATFORM_NAME = "Linux (x64)";
#endif

	ORC_LOG_INFO("Platform:\n\tOS: {}\n\tBuild Configuration: {}\n\tHardware Threads: {}\n\tWorking Directory: {}", PLATFORM_NAME, BUILD_CONFIG, std::thread::hardware_concurrency(), std::filesystem::current_path().string());

	m_scripting = createUniquePtr<Scripting>(config.scriptAssemblyPath);

	m_gameLayerManager = createUniquePtr<GameLayerManager>();

	m_input = createUniquePtr<Input>();

	m_window = createUniquePtr<Window>(config.videoSettings, *m_input);
	m_window->setEventCallback(std::bind(&Engine::onEvent, this, std::placeholders::_1));

	m_renderer = createUniquePtr<Renderer>();
	m_renderer->setViewport(m_window->getFramebufferWidth(), m_window->getFramebufferHeight());

	m_pictureCapture = createUniquePtr<PictureCapture>();

	m_gui = createUniquePtr<Gui>(*m_window);

	m_audio = createUniquePtr<Audio>(config.audioSettings);

	m_fontResources.loadResources(config.fontsPath);
	if (!config.shadersPath.empty())
	{
		m_shaderResources.loadResources(config.shadersPath);
	}
	m_textureResources.loadResources(config.texturesPath);
	m_animationResources.loadResources(config.animationsPath);

	m_layerContext = createUniquePtr<LayerContext>(LayerContext{
		.window = *m_window,
		.renderer = *m_renderer,
		.pictureCapture = *m_pictureCapture,
		.audio = *m_audio,
		.gameLayerManager = *m_gameLayerManager,
		.fontResources = m_fontResources,
		.shaderResources = m_shaderResources,
		.textureResources = m_textureResources,
		.animationResources = m_animationResources,
		.input = *m_input,
		.scripting = *m_scripting});
}

Engine::~Engine()
{
	ORC_LOG_INFO("Shutting down Orc Engine.");

	m_gameLayerManager->clear();

	m_layerContext.reset();

	m_scripting->verifyShutdown();

	m_animationResources.clear();
	m_textureResources.clear();
	m_shaderResources.clear();
	m_fontResources.clear();

	m_audio.reset();
	m_gui.reset();
	m_pictureCapture.reset();
	m_renderer.reset();
	m_window.reset();
	m_input.reset();
	m_gameLayerManager.reset();

	m_scripting.reset();

	Logger::deinit();
}

void Engine::run()
{
	Clock clock;

	m_running = true;
	while (m_running)
	{
		// Before the clock, so the time of onAttach counts into the first onUpdate of the new layer
		m_gameLayerManager->applyRequestedLayer();

		float elapsed = m_fixedFrameTime.value_or(clock.restart());

		m_renderer->clear();

		const Ref<GameLayer>& gameLayer = m_gameLayerManager->getActiveLayer();
		if (gameLayer)
		{
			gameLayer->onUpdate(elapsed);
			gameLayer->updateScripts(elapsed);

			m_pictureCapture->begin(m_window->getFramebufferSize());
			gameLayer->onRender();
			gameLayer->renderScripts();
			m_pictureCapture->end();

			m_gui->begin();
			gameLayer->onGuiRender();
			m_gui->end();
		}

		m_audio->update();
		m_window->display();
	}
}

LayerContext& Engine::getLayerContext()
{
	return *m_layerContext;
}

void Engine::onEvent(Event event)
{
	if (event == Event::WindowResized)
	{
		m_renderer->setViewport(m_window->getFramebufferWidth(), m_window->getFramebufferHeight());
	}

	const Ref<GameLayer>& gameLayer = m_gameLayerManager->getActiveLayer();
	if (gameLayer)
	{
		if (event == Event::WindowResized)
		{
			gameLayer->syncCameraWithWindow();
		}
		gameLayer->onEvent(event);
	}

	if (event == Event::WindowClosed)
	{
		m_running = false;
	}
}

}
