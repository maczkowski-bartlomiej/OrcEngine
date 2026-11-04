#pragma once

#include <cstdint>
#include <type_traits>

#include "Input/Keyboard.hpp"
#include "Input/Mouse.hpp"

static_assert(static_cast<int32_t>(orc::Keyboard::Key::Backspace) == 117);
static_assert(static_cast<int32_t>(orc::Mouse::Button::Extra5) == 7);

namespace orc {

struct InteropVector2f
{
	float x;
	float y;
};
static_assert(sizeof(InteropVector2f) == 8);
static_assert(std::is_trivial_v<InteropVector2f>);
static_assert(std::is_standard_layout_v<InteropVector2f>);

struct InteropVector3f
{
	float x;
	float y;
	float z;
};
static_assert(sizeof(InteropVector3f) == 12);
static_assert(std::is_trivial_v<InteropVector3f>);
static_assert(std::is_standard_layout_v<InteropVector3f>);

struct InteropColor
{
	uint8_t r;
	uint8_t g;
	uint8_t b;
	uint8_t a;
};
static_assert(sizeof(InteropColor) == 4);
static_assert(std::is_trivial_v<InteropColor>);
static_assert(std::is_standard_layout_v<InteropColor>);

struct InteropFloatRect
{
	float left;
	float top;
	float width;
	float height;
};
static_assert(sizeof(InteropFloatRect) == 16);
static_assert(std::is_trivial_v<InteropFloatRect>);
static_assert(std::is_standard_layout_v<InteropFloatRect>);

struct InteropSpecialKeys
{
	bool alt;
	bool shift;
	bool system;
	bool control;
	bool numLock;
	bool capsLock;
};
static_assert(sizeof(InteropSpecialKeys) == 6);
static_assert(std::is_trivial_v<InteropSpecialKeys>);
static_assert(std::is_standard_layout_v<InteropSpecialKeys>);

class Renderer;
class Input;
class Audio;
class Bus;
class Camera;
template <typename T> class Resources;
class Texture;
class Font;
using TextureResources = Resources<Texture>;
using FontResources = Resources<Font>;

class Transformable;
class Texturable;
class Rectangle;
class Circle;
class Sprite;
class Text;

struct InteropDrawableHandles
{
	void* object;
	Transformable* transformable;
	Texturable* texturable;
};
static_assert(sizeof(InteropDrawableHandles) == 24);
static_assert(std::is_trivial_v<InteropDrawableHandles>);
static_assert(std::is_standard_layout_v<InteropDrawableHandles>);

struct NativeScriptContext
{
	Renderer* renderer = nullptr;
	Input* input = nullptr;
	Audio* audio = nullptr;
	Camera* camera = nullptr;
	const TextureResources* textureResources = nullptr;
	const FontResources* fontResources = nullptr;
};
static_assert(sizeof(NativeScriptContext) == 48);

struct NativeApiTable
{
	uint32_t structSize = sizeof(NativeApiTable);
	void (*fatal)(const char* message) = nullptr;
	void (*log)(int32_t level, const char* file, int32_t line, const char* function, const char* message) = nullptr;

	// Renderer
	void (*setClearColor)(Renderer* renderer, InteropColor color) = nullptr;
	void (*drawRectangle)(Renderer* renderer, const Rectangle* rectangle) = nullptr;
	void (*drawCircle)(Renderer* renderer, const Circle* circle) = nullptr;
	void (*drawLine2D)(Renderer* renderer, InteropVector2f start, InteropVector2f end, InteropColor color, float thickness) = nullptr;
	void (*drawLine3D)(Renderer* renderer, InteropVector3f start, InteropVector3f end, InteropColor color, float thickness) = nullptr;

