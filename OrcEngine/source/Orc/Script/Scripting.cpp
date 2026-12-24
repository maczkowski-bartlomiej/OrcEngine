#include "Script/Scripting.hpp"

#include <filesystem>
#include <string_view>

#include "Core/Platform.hpp"
#include "Engine/LayerContext.hpp"
#include "Graphics/Camera.hpp"
#include "Script/Script.hpp"

#include <coreclr_delegates.h>
#include <hostfxr.h>
#include <nethost.h>

#include "Script/ScriptInterop.hpp"

#if defined(ORC_PLATFORM_WINDOWS)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#define ORC_LOAD_LIB(path) ::LoadLibraryW(path)
#define ORC_GET_EXPORT(h, name) ::GetProcAddress(static_cast<HMODULE>(h), name)
#define ORC_FREE_LIB(h) ::FreeLibrary(static_cast<HMODULE>(h))
#define ORC_DOTNET_STR(s) L##s
#else
#include <dlfcn.h>
#define ORC_LOAD_LIB(path) ::dlopen(path, RTLD_LAZY)
#define ORC_GET_EXPORT(h, name) ::dlsym(h, name)
#define ORC_FREE_LIB(h) ::dlclose(h)
#define ORC_DOTNET_STR(s) s
#endif

#include "Graphics/Color.hpp"
#include "Graphics/Font.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/Shapes/Circle.hpp"
#include "Graphics/Shapes/Rectangle.hpp"
#include "Graphics/Sprite.hpp"
#include "Graphics/Text.hpp"
#include "Graphics/Texturable.hpp"
#include "Graphics/Texture.hpp"
#include "Graphics/Transformable.hpp"
#include "Audio/Audio.hpp"
#include "Audio/Bus.hpp"
#include "Engine/ResourceHolder.hpp"
#include "Input/Input.hpp"

namespace {

static void fatalGlue(const char* message)
{
	ORC_FATAL("{}", message ? message : "Unknown fatal error from C# script.");
}

static void logGlue(int32_t level, const char* file, int32_t line, const char* function, const char* message)
{
	orc::Logger::log(static_cast<orc::Logger::Level>(level), file, line, function, message ? message : "");
}

// Renderer glue
static void setClearColorGlue(orc::Renderer* renderer, orc::InteropColor color)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	renderer->setClearColor(orc::Color(color.r, color.g, color.b, color.a));
}

static void drawRectangleGlue(orc::Renderer* renderer, const orc::Rectangle* rectangle)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	renderer->draw(*rectangle);
}

static void drawCircleGlue(orc::Renderer* renderer, const orc::Circle* circle)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	renderer->draw(*circle);
}

static void drawLine2DGlue(orc::Renderer* renderer, orc::InteropVector2f start, orc::InteropVector2f end, orc::InteropColor color, float thickness)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	renderer->drawLine(orc::Vector2f(start.x, start.y), orc::Vector2f(end.x, end.y), orc::Color(color.r, color.g, color.b, color.a), thickness);
}

static void drawLine3DGlue(orc::Renderer* renderer, orc::InteropVector3f start, orc::InteropVector3f end, orc::InteropColor color, float thickness)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	renderer->drawLine(orc::Vector3f(start.x, start.y, start.z), orc::Vector3f(end.x, end.y, end.z), orc::Color(color.r, color.g, color.b, color.a), thickness);
}

// Camera glue
static orc::InteropVector2f cameraGetPositionGlue(const orc::Camera* camera)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	const auto pos = camera->getPosition();
	return orc::InteropVector2f{pos.x, pos.y};
}

static void cameraSetPositionGlue(orc::Camera* camera, orc::InteropVector2f position)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->setPosition(orc::Vector2f(position.x, position.y));
}

static float cameraGetRotationGlue(const orc::Camera* camera)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	return camera->getRotation();
}

static void cameraSetRotationGlue(orc::Camera* camera, float angle)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->setRotation(angle);
}

static float cameraGetZoomGlue(const orc::Camera* camera)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	return camera->getZoom();
}

static void cameraSetZoomGlue(orc::Camera* camera, float zoom)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->setZoom(zoom);
}

static void cameraMoveGlue(orc::Camera* camera, orc::InteropVector2f offset)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->move(orc::Vector2f(offset.x, offset.y));
}

static void cameraRotateGlue(orc::Camera* camera, float angle)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->rotate(angle);
}

static void cameraZoomGlue(orc::Camera* camera, float factor)
{
	ORC_FATAL_CHECK(camera != nullptr, "camera cannot be null");
	camera->zoom(factor);
}

