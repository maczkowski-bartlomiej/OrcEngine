using System.Runtime.InteropServices;

namespace Orc.Internal;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeApiTable
{
	public uint structSize;
	public delegate* unmanaged[Cdecl]<byte*, void> fatal;
	public delegate* unmanaged[Cdecl]<int, byte*, int, byte*, byte*, void> log;

	// Renderer
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> setClearColor;
	public delegate* unmanaged[Cdecl]<void*, void*, void> drawRectangle;
	public delegate* unmanaged[Cdecl]<void*, void*, void> drawCircle;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, InteropVector2f, InteropColor, float, void> drawLine2D;
	public delegate* unmanaged[Cdecl]<void*, InteropVector3f, InteropVector3f, InteropColor, float, void> drawLine3D;

	// Camera
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> cameraGetPosition;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> cameraSetPosition;
	public delegate* unmanaged[Cdecl]<void*, float> cameraGetRotation;
	public delegate* unmanaged[Cdecl]<void*, float, void> cameraSetRotation;
	public delegate* unmanaged[Cdecl]<void*, float> cameraGetZoom;
	public delegate* unmanaged[Cdecl]<void*, float, void> cameraSetZoom;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> cameraMove;
	public delegate* unmanaged[Cdecl]<void*, float, void> cameraRotate;
	public delegate* unmanaged[Cdecl]<void*, float, void> cameraZoom;

	// Transformable
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> transformableGetPosition;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> transformableSetPosition;
	public delegate* unmanaged[Cdecl]<void*, float> transformableGetRotation;
	public delegate* unmanaged[Cdecl]<void*, float, void> transformableSetRotation;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> transformableGetScale;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> transformableSetScale;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> transformableGetOrigin;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> transformableSetOrigin;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> transformableMove;
	public delegate* unmanaged[Cdecl]<void*, float, void> transformableRotate;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> transformableScale;
	public delegate* unmanaged[Cdecl]<void*, void> transformableDestroy;

	// Texturable
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect> texturableGetTextureRect;
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect, void> texturableSetTextureRect;
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect> texturableGetLocalRect;
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect> texturableGetGlobalRect;

	// Rectangle
	public delegate* unmanaged[Cdecl]<InteropVector2f, InteropVector2f, InteropColor, InteropDrawableHandles*, void> rectangleCreate;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> rectangleGetSize;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, void> rectangleSetSize;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> rectangleGetFillColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> rectangleSetFillColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> rectangleGetBorderColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> rectangleSetBorderColor;
	public delegate* unmanaged[Cdecl]<void*, float> rectangleGetBorderThickness;
	public delegate* unmanaged[Cdecl]<void*, float, void> rectangleSetBorderThickness;

	// Circle
	public delegate* unmanaged[Cdecl]<InteropVector2f, float, InteropColor, InteropDrawableHandles*, void> circleCreate;
	public delegate* unmanaged[Cdecl]<void*, float> circleGetRadius;
	public delegate* unmanaged[Cdecl]<void*, float, void> circleSetRadius;
	public delegate* unmanaged[Cdecl]<void*, float> circleGetInnerRadius;
	public delegate* unmanaged[Cdecl]<void*, float, void> circleSetInnerRadius;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> circleGetFillColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> circleSetFillColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> circleGetBorderColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> circleSetBorderColor;
	public delegate* unmanaged[Cdecl]<void*, float> circleGetBorderThickness;
	public delegate* unmanaged[Cdecl]<void*, float, void> circleSetBorderThickness;

	// Resources
	public delegate* unmanaged[Cdecl]<void*, byte*, void*> textureResourcesGet;
	public delegate* unmanaged[Cdecl]<void*, byte*, void*> fontResourcesGet;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> textureGetSize;

	// Texturable texture
	public delegate* unmanaged[Cdecl]<void*, void*, void> texturableSetTexture;

	// Sprite
	public delegate* unmanaged[Cdecl]<InteropDrawableHandles*, void> spriteCreate;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f, InteropDrawableHandles*, void> spriteCreateWithTexture;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> spriteSetColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> spriteGetColor;
	public delegate* unmanaged[Cdecl]<void*, void*, void> drawSprite;

	// Text
	public delegate* unmanaged[Cdecl]<void*, byte*, InteropDrawableHandles*, void> textCreate;
	public delegate* unmanaged[Cdecl]<void*, void*, void> textSetFont;
	public delegate* unmanaged[Cdecl]<void*, InteropColor, void> textSetColor;
	public delegate* unmanaged[Cdecl]<void*, InteropColor> textGetColor;
	public delegate* unmanaged[Cdecl]<void*, byte*, void> textSetString;
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect> textGetLocalRect;
	public delegate* unmanaged[Cdecl]<void*, InteropFloatRect> textGetGlobalRect;
	public delegate* unmanaged[Cdecl]<void*, void*, void> drawText;

	// Input
	public delegate* unmanaged[Cdecl]<void*, int, bool> isKeyPressed;
	public delegate* unmanaged[Cdecl]<void*, int, bool> wasKeyJustPressed;
	public delegate* unmanaged[Cdecl]<void*, int, bool> wasKeyJustReleased;
	public delegate* unmanaged[Cdecl]<void*, InteropSpecialKeys> getSpecialKeys;
	public delegate* unmanaged[Cdecl]<void*, int, bool> isMouseButtonPressed;
	public delegate* unmanaged[Cdecl]<void*, int, bool> wasMouseButtonJustPressed;
	public delegate* unmanaged[Cdecl]<void*, int, bool> wasMouseButtonJustReleased;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> getMousePosition;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> getMouseDelta;
	public delegate* unmanaged[Cdecl]<void*, InteropVector2f> getMouseScrollDelta;

	// Audio & Bus
	public delegate* unmanaged[Cdecl]<void*, byte*, void> audioPlay;
	public delegate* unmanaged[Cdecl]<void*, byte*, void*> audioGetBus;
	public delegate* unmanaged[Cdecl]<void*, void> busDestroy;
	public delegate* unmanaged[Cdecl]<void*, void> busStop;
	public delegate* unmanaged[Cdecl]<void*, void> busPause;
	public delegate* unmanaged[Cdecl]<void*, void> busResume;
	public delegate* unmanaged[Cdecl]<void*, float> busGetVolume;
	public delegate* unmanaged[Cdecl]<void*, float, void> busSetVolume;
	public delegate* unmanaged[Cdecl]<void*, bool> busIsPaused;
}