	// Camera
	InteropVector2f (*cameraGetPosition)(const Camera* camera) = nullptr;
	void (*cameraSetPosition)(Camera* camera, InteropVector2f position) = nullptr;
	float (*cameraGetRotation)(const Camera* camera) = nullptr;
	void (*cameraSetRotation)(Camera* camera, float angle) = nullptr;
	float (*cameraGetZoom)(const Camera* camera) = nullptr;
	void (*cameraSetZoom)(Camera* camera, float zoom) = nullptr;
	void (*cameraMove)(Camera* camera, InteropVector2f offset) = nullptr;
	void (*cameraRotate)(Camera* camera, float angle) = nullptr;
	void (*cameraZoom)(Camera* camera, float factor) = nullptr;

	// Transformable
	InteropVector2f (*transformableGetPosition)(const Transformable* transformable) = nullptr;
	void (*transformableSetPosition)(Transformable* transformable, InteropVector2f position) = nullptr;
	float (*transformableGetRotation)(const Transformable* transformable) = nullptr;
	void (*transformableSetRotation)(Transformable* transformable, float rotation) = nullptr;
	InteropVector2f (*transformableGetScale)(const Transformable* transformable) = nullptr;
	void (*transformableSetScale)(Transformable* transformable, InteropVector2f scale) = nullptr;
	InteropVector2f (*transformableGetOrigin)(const Transformable* transformable) = nullptr;
	void (*transformableSetOrigin)(Transformable* transformable, InteropVector2f origin) = nullptr;
	void (*transformableMove)(Transformable* transformable, InteropVector2f offset) = nullptr;
	void (*transformableRotate)(Transformable* transformable, float angle) = nullptr;
	void (*transformableScale)(Transformable* transformable, InteropVector2f factor) = nullptr;
	void (*transformableDestroy)(Transformable* transformable) = nullptr;

	// Texturable
	InteropFloatRect (*texturableGetTextureRect)(const Texturable* texturable) = nullptr;
	void (*texturableSetTextureRect)(Texturable* texturable, InteropFloatRect rect) = nullptr;
	InteropFloatRect (*texturableGetLocalRect)(const Texturable* texturable) = nullptr;
	InteropFloatRect (*texturableGetGlobalRect)(const Texturable* texturable) = nullptr;

	// Rectangle
	void (*rectangleCreate)(InteropVector2f position, InteropVector2f size, InteropColor fillColor, InteropDrawableHandles* outHandles) = nullptr;
	InteropVector2f (*rectangleGetSize)(const Rectangle* rectangle) = nullptr;
	void (*rectangleSetSize)(Rectangle* rectangle, InteropVector2f size) = nullptr;
	InteropColor (*rectangleGetFillColor)(const Rectangle* rectangle) = nullptr;
	void (*rectangleSetFillColor)(Rectangle* rectangle, InteropColor color) = nullptr;
	InteropColor (*rectangleGetBorderColor)(const Rectangle* rectangle) = nullptr;
	void (*rectangleSetBorderColor)(Rectangle* rectangle, InteropColor color) = nullptr;
	float (*rectangleGetBorderThickness)(const Rectangle* rectangle) = nullptr;
	void (*rectangleSetBorderThickness)(Rectangle* rectangle, float thickness) = nullptr;

	// Circle
	void (*circleCreate)(InteropVector2f position, float radius, InteropColor fillColor, InteropDrawableHandles* outHandles) = nullptr;
	float (*circleGetRadius)(const Circle* circle) = nullptr;
	void (*circleSetRadius)(Circle* circle, float radius) = nullptr;
	float (*circleGetInnerRadius)(const Circle* circle) = nullptr;
	void (*circleSetInnerRadius)(Circle* circle, float innerRadius) = nullptr;
	InteropColor (*circleGetFillColor)(const Circle* circle) = nullptr;
	void (*circleSetFillColor)(Circle* circle, InteropColor color) = nullptr;
	InteropColor (*circleGetBorderColor)(const Circle* circle) = nullptr;
	void (*circleSetBorderColor)(Circle* circle, InteropColor color) = nullptr;
	float (*circleGetBorderThickness)(const Circle* circle) = nullptr;
	void (*circleSetBorderThickness)(Circle* circle, float thickness) = nullptr;

