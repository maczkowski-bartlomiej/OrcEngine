using System.Diagnostics.CodeAnalysis;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Text;

namespace Orc.Internal;

internal static unsafe class NativeBindings
{
	private static NativeApiTable s_apiTable;
	private static int s_mainThreadId;

	public static void Initialize(NativeApiTable* apiTable, int mainThreadId)
	{
		s_apiTable = *apiTable;
		s_mainThreadId = mainThreadId;
	}

	[MethodImpl(MethodImplOptions.AggressiveInlining)]
	public static void EnsureMainThread()
	{
		if (Environment.CurrentManagedThreadId != s_mainThreadId)
		{
			Fatal($"Native call made from background thread {Environment.CurrentManagedThreadId}; main thread is {s_mainThreadId}.");
		}
	}

	[DoesNotReturn]
	public static void Fatal(string message)
	{
		int byteCount = Encoding.UTF8.GetByteCount(message);
		if (s_apiTable.fatal != null)
		{
			if (byteCount < 512)
			{
				byte* buffer = stackalloc byte[byteCount + 1];
				fixed (char* chars = message)
				{
					Encoding.UTF8.GetBytes(chars, message.Length, buffer, byteCount);
				}
				buffer[byteCount] = 0;
				s_apiTable.fatal(buffer);
			}
			else
			{
				byte* buffer = (byte*)NativeMemory.Alloc((nuint)(byteCount + 1));
				try
				{
					fixed (char* chars = message)
					{
						Encoding.UTF8.GetBytes(chars, message.Length, buffer, byteCount);
					}
					buffer[byteCount] = 0;
					s_apiTable.fatal(buffer);
				}
				finally
				{
					NativeMemory.Free(buffer);
				}
			}
		}

		Console.Error.WriteLine(message);
		Environment.FailFast(message);
		throw new InvalidOperationException(message);
	}

	public static void Log(int level, string? file, int line, string? function, string message)
	{
		EnsureMainThread();
		if (s_apiTable.log == null)
		{
			return;
		}

		WithNullTerminatedUtf8(file ?? string.Empty, (pFile) =>
		{
			WithNullTerminatedUtf8(function ?? string.Empty, (pFunc) =>
			{
				WithNullTerminatedUtf8(message, (pMsg) =>
				{
					s_apiTable.log(level, pFile, line, pFunc, pMsg);
				});
			});
		});
	}

	// Renderer
	public static void SetClearColor(void* renderer, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.setClearColor(renderer, color);
	}

	public static void DrawRectangle(void* renderer, void* rectangle)
	{
		EnsureMainThread();
		s_apiTable.drawRectangle(renderer, rectangle);
	}

	public static void DrawCircle(void* renderer, void* circle)
	{
		EnsureMainThread();
		s_apiTable.drawCircle(renderer, circle);
	}

	public static void DrawLine2D(void* renderer, InteropVector2f start, InteropVector2f end, InteropColor color, float thickness)
	{
		EnsureMainThread();
		s_apiTable.drawLine2D(renderer, start, end, color, thickness);
	}

	public static void DrawLine3D(void* renderer, InteropVector3f start, InteropVector3f end, InteropColor color, float thickness)
	{
		EnsureMainThread();
		s_apiTable.drawLine3D(renderer, start, end, color, thickness);
	}

	// Camera
	public static InteropVector2f CameraGetPosition(void* camera)
	{
		EnsureMainThread();
		return s_apiTable.cameraGetPosition(camera);
	}

	public static void CameraSetPosition(void* camera, InteropVector2f position)
	{
		EnsureMainThread();
		s_apiTable.cameraSetPosition(camera, position);
	}

	public static float CameraGetRotation(void* camera)
	{
		EnsureMainThread();
		return s_apiTable.cameraGetRotation(camera);
	}

	public static void CameraSetRotation(void* camera, float angle)
	{
		EnsureMainThread();
		s_apiTable.cameraSetRotation(camera, angle);
	}

	public static float CameraGetZoom(void* camera)
	{
		EnsureMainThread();
		return s_apiTable.cameraGetZoom(camera);
	}

	public static void CameraSetZoom(void* camera, float zoom)
	{
		EnsureMainThread();
		s_apiTable.cameraSetZoom(camera, zoom);
	}

	public static void CameraMove(void* camera, InteropVector2f offset)
	{
		EnsureMainThread();
		s_apiTable.cameraMove(camera, offset);
	}

