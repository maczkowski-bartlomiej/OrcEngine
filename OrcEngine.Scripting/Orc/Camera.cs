using Orc.Internal;

namespace Orc;

public sealed unsafe class Camera
{
	private readonly void* m_nativeHandle;

	internal Camera(void* nativeHandle)
	{
		m_nativeHandle = nativeHandle;
	}

	public Vector2f Position
	{
		get => NativeBindings.CameraGetPosition(m_nativeHandle);
		set => NativeBindings.CameraSetPosition(m_nativeHandle, value);
	}

	public float Rotation
	{
		get => NativeBindings.CameraGetRotation(m_nativeHandle);
		set => NativeBindings.CameraSetRotation(m_nativeHandle, value);
	}

	public float Zoom
	{
		get => NativeBindings.CameraGetZoom(m_nativeHandle);
		set => NativeBindings.CameraSetZoom(m_nativeHandle, value);
	}

	public void Move(Vector2f offset)
	{
		NativeBindings.CameraMove(m_nativeHandle, offset);
	}

	public void Move(float x, float y)
	{
		Move(new Vector2f(x, y));
	}

	public void Rotate(float angle)
	{
		NativeBindings.CameraRotate(m_nativeHandle, angle);
	}

	public void ApplyZoom(float factor)
	{
		NativeBindings.CameraZoom(m_nativeHandle, factor);
	}
}
