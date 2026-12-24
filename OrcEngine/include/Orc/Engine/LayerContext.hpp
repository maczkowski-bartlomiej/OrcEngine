#pragma once

#include "Engine/ResourceHolder.hpp"

namespace orc {

class Window;
class Renderer;
class PictureCapture;
class Audio;
class GameLayerManager;
class Input;
class Scripting;

struct LayerContext
{
	Window& window;
	Renderer& renderer;
	PictureCapture& pictureCapture;
	Audio& audio;
	GameLayerManager& gameLayerManager;
	FontResources& fontResources;
	ShaderResources& shaderResources;
	TextureResources& textureResources;
	AnimationResources& animationResources;
	Input& input;
	Scripting& scripting;
};

}