	public static void CameraRotate(void* camera, float angle)
	{
		EnsureMainThread();
		s_apiTable.cameraRotate(camera, angle);
	}

	public static void CameraZoom(void* camera, float factor)
	{
		EnsureMainThread();
		s_apiTable.cameraZoom(camera, factor);
	}

	// Transformable
	public static InteropVector2f TransformableGetPosition(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.transformableGetPosition(handle);
	}

	public static void TransformableSetPosition(void* handle, InteropVector2f position)
	{
		EnsureMainThread();
		s_apiTable.transformableSetPosition(handle, position);
	}

	public static float TransformableGetRotation(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.transformableGetRotation(handle);
	}

	public static void TransformableSetRotation(void* handle, float rotation)
	{
		EnsureMainThread();
		s_apiTable.transformableSetRotation(handle, rotation);
	}

	public static InteropVector2f TransformableGetScale(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.transformableGetScale(handle);
	}

	public static void TransformableSetScale(void* handle, InteropVector2f scale)
	{
		EnsureMainThread();
		s_apiTable.transformableSetScale(handle, scale);
	}

	public static InteropVector2f TransformableGetOrigin(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.transformableGetOrigin(handle);
	}

	public static void TransformableSetOrigin(void* handle, InteropVector2f origin)
	{
		EnsureMainThread();
		s_apiTable.transformableSetOrigin(handle, origin);
	}

	public static void TransformableMove(void* handle, InteropVector2f offset)
	{
		EnsureMainThread();
		s_apiTable.transformableMove(handle, offset);
	}

	public static void TransformableRotate(void* handle, float angle)
	{
		EnsureMainThread();
		s_apiTable.transformableRotate(handle, angle);
	}

	public static void TransformableScale(void* handle, InteropVector2f factor)
	{
		EnsureMainThread();
		s_apiTable.transformableScale(handle, factor);
	}

	public static void TransformableDestroy(void* handle)
	{
		EnsureMainThread();
		s_apiTable.transformableDestroy(handle);
	}

	// Texturable
	public static InteropFloatRect TexturableGetTextureRect(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.texturableGetTextureRect(handle);
	}

	public static void TexturableSetTextureRect(void* handle, InteropFloatRect rect)
	{
		EnsureMainThread();
		s_apiTable.texturableSetTextureRect(handle, rect);
	}

	public static InteropFloatRect TexturableGetLocalRect(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.texturableGetLocalRect(handle);
	}

	public static InteropFloatRect TexturableGetGlobalRect(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.texturableGetGlobalRect(handle);
	}

	// Rectangle
	public static void RectangleCreate(InteropVector2f position, InteropVector2f size, InteropColor fillColor, out InteropDrawableHandles handles)
	{
		EnsureMainThread();
		InteropDrawableHandles localHandles;
		s_apiTable.rectangleCreate(position, size, fillColor, &localHandles);
		handles = localHandles;
	}

	public static InteropVector2f RectangleGetSize(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.rectangleGetSize(handle);
	}

	public static void RectangleSetSize(void* handle, InteropVector2f size)
	{
		EnsureMainThread();
		s_apiTable.rectangleSetSize(handle, size);
	}