	// Resources
	const Ref<Texture>* (*textureResourcesGet)(const TextureResources* resources, const char* name) = nullptr;
	const Ref<Font>* (*fontResourcesGet)(const FontResources* resources, const char* name) = nullptr;
	InteropVector2f (*textureGetSize)(const Ref<Texture>* textureRef) = nullptr;

	// Texturable texture
	void (*texturableSetTexture)(Texturable* texturable, const Ref<Texture>* textureRef) = nullptr;

	// Sprite
	void (*spriteCreate)(InteropDrawableHandles* outHandles) = nullptr;
	void (*spriteCreateWithTexture)(const Ref<Texture>* textureRef, InteropVector2f position, InteropDrawableHandles* outHandles) = nullptr;
	void (*spriteSetColor)(Sprite* sprite, InteropColor color) = nullptr;
	InteropColor (*spriteGetColor)(const Sprite* sprite) = nullptr;
	void (*drawSprite)(Renderer* renderer, const Sprite* sprite) = nullptr;

	// Text
	void (*textCreate)(const Ref<Font>* fontRef, const char* string, InteropDrawableHandles* outHandles) = nullptr;
	void (*textSetFont)(Text* text, const Ref<Font>* fontRef) = nullptr;
	void (*textSetColor)(Text* text, InteropColor color) = nullptr;
	InteropColor (*textGetColor)(const Text* text) = nullptr;
	void (*textSetString)(Text* text, const char* string) = nullptr;
	InteropFloatRect (*textGetLocalRect)(const Text* text) = nullptr;
	InteropFloatRect (*textGetGlobalRect)(const Text* text) = nullptr;
	void (*drawText)(Renderer* renderer, const Text* text) = nullptr;

	// Input
	bool (*isKeyPressed)(const Input* input, int32_t key) = nullptr;
	bool (*wasKeyJustPressed)(const Input* input, int32_t key) = nullptr;
	bool (*wasKeyJustReleased)(const Input* input, int32_t key) = nullptr;
	InteropSpecialKeys (*getSpecialKeys)(const Input* input) = nullptr;
	bool (*isMouseButtonPressed)(const Input* input, int32_t button) = nullptr;
	bool (*wasMouseButtonJustPressed)(const Input* input, int32_t button) = nullptr;
	bool (*wasMouseButtonJustReleased)(const Input* input, int32_t button) = nullptr;
	InteropVector2f (*getMousePosition)(const Input* input) = nullptr;
	InteropVector2f (*getMouseDelta)(const Input* input) = nullptr;
	InteropVector2f (*getMouseScrollDelta)(const Input* input) = nullptr;

	// Audio & Bus
	void (*audioPlay)(Audio* audio, const char* eventPath) = nullptr;
	Bus* (*audioGetBus)(Audio* audio, const char* busName) = nullptr;
	void (*busDestroy)(Bus* bus) = nullptr;
	void (*busStop)(Bus* bus) = nullptr;
	void (*busPause)(Bus* bus) = nullptr;
	void (*busResume)(Bus* bus) = nullptr;
	float (*busGetVolume)(const Bus* bus) = nullptr;
	void (*busSetVolume)(Bus* bus, float volume) = nullptr;
	bool (*busIsPaused)(const Bus* bus) = nullptr;
};
static_assert(sizeof(NativeApiTable) == 712);

struct ManagedLifecycleTable
{
	uint32_t structSize = sizeof(ManagedLifecycleTable);
	void (*loadScriptAssembly)(const char* assemblyPath) = nullptr;
	void* (*createScript)(const char* typeName, const NativeScriptContext* context) = nullptr;
	void (*destroyScript)(void* scriptHandle) = nullptr;
	void (*onAttach)(void* scriptHandle) = nullptr;
	void (*onDetach)(void* scriptHandle) = nullptr;
	void (*onUpdate)(void* scriptHandle, float deltaTime) = nullptr;
	void (*onRender)(void* scriptHandle) = nullptr;
	void (*verifyShutdown)() = nullptr;
};
static_assert(sizeof(ManagedLifecycleTable) == 72);

}