// Transformable glue
static orc::InteropVector2f transformableGetPositionGlue(const orc::Transformable* transformable)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	const auto pos = transformable->getPosition();
	return orc::InteropVector2f{pos.x, pos.y};
}

static void transformableSetPositionGlue(orc::Transformable* transformable, orc::InteropVector2f position)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->setPosition(orc::Vector2f(position.x, position.y));
}

static float transformableGetRotationGlue(const orc::Transformable* transformable)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	return transformable->getRotation();
}

static void transformableSetRotationGlue(orc::Transformable* transformable, float rotation)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->setRotation(rotation);
}

static orc::InteropVector2f transformableGetScaleGlue(const orc::Transformable* transformable)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	const auto scale = transformable->getScale();
	return orc::InteropVector2f{scale.x, scale.y};
}

static void transformableSetScaleGlue(orc::Transformable* transformable, orc::InteropVector2f scale)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->setScale(orc::Vector2f(scale.x, scale.y));
}

static orc::InteropVector2f transformableGetOriginGlue(const orc::Transformable* transformable)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	const auto origin = transformable->getOrigin();
	return orc::InteropVector2f{origin.x, origin.y};
}

static void transformableSetOriginGlue(orc::Transformable* transformable, orc::InteropVector2f origin)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->setOrigin(orc::Vector2f(origin.x, origin.y));
}

static void transformableMoveGlue(orc::Transformable* transformable, orc::InteropVector2f offset)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->move(orc::Vector2f(offset.x, offset.y));
}

static void transformableRotateGlue(orc::Transformable* transformable, float angle)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->rotate(angle);
}

static void transformableScaleGlue(orc::Transformable* transformable, orc::InteropVector2f factor)
{
	ORC_FATAL_CHECK(transformable != nullptr, "transformable cannot be null");
	transformable->scale(orc::Vector2f(factor.x, factor.y));
}

static void transformableDestroyGlue(orc::Transformable* transformable)
{
	delete transformable;
}

// Texturable glue
static orc::InteropFloatRect texturableGetTextureRectGlue(const orc::Texturable* texturable)
{
	ORC_FATAL_CHECK(texturable != nullptr, "texturable cannot be null");
	const auto rect = texturable->getTextureRect();
	return orc::InteropFloatRect{rect.left, rect.top, rect.width, rect.height};
}

static void texturableSetTextureRectGlue(orc::Texturable* texturable, orc::InteropFloatRect rect)
{
	ORC_FATAL_CHECK(texturable != nullptr, "texturable cannot be null");
	texturable->setTextureRect(orc::FloatRect(rect.left, rect.top, rect.width, rect.height));
}

static orc::InteropFloatRect texturableGetLocalRectGlue(const orc::Texturable* texturable)
{
	ORC_FATAL_CHECK(texturable != nullptr, "texturable cannot be null");
	const auto rect = texturable->getLocalRect();
	return orc::InteropFloatRect{rect.left, rect.top, rect.width, rect.height};
}

static orc::InteropFloatRect texturableGetGlobalRectGlue(const orc::Texturable* texturable)
{
	ORC_FATAL_CHECK(texturable != nullptr, "texturable cannot be null");
	const auto rect = texturable->getGlobalRect();
	return orc::InteropFloatRect{rect.left, rect.top, rect.width, rect.height};
}

// Rectangle glue
static void rectangleCreateGlue(orc::InteropVector2f position, orc::InteropVector2f size, orc::InteropColor fillColor, orc::InteropDrawableHandles* outHandles)
{
	ORC_FATAL_CHECK(outHandles != nullptr, "outHandles cannot be null");
	auto* rect = new orc::Rectangle(orc::Vector2f(position.x, position.y), orc::Vector2f(size.x, size.y), orc::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
	outHandles->object = rect;
	outHandles->transformable = static_cast<orc::Transformable*>(rect);
	outHandles->texturable = static_cast<orc::Texturable*>(rect);
}

static orc::InteropVector2f rectangleGetSizeGlue(const orc::Rectangle* rectangle)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	const auto size = rectangle->getSize();
	return orc::InteropVector2f{size.x, size.y};
}

static void rectangleSetSizeGlue(orc::Rectangle* rectangle, orc::InteropVector2f size)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	rectangle->setSize(orc::Vector2f(size.x, size.y));
}

static orc::InteropColor rectangleGetFillColorGlue(const orc::Rectangle* rectangle)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	const auto color = rectangle->getFillColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void rectangleSetFillColorGlue(orc::Rectangle* rectangle, orc::InteropColor color)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	rectangle->setFillColor(orc::Color(color.r, color.g, color.b, color.a));
}