	public static InteropColor RectangleGetFillColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.rectangleGetFillColor(handle);
	}

	public static void RectangleSetFillColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.rectangleSetFillColor(handle, color);
	}

	public static InteropColor RectangleGetBorderColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.rectangleGetBorderColor(handle);
	}

	public static void RectangleSetBorderColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.rectangleSetBorderColor(handle, color);
	}

	public static float RectangleGetBorderThickness(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.rectangleGetBorderThickness(handle);
	}

	public static void RectangleSetBorderThickness(void* handle, float thickness)
	{
		EnsureMainThread();
		s_apiTable.rectangleSetBorderThickness(handle, thickness);
	}

	// Circle
	public static void CircleCreate(InteropVector2f position, float radius, InteropColor fillColor, out InteropDrawableHandles handles)
	{
		EnsureMainThread();
		InteropDrawableHandles localHandles;
		s_apiTable.circleCreate(position, radius, fillColor, &localHandles);
		handles = localHandles;
	}

	public static float CircleGetRadius(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.circleGetRadius(handle);
	}

	public static void CircleSetRadius(void* handle, float radius)
	{
		EnsureMainThread();
		s_apiTable.circleSetRadius(handle, radius);
	}

	public static float CircleGetInnerRadius(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.circleGetInnerRadius(handle);
	}

	public static void CircleSetInnerRadius(void* handle, float innerRadius)
	{
		EnsureMainThread();
		s_apiTable.circleSetInnerRadius(handle, innerRadius);
	}

	public static InteropColor CircleGetFillColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.circleGetFillColor(handle);
	}

	public static void CircleSetFillColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.circleSetFillColor(handle, color);
	}

	public static InteropColor CircleGetBorderColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.circleGetBorderColor(handle);
	}

	public static void CircleSetBorderColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.circleSetBorderColor(handle, color);
	}

	public static float CircleGetBorderThickness(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.circleGetBorderThickness(handle);
	}

	public static void CircleSetBorderThickness(void* handle, float thickness)
	{
		EnsureMainThread();
		s_apiTable.circleSetBorderThickness(handle, thickness);
	}

	// Resources
	public static void* TextureResourcesGet(void* resources, string name)
	{
		EnsureMainThread();
		return WithNullTerminatedUtf8ReturnPointer(name, (pName) => s_apiTable.textureResourcesGet(resources, pName));
	}

	public static void* FontResourcesGet(void* resources, string name)
	{
		EnsureMainThread();
		return WithNullTerminatedUtf8ReturnPointer(name, (pName) => s_apiTable.fontResourcesGet(resources, pName));
	}

	public static InteropVector2f TextureGetSize(void* textureRef)
	{
		EnsureMainThread();
		return s_apiTable.textureGetSize(textureRef);
	}

	// Texturable texture
	public static void TexturableSetTexture(void* handle, void* textureRef)
	{
		EnsureMainThread();
		s_apiTable.texturableSetTexture(handle, textureRef);
	}

	// Sprite
	public static void SpriteCreate(out InteropDrawableHandles handles)
	{
		EnsureMainThread();
		InteropDrawableHandles localHandles;
		s_apiTable.spriteCreate(&localHandles);
		handles = localHandles;
	}

	public static void SpriteCreateWithTexture(void* textureRef, InteropVector2f position, out InteropDrawableHandles handles)
	{
		EnsureMainThread();
		InteropDrawableHandles localHandles;
		s_apiTable.spriteCreateWithTexture(textureRef, position, &localHandles);
		handles = localHandles;
	}

	public static void SpriteSetColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.spriteSetColor(handle, color);
	}

	public static InteropColor SpriteGetColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.spriteGetColor(handle);
	}

	public static void DrawSprite(void* renderer, void* sprite)
	{
		EnsureMainThread();
		s_apiTable.drawSprite(renderer, sprite);
	}

	// Text
	public static void TextCreate(void* fontRef, string textString, out InteropDrawableHandles handles)
	{
		EnsureMainThread();
		InteropDrawableHandles* pHandles = stackalloc InteropDrawableHandles[1];
		WithNullTerminatedUtf8(textString, (pStr) =>
		{
			s_apiTable.textCreate(fontRef, pStr, pHandles);
		});
		handles = *pHandles;
	}

	public static void TextSetFont(void* handle, void* fontRef)
	{
		EnsureMainThread();
		s_apiTable.textSetFont(handle, fontRef);
	}

	public static void TextSetColor(void* handle, InteropColor color)
	{
		EnsureMainThread();
		s_apiTable.textSetColor(handle, color);
	}

	public static InteropColor TextGetColor(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.textGetColor(handle);
	}

	public static void TextSetString(void* handle, string textString)
	{
		EnsureMainThread();
		WithNullTerminatedUtf8(textString, (pStr) =>
		{
			s_apiTable.textSetString(handle, pStr);
		});
	}

	public static InteropFloatRect TextGetLocalRect(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.textGetLocalRect(handle);
	}

	public static InteropFloatRect TextGetGlobalRect(void* handle)
	{
		EnsureMainThread();
		return s_apiTable.textGetGlobalRect(handle);
	}

	public static void DrawText(void* renderer, void* text)
	{
		EnsureMainThread();
		s_apiTable.drawText(renderer, text);
	}

	// Input
	public static bool IsKeyPressed(void* input, int key)
	{
		EnsureMainThread();
		return s_apiTable.isKeyPressed(input, key);
	}

	public static bool WasKeyJustPressed(void* input, int key)
	{
		EnsureMainThread();
		return s_apiTable.wasKeyJustPressed(input, key);
	}

	public static bool WasKeyJustReleased(void* input, int key)
	{
		EnsureMainThread();
		return s_apiTable.wasKeyJustReleased(input, key);
	}

	public static InteropSpecialKeys GetSpecialKeys(void* input)
	{
		EnsureMainThread();
		return s_apiTable.getSpecialKeys(input);
	}

	public static bool IsMouseButtonPressed(void* input, int button)
	{
		EnsureMainThread();
		return s_apiTable.isMouseButtonPressed(input, button);
	}

	public static bool WasMouseButtonJustPressed(void* input, int button)
	{
		EnsureMainThread();
		return s_apiTable.wasMouseButtonJustPressed(input, button);
	}

	public static bool WasMouseButtonJustReleased(void* input, int button)
	{
		EnsureMainThread();
		return s_apiTable.wasMouseButtonJustReleased(input, button);
	}

	public static InteropVector2f GetMousePosition(void* input)
	{
		EnsureMainThread();
		return s_apiTable.getMousePosition(input);
	}

	public static InteropVector2f GetMouseDelta(void* input)
	{
		EnsureMainThread();
		return s_apiTable.getMouseDelta(input);
	}

	public static InteropVector2f GetMouseScrollDelta(void* input)
	{
		EnsureMainThread();
		return s_apiTable.getMouseScrollDelta(input);
	}

	// Audio & Bus
	public static void AudioPlay(void* audio, string eventPath)
	{
		EnsureMainThread();
		WithNullTerminatedUtf8(eventPath, (pStr) =>
		{
			s_apiTable.audioPlay(audio, pStr);
		});
	}

	public static void* AudioGetBus(void* audio, string busName)
	{
		EnsureMainThread();
		return WithNullTerminatedUtf8ReturnPointer(busName, (pStr) =>
		{
			return s_apiTable.audioGetBus(audio, pStr);
		});
	}

	public static void BusDestroy(void* bus)
	{
		EnsureMainThread();
		s_apiTable.busDestroy(bus);
	}

	public static void BusStop(void* bus)
	{
		EnsureMainThread();
		s_apiTable.busStop(bus);
	}

	public static void BusPause(void* bus)
	{
		EnsureMainThread();
		s_apiTable.busPause(bus);
	}

	public static void BusResume(void* bus)
	{
		EnsureMainThread();
		s_apiTable.busResume(bus);
	}

	public static float BusGetVolume(void* bus)
	{
		EnsureMainThread();
		return s_apiTable.busGetVolume(bus);
	}

	public static void BusSetVolume(void* bus, float volume)
	{
		EnsureMainThread();
		s_apiTable.busSetVolume(bus, volume);
	}

	public static bool BusIsPaused(void* bus)
	{
		EnsureMainThread();
		return s_apiTable.busIsPaused(bus);
	}

	private static void WithNullTerminatedUtf8(string text, ActionWithPointer action)
	{
		int byteCount = Encoding.UTF8.GetByteCount(text);
		if (byteCount < 512)
		{
			byte* buffer = stackalloc byte[byteCount + 1];
			fixed (char* chars = text)
			{
				Encoding.UTF8.GetBytes(chars, text.Length, buffer, byteCount);
			}
			buffer[byteCount] = 0;
			action(buffer);
		}
		else
		{
			byte* buffer = (byte*)NativeMemory.Alloc((nuint)(byteCount + 1));
			try
			{
				fixed (char* chars = text)
				{
					Encoding.UTF8.GetBytes(chars, text.Length, buffer, byteCount);
				}
				buffer[byteCount] = 0;
				action(buffer);
			}
			finally
			{
				NativeMemory.Free(buffer);
			}
		}
	}

	private static void* WithNullTerminatedUtf8ReturnPointer(string text, FuncWithPointer action)
	{
		int byteCount = Encoding.UTF8.GetByteCount(text);
		if (byteCount < 512)
		{
			byte* buffer = stackalloc byte[byteCount + 1];
			fixed (char* chars = text)
			{
				Encoding.UTF8.GetBytes(chars, text.Length, buffer, byteCount);
			}
			buffer[byteCount] = 0;
			return action(buffer);
		}
		else
		{
			byte* buffer = (byte*)NativeMemory.Alloc((nuint)(byteCount + 1));
			try
			{
				fixed (char* chars = text)
				{
					Encoding.UTF8.GetBytes(chars, text.Length, buffer, byteCount);
				}
				buffer[byteCount] = 0;
				return action(buffer);
			}
			finally
			{
				NativeMemory.Free(buffer);
			}
		}
	}

	private delegate void ActionWithPointer(byte* pointer);
	private delegate void* FuncWithPointer(byte* pointer);
}
