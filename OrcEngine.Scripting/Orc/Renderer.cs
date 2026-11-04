using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Renderer
{
	private readonly void* m_nativeHandle;

	internal Renderer(void* nativeHandle)
	{
		m_nativeHandle = nativeHandle;
	}

	public void SetClearColor(Color color)
	{
		NativeBindings.SetClearColor(m_nativeHandle, color);
	}

	public void Draw(Sprite sprite)
	{
		ArgumentNullException.ThrowIfNull(sprite);
		NativeBindings.DrawSprite(m_nativeHandle, sprite.NativeObjectHandle);
	}

	public void Draw(Rectangle rectangle)
	{
		ArgumentNullException.ThrowIfNull(rectangle);
		NativeBindings.DrawRectangle(m_nativeHandle, rectangle.NativeObjectHandle);
	}

	public void Draw(Circle circle)
	{
		ArgumentNullException.ThrowIfNull(circle);
		NativeBindings.DrawCircle(m_nativeHandle, circle.NativeObjectHandle);
	}

	public void Draw(Text text)
	{
		ArgumentNullException.ThrowIfNull(text);
		NativeBindings.DrawText(m_nativeHandle, text.NativeObjectHandle);
	}

	public void DrawLine(Vector2f start, Vector2f end, Color color, float thickness = 1f)
	{
		NativeBindings.DrawLine2D(m_nativeHandle, start, end, color, thickness);
	}

	public void DrawLine(Vector3f start, Vector3f end, Color color, float thickness = 1f)
	{
		NativeBindings.DrawLine3D(m_nativeHandle, start, end, color, thickness);
	}
}