static orc::InteropColor rectangleGetBorderColorGlue(const orc::Rectangle* rectangle)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	const auto color = rectangle->getBorderColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void rectangleSetBorderColorGlue(orc::Rectangle* rectangle, orc::InteropColor color)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	rectangle->setBorderColor(orc::Color(color.r, color.g, color.b, color.a));
}

static float rectangleGetBorderThicknessGlue(const orc::Rectangle* rectangle)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	return rectangle->getBorderThickness();
}

static void rectangleSetBorderThicknessGlue(orc::Rectangle* rectangle, float thickness)
{
	ORC_FATAL_CHECK(rectangle != nullptr, "rectangle cannot be null");
	rectangle->setBorderThickness(thickness);
}

// Circle glue
static void circleCreateGlue(orc::InteropVector2f position, float radius, orc::InteropColor fillColor, orc::InteropDrawableHandles* outHandles)
{
	ORC_FATAL_CHECK(outHandles != nullptr, "outHandles cannot be null");
	auto* circle = new orc::Circle(orc::Vector2f(position.x, position.y), radius, orc::Color(fillColor.r, fillColor.g, fillColor.b, fillColor.a));
	outHandles->object = circle;
	outHandles->transformable = static_cast<orc::Transformable*>(circle);
	outHandles->texturable = static_cast<orc::Texturable*>(circle);
}

static float circleGetRadiusGlue(const orc::Circle* circle)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	return circle->getRadius();
}

static void circleSetRadiusGlue(orc::Circle* circle, float radius)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	circle->setRadius(radius);
}

static float circleGetInnerRadiusGlue(const orc::Circle* circle)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	return circle->getInnerRadius();
}

static void circleSetInnerRadiusGlue(orc::Circle* circle, float innerRadius)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	circle->setInnerRadius(innerRadius);
}

static orc::InteropColor circleGetFillColorGlue(const orc::Circle* circle)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	const auto color = circle->getFillColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void circleSetFillColorGlue(orc::Circle* circle, orc::InteropColor color)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	circle->setFillColor(orc::Color(color.r, color.g, color.b, color.a));
}

static orc::InteropColor circleGetBorderColorGlue(const orc::Circle* circle)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	const auto color = circle->getBorderColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void circleSetBorderColorGlue(orc::Circle* circle, orc::InteropColor color)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	circle->setBorderColor(orc::Color(color.r, color.g, color.b, color.a));
}

static float circleGetBorderThicknessGlue(const orc::Circle* circle)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	return circle->getBorderThickness();
}

static void circleSetBorderThicknessGlue(orc::Circle* circle, float thickness)
{
	ORC_FATAL_CHECK(circle != nullptr, "circle cannot be null");
	circle->setBorderThickness(thickness);
}

// Resources glue
static const orc::Ref<orc::Texture>* textureResourcesGetGlue(const orc::TextureResources* resources, const char* name)
{
	ORC_FATAL_CHECK(resources != nullptr, "resources cannot be null");
	ORC_FATAL_CHECK(name != nullptr, "resource name cannot be null");
	return &resources->getResource(name);
}

static const orc::Ref<orc::Font>* fontResourcesGetGlue(const orc::FontResources* resources, const char* name)
{
	ORC_FATAL_CHECK(resources != nullptr, "resources cannot be null");
	ORC_FATAL_CHECK(name != nullptr, "resource name cannot be null");
	return &resources->getResource(name);
}

static orc::InteropVector2f textureGetSizeGlue(const orc::Ref<orc::Texture>* textureRef)
{
	ORC_FATAL_CHECK(textureRef != nullptr && *textureRef != nullptr, "textureRef cannot be null");
	const auto size = (*textureRef)->getSize();
	return orc::InteropVector2f{size.x, size.y};
}

// Texturable texture
static void texturableSetTextureGlue(orc::Texturable* texturable, const orc::Ref<orc::Texture>* textureRef)
{
	ORC_FATAL_CHECK(texturable != nullptr, "texturable cannot be null");
	if (textureRef != nullptr && *textureRef != nullptr)
	{
		texturable->setTexture(*textureRef);
	}
	else
	{
		texturable->setTexture(nullptr);
	}
}

// Sprite glue
static void spriteCreateGlue(orc::InteropDrawableHandles* outHandles)
{
	ORC_FATAL_CHECK(outHandles != nullptr, "outHandles cannot be null");
	auto* sprite = new orc::Sprite();
	outHandles->object = sprite;
	outHandles->transformable = static_cast<orc::Transformable*>(sprite);
	outHandles->texturable = static_cast<orc::Texturable*>(sprite);
}

