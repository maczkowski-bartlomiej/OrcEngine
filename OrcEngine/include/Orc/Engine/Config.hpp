#pragma once

#include <optional>

#include "Audio/Audio.hpp"
#include "Core/Types.hpp"
#include "Graphics/Window.hpp"

namespace orc {

struct Config
{
	FilePath logPath = "log.txt";

	FilePath fontsPath = "assets/fonts.xml";
	// The Manifest of the game's own shaders. Empty means none.
	FilePath shadersPath;
	FilePath texturesPath = "assets/textures.xml";
	FilePath animationsPath = "assets/animations.xml";
	FilePath scriptAssemblyPath;

	// Seconds that every frame counts as, instead of the measured time. Empty means the measured time.
	std::optional<float> fixedFrameTime;

	Audio::AudioSettings audioSettings;
	Window::VideoSettings videoSettings;
};

}