static void spriteCreateWithTextureGlue(const orc::Ref<orc::Texture>* textureRef, orc::InteropVector2f position, orc::InteropDrawableHandles* outHandles)
{
	ORC_FATAL_CHECK(outHandles != nullptr, "outHandles cannot be null");
	ORC_FATAL_CHECK(textureRef != nullptr && *textureRef != nullptr, "textureRef cannot be null");
	auto* sprite = new orc::Sprite(*textureRef, orc::Vector2f(position.x, position.y));
	outHandles->object = sprite;
	outHandles->transformable = static_cast<orc::Transformable*>(sprite);
	outHandles->texturable = static_cast<orc::Texturable*>(sprite);
}

static void spriteSetColorGlue(orc::Sprite* sprite, orc::InteropColor color)
{
	ORC_FATAL_CHECK(sprite != nullptr, "sprite cannot be null");
	sprite->setColor(orc::Color(color.r, color.g, color.b, color.a));
}

static orc::InteropColor spriteGetColorGlue(const orc::Sprite* sprite)
{
	ORC_FATAL_CHECK(sprite != nullptr, "sprite cannot be null");
	const auto color = sprite->getColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void drawSpriteGlue(orc::Renderer* renderer, const orc::Sprite* sprite)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	ORC_FATAL_CHECK(sprite != nullptr, "sprite cannot be null");
	renderer->draw(*sprite);
}

// Text glue
static void textCreateGlue(const orc::Ref<orc::Font>* fontRef, const char* string, orc::InteropDrawableHandles* outHandles)
{
	ORC_FATAL_CHECK(outHandles != nullptr, "outHandles cannot be null");
	orc::Text* text = nullptr;
	if (fontRef != nullptr && *fontRef != nullptr)
	{
		text = new orc::Text(*fontRef, string ? string : "");
	}
	else
	{
		text = new orc::Text(string ? string : "");
	}
	outHandles->object = text;
	outHandles->transformable = static_cast<orc::Transformable*>(text);
	outHandles->texturable = nullptr;
}

static void textSetFontGlue(orc::Text* text, const orc::Ref<orc::Font>* fontRef)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	if (fontRef != nullptr && *fontRef != nullptr)
	{
		text->setFont(*fontRef);
	}
	else
	{
		text->setFont(nullptr);
	}
}

static void textSetColorGlue(orc::Text* text, orc::InteropColor color)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	text->setColor(orc::Color(color.r, color.g, color.b, color.a));
}

static orc::InteropColor textGetColorGlue(const orc::Text* text)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	const auto& color = text->getColor();
	return orc::InteropColor{color.r, color.g, color.b, color.a};
}

static void textSetStringGlue(orc::Text* text, const char* string)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	text->setString(string ? string : "");
}

static orc::InteropFloatRect textGetLocalRectGlue(const orc::Text* text)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	const auto rect = text->getLocalRect();
	return orc::InteropFloatRect{rect.left, rect.top, rect.width, rect.height};
}

static orc::InteropFloatRect textGetGlobalRectGlue(const orc::Text* text)
{
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	const auto rect = text->getGlobalRect();
	return orc::InteropFloatRect{rect.left, rect.top, rect.width, rect.height};
}

static void drawTextGlue(orc::Renderer* renderer, const orc::Text* text)
{
	ORC_FATAL_CHECK(renderer != nullptr, "renderer cannot be null");
	ORC_FATAL_CHECK(text != nullptr, "text cannot be null");
	renderer->draw(*text);
}

// Input glue
static bool isKeyPressedGlue(const orc::Input* input, int32_t key)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->isKeyPressed(static_cast<orc::Keyboard::Key>(key));
}

static bool wasKeyJustPressedGlue(const orc::Input* input, int32_t key)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->wasKeyJustPressed(static_cast<orc::Keyboard::Key>(key));
}

static bool wasKeyJustReleasedGlue(const orc::Input* input, int32_t key)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->wasKeyJustReleased(static_cast<orc::Keyboard::Key>(key));
}

static orc::InteropSpecialKeys getSpecialKeysGlue(const orc::Input* input)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	const auto& specialKeys = input->getSpecialKeys();
	return orc::InteropSpecialKeys{
		specialKeys.alt,
		specialKeys.shift,
		specialKeys.system,
		specialKeys.control,
		specialKeys.numLock,
		specialKeys.capsLock
	};
}

static bool isMouseButtonPressedGlue(const orc::Input* input, int32_t button)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->isMouseButtonPressed(static_cast<orc::Mouse::Button>(button));
}

static bool wasMouseButtonJustPressedGlue(const orc::Input* input, int32_t button)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->wasMouseButtonJustPressed(static_cast<orc::Mouse::Button>(button));
}

static bool wasMouseButtonJustReleasedGlue(const orc::Input* input, int32_t button)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	return input->wasMouseButtonJustReleased(static_cast<orc::Mouse::Button>(button));
}

static orc::InteropVector2f getMousePositionGlue(const orc::Input* input)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	const auto& pos = input->getMousePosition();
	return orc::InteropVector2f{pos.x, pos.y};
}

static orc::InteropVector2f getMouseDeltaGlue(const orc::Input* input)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	const auto delta = input->getMouseDelta();
	return orc::InteropVector2f{delta.x, delta.y};
}

static orc::InteropVector2f getMouseScrollDeltaGlue(const orc::Input* input)
{
	ORC_FATAL_CHECK(input != nullptr, "input cannot be null");
	const auto& scroll = input->getMouseScrollDelta();
	return orc::InteropVector2f{scroll.x, scroll.y};
}

// Audio & Bus glue
static void audioPlayGlue(orc::Audio* audio, const char* eventPath)
{
	ORC_FATAL_CHECK(audio != nullptr, "audio cannot be null");
	ORC_FATAL_CHECK(eventPath != nullptr, "eventPath cannot be null");
	audio->play(eventPath);
}

static orc::Bus* audioGetBusGlue(orc::Audio* audio, const char* busName)
{
	ORC_FATAL_CHECK(audio != nullptr, "audio cannot be null");
	ORC_FATAL_CHECK(busName != nullptr, "busName cannot be null");
	auto bus = audio->getBus(busName);
	return bus.release();
}

static void busDestroyGlue(orc::Bus* bus)
{
	delete bus;
}

static void busStopGlue(orc::Bus* bus)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	bus->stop();
}

static void busPauseGlue(orc::Bus* bus)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	bus->pause();
}

static void busResumeGlue(orc::Bus* bus)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	bus->resume();
}

static float busGetVolumeGlue(const orc::Bus* bus)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	return bus->getVolume();
}

static void busSetVolumeGlue(orc::Bus* bus, float volume)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	bus->setVolume(volume);
}

static bool busIsPausedGlue(const orc::Bus* bus)
{
	ORC_FATAL_CHECK(bus != nullptr, "bus cannot be null");
	return bus->isPaused();
}

constexpr std::string_view RUNTIME_CONFIG_PATH = "OrcEngine.Scripting.runtimeconfig.json";
constexpr std::string_view SCRIPTING_DLL_NAME = "OrcEngine.Scripting.dll";

}

namespace orc {

Scripting::Scripting(const FilePath& scriptAssemblyPath)
	: m_scriptAssemblyPath(scriptAssemblyPath)
{
	ORC_LOG_INFO("Initializing Scripting.");
	loadHostFxr();
	initializeRuntime();
}

Scripting::~Scripting()
{
	ORC_LOG_INFO("Deinitializing Scripting.");
	if (m_hostfxrLib)
	{
		ORC_FREE_LIB(m_hostfxrLib);
		m_hostfxrLib = nullptr;
	}
}

void Scripting::loadHostFxr()
{
	char_t hostfxrPath[512];
	size_t bufferSize = sizeof(hostfxrPath) / sizeof(char_t);
	const int rc = get_hostfxr_path(hostfxrPath, &bufferSize, nullptr);
	ORC_FATAL_CHECK(rc == 0, "Failed to locate hostfxr via nethost. Ensure .NET 10 runtime is installed. Error code: {:#x}", rc);

	m_hostfxrLib = ORC_LOAD_LIB(hostfxrPath);
	ORC_FATAL_CHECK(m_hostfxrLib != nullptr, "Failed to load hostfxr shared library from: {}", FilePath(hostfxrPath).string());
	m_hostfxrPath = hostfxrPath;

	m_hostfxrInitializeForRuntimeConfig = reinterpret_cast<void*>(ORC_GET_EXPORT(m_hostfxrLib, "hostfxr_initialize_for_runtime_config"));
	m_hostfxrGetRuntimeDelegate = reinterpret_cast<void*>(ORC_GET_EXPORT(m_hostfxrLib, "hostfxr_get_runtime_delegate"));
	m_hostfxrClose = reinterpret_cast<void*>(ORC_GET_EXPORT(m_hostfxrLib, "hostfxr_close"));

	ORC_FATAL_CHECK(m_hostfxrInitializeForRuntimeConfig != nullptr && m_hostfxrGetRuntimeDelegate != nullptr && m_hostfxrClose != nullptr, "Failed to resolve required hostfxr exports from loaded library.");
}

void Scripting::initializeRuntime()
{
	ORC_FATAL_CHECK(std::filesystem::exists(RUNTIME_CONFIG_PATH), "Runtime configuration file not found at: {}", RUNTIME_CONFIG_PATH);

	const auto canonicalConfigPath = std::filesystem::canonical(RUNTIME_CONFIG_PATH);

	hostfxr_handle context = nullptr;
	auto initFn = reinterpret_cast<hostfxr_initialize_for_runtime_config_fn>(m_hostfxrInitializeForRuntimeConfig);
	const int rcInit = initFn(canonicalConfigPath.c_str(), nullptr, &context);
	ORC_FATAL_CHECK(rcInit == 0, "hostfxr_initialize_for_runtime_config failed for '{}'. Error code: {:#x}", canonicalConfigPath.string(), rcInit);

	void* loadAssemblyDelegate = nullptr;
	auto getDelegateFn = reinterpret_cast<hostfxr_get_runtime_delegate_fn>(m_hostfxrGetRuntimeDelegate);
	const int rcLoadDelegate = getDelegateFn(context, hdt_load_assembly, &loadAssemblyDelegate);
	ORC_FATAL_CHECK(rcLoadDelegate == 0, "Failed to acquire load_assembly delegate. Error code: {:#x}", rcLoadDelegate);

	void* getFunctionPointerDelegate = nullptr;
	const int rcGetFnDelegate = getDelegateFn(context, hdt_get_function_pointer, &getFunctionPointerDelegate);
	ORC_FATAL_CHECK(rcGetFnDelegate == 0, "Failed to acquire get_function_pointer delegate. Error code: {:#x}", rcGetFnDelegate);

	auto closeFn = reinterpret_cast<hostfxr_close_fn>(m_hostfxrClose);
	closeFn(context);

	const auto assemblyPath = canonicalConfigPath.parent_path() / SCRIPTING_DLL_NAME;
	ORC_FATAL_CHECK(std::filesystem::exists(assemblyPath), "Managed assembly DLL does not exist: {}", assemblyPath.string());

	const auto canonicalAssemblyPath = std::filesystem::canonical(assemblyPath);

	auto loadAssemblyFn = reinterpret_cast<load_assembly_fn>(loadAssemblyDelegate);
	const int rcLoad = loadAssemblyFn(canonicalAssemblyPath.c_str(), nullptr, nullptr);
	ORC_FATAL_CHECK(rcLoad == 0, "Failed to load managed assembly '{}'. Error code: {:#x}", canonicalAssemblyPath.string(), rcLoad);

	void* functionPtr = nullptr;
	auto getFunctionPointerFn = reinterpret_cast<get_function_pointer_fn>(getFunctionPointerDelegate);
	const int rcGet = getFunctionPointerFn(
		ORC_DOTNET_STR("Orc.Internal.ScriptRuntime, OrcEngine.Scripting"),
		ORC_DOTNET_STR("Initialize"),
		UNMANAGEDCALLERSONLY_METHOD,
		nullptr,
		nullptr,
		&functionPtr);
	ORC_FATAL_CHECK(rcGet == 0, "Failed to resolve entry point 'Orc.Internal.ScriptRuntime.Initialize' in assembly '{}'. Error code: {:#x}", canonicalAssemblyPath.string(), rcGet);

	NativeApiTable apiTable;
	apiTable.structSize = sizeof(NativeApiTable);
	apiTable.fatal = &fatalGlue;
	apiTable.log = &logGlue;

	// Renderer
	apiTable.setClearColor = &setClearColorGlue;
	apiTable.drawRectangle = &drawRectangleGlue;
	apiTable.drawCircle = &drawCircleGlue;
	apiTable.drawLine2D = &drawLine2DGlue;
	apiTable.drawLine3D = &drawLine3DGlue;

	// Camera
	apiTable.cameraGetPosition = &cameraGetPositionGlue;
	apiTable.cameraSetPosition = &cameraSetPositionGlue;
	apiTable.cameraGetRotation = &cameraGetRotationGlue;
	apiTable.cameraSetRotation = &cameraSetRotationGlue;
	apiTable.cameraGetZoom = &cameraGetZoomGlue;
	apiTable.cameraSetZoom = &cameraSetZoomGlue;
	apiTable.cameraMove = &cameraMoveGlue;
	apiTable.cameraRotate = &cameraRotateGlue;
	apiTable.cameraZoom = &cameraZoomGlue;

	// Transformable
	apiTable.transformableGetPosition = &transformableGetPositionGlue;
	apiTable.transformableSetPosition = &transformableSetPositionGlue;
	apiTable.transformableGetRotation = &transformableGetRotationGlue;
	apiTable.transformableSetRotation = &transformableSetRotationGlue;
	apiTable.transformableGetScale = &transformableGetScaleGlue;
	apiTable.transformableSetScale = &transformableSetScaleGlue;
	apiTable.transformableGetOrigin = &transformableGetOriginGlue;
	apiTable.transformableSetOrigin = &transformableSetOriginGlue;
	apiTable.transformableMove = &transformableMoveGlue;
	apiTable.transformableRotate = &transformableRotateGlue;
	apiTable.transformableScale = &transformableScaleGlue;
	apiTable.transformableDestroy = &transformableDestroyGlue;

	// Texturable
	apiTable.texturableGetTextureRect = &texturableGetTextureRectGlue;
	apiTable.texturableSetTextureRect = &texturableSetTextureRectGlue;
	apiTable.texturableGetLocalRect = &texturableGetLocalRectGlue;
	apiTable.texturableGetGlobalRect = &texturableGetGlobalRectGlue;

	// Rectangle
	apiTable.rectangleCreate = &rectangleCreateGlue;
	apiTable.rectangleGetSize = &rectangleGetSizeGlue;
	apiTable.rectangleSetSize = &rectangleSetSizeGlue;
	apiTable.rectangleGetFillColor = &rectangleGetFillColorGlue;
	apiTable.rectangleSetFillColor = &rectangleSetFillColorGlue;
	apiTable.rectangleGetBorderColor = &rectangleGetBorderColorGlue;
	apiTable.rectangleSetBorderColor = &rectangleSetBorderColorGlue;
	apiTable.rectangleGetBorderThickness = &rectangleGetBorderThicknessGlue;
	apiTable.rectangleSetBorderThickness = &rectangleSetBorderThicknessGlue;

	// Circle
	apiTable.circleCreate = &circleCreateGlue;
	apiTable.circleGetRadius = &circleGetRadiusGlue;
	apiTable.circleSetRadius = &circleSetRadiusGlue;
	apiTable.circleGetInnerRadius = &circleGetInnerRadiusGlue;
	apiTable.circleSetInnerRadius = &circleSetInnerRadiusGlue;
	apiTable.circleGetFillColor = &circleGetFillColorGlue;
	apiTable.circleSetFillColor = &circleSetFillColorGlue;
	apiTable.circleGetBorderColor = &circleGetBorderColorGlue;
	apiTable.circleSetBorderColor = &circleSetBorderColorGlue;
	apiTable.circleGetBorderThickness = &circleGetBorderThicknessGlue;
	apiTable.circleSetBorderThickness = &circleSetBorderThicknessGlue;

	// Resources
	apiTable.textureResourcesGet = &textureResourcesGetGlue;
	apiTable.fontResourcesGet = &fontResourcesGetGlue;
	apiTable.textureGetSize = &textureGetSizeGlue;

	// Texturable texture
	apiTable.texturableSetTexture = &texturableSetTextureGlue;

	// Sprite
	apiTable.spriteCreate = &spriteCreateGlue;
	apiTable.spriteCreateWithTexture = &spriteCreateWithTextureGlue;
	apiTable.spriteSetColor = &spriteSetColorGlue;
	apiTable.spriteGetColor = &spriteGetColorGlue;
	apiTable.drawSprite = &drawSpriteGlue;

	// Text
	apiTable.textCreate = &textCreateGlue;
	apiTable.textSetFont = &textSetFontGlue;
	apiTable.textSetColor = &textSetColorGlue;
	apiTable.textGetColor = &textGetColorGlue;
	apiTable.textSetString = &textSetStringGlue;
	apiTable.textGetLocalRect = &textGetLocalRectGlue;
	apiTable.textGetGlobalRect = &textGetGlobalRectGlue;
	apiTable.drawText = &drawTextGlue;

	// Input
	apiTable.isKeyPressed = &isKeyPressedGlue;
	apiTable.wasKeyJustPressed = &wasKeyJustPressedGlue;
	apiTable.wasKeyJustReleased = &wasKeyJustReleasedGlue;
	apiTable.getSpecialKeys = &getSpecialKeysGlue;
	apiTable.isMouseButtonPressed = &isMouseButtonPressedGlue;
	apiTable.wasMouseButtonJustPressed = &wasMouseButtonJustPressedGlue;
	apiTable.wasMouseButtonJustReleased = &wasMouseButtonJustReleasedGlue;
	apiTable.getMousePosition = &getMousePositionGlue;
	apiTable.getMouseDelta = &getMouseDeltaGlue;
	apiTable.getMouseScrollDelta = &getMouseScrollDeltaGlue;

	// Audio & Bus
	apiTable.audioPlay = &audioPlayGlue;
	apiTable.audioGetBus = &audioGetBusGlue;
	apiTable.busDestroy = &busDestroyGlue;
	apiTable.busStop = &busStopGlue;
	apiTable.busPause = &busPauseGlue;
	apiTable.busResume = &busResumeGlue;
	apiTable.busGetVolume = &busGetVolumeGlue;
	apiTable.busSetVolume = &busSetVolumeGlue;
	apiTable.busIsPaused = &busIsPausedGlue;

	m_lifecycleTable = createUniquePtr<ManagedLifecycleTable>();
	m_lifecycleTable->structSize = sizeof(ManagedLifecycleTable);

	using InitializeFn = void (*)(const NativeApiTable*, ManagedLifecycleTable*);
	const auto initializeManagedRuntime = reinterpret_cast<InitializeFn>(functionPtr);
	initializeManagedRuntime(&apiTable, m_lifecycleTable.get());

	ORC_FATAL_CHECK(m_lifecycleTable->structSize == sizeof(ManagedLifecycleTable), "ManagedLifecycleTable size mismatch: expected {}, got {}", sizeof(ManagedLifecycleTable), m_lifecycleTable->structSize);
	ORC_FATAL_CHECK(m_lifecycleTable->loadScriptAssembly != nullptr, "ManagedLifecycleTable::loadScriptAssembly was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->createScript != nullptr, "ManagedLifecycleTable::createScript was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->destroyScript != nullptr, "ManagedLifecycleTable::destroyScript was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->onAttach != nullptr, "ManagedLifecycleTable::onAttach was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->onDetach != nullptr, "ManagedLifecycleTable::onDetach was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->onUpdate != nullptr, "ManagedLifecycleTable::onUpdate was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->onRender != nullptr, "ManagedLifecycleTable::onRender was not initialized.");
	ORC_FATAL_CHECK(m_lifecycleTable->verifyShutdown != nullptr, "ManagedLifecycleTable::verifyShutdown was not initialized.");

	if (!m_scriptAssemblyPath.empty())
	{
		ORC_FATAL_CHECK(std::filesystem::exists(m_scriptAssemblyPath), "Script assembly does not exist: {}", m_scriptAssemblyPath.string());
		const auto canonicalScriptAssemblyPath = std::filesystem::canonical(m_scriptAssemblyPath);
		m_lifecycleTable->loadScriptAssembly(canonicalScriptAssemblyPath.string().c_str());
	}

	ORC_LOG_INFO("Scripting:\n\tRuntime: .NET 10 CoreCLR (hostfxr)\n\tHostFXR Library: {}\n\tRuntime Config: {}\n\tAssembly: {}", m_hostfxrPath.string(), canonicalConfigPath.string(), canonicalAssemblyPath.string());
}

Script Scripting::createScript(std::string_view typeName, LayerContext& layerContext, Camera& camera)
{
	ORC_FATAL_CHECK(m_lifecycleTable != nullptr && m_lifecycleTable->createScript != nullptr, "Scripting runtime is not initialized or createScript is null.");

	std::string typeNameStr(typeName);
	NativeScriptContext context{
		.renderer = &layerContext.renderer,
		.input = &layerContext.input,
		.audio = &layerContext.audio,
		.camera = &camera,
		.textureResources = &layerContext.textureResources,
		.fontResources = &layerContext.fontResources};

	void* handle = m_lifecycleTable->createScript(typeNameStr.c_str(), &context);
	ORC_FATAL_CHECK(handle != nullptr, "Failed to create C# script instance for type: '{}'", typeName);

	return Script(this, handle);
}

void Scripting::destroyScript(void* handle)
{
	if (m_lifecycleTable && m_lifecycleTable->destroyScript && handle)
	{
		m_lifecycleTable->destroyScript(handle);
	}
}

void Scripting::onAttach(void* handle)
{
	if (m_lifecycleTable && m_lifecycleTable->onAttach && handle)
	{
		m_lifecycleTable->onAttach(handle);
	}
}

void Scripting::onDetach(void* handle)
{
	if (m_lifecycleTable && m_lifecycleTable->onDetach && handle)
	{
		m_lifecycleTable->onDetach(handle);
	}
}

void Scripting::onUpdate(void* handle, float deltaTime)
{
	if (m_lifecycleTable && m_lifecycleTable->onUpdate && handle)
	{
		m_lifecycleTable->onUpdate(handle, deltaTime);
	}
}

void Scripting::onRender(void* handle)
{
	if (m_lifecycleTable && m_lifecycleTable->onRender && handle)
	{
		m_lifecycleTable->onRender(handle);
	}
}

void Scripting::verifyShutdown()
{
	if (m_lifecycleTable && m_lifecycleTable->verifyShutdown)
	{
		m_lifecycleTable->verifyShutdown();
	}
}

}
