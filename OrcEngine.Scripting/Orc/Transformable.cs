using Orc.Internal;

namespace Orc;

public abstract unsafe class Transformable
{
	internal void* m_transformableHandle;

	internal Transformable(void* transformableHandle)
	{
		m_transformableHandle = transformableHandle;
	}

	protected abstract void ThrowIfDisposed();

	public Vector2f Position
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TransformableGetPosition(m_transformableHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TransformableSetPosition(m_transformableHandle, value);
		}
	}

	public float Rotation
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TransformableGetRotation(m_transformableHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TransformableSetRotation(m_transformableHandle, value);
		}
	}

	public Vector2f Scale
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TransformableGetScale(m_transformableHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TransformableSetScale(m_transformableHandle, value);
		}
	}

	public Vector2f Origin
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TransformableGetOrigin(m_transformableHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TransformableSetOrigin(m_transformableHandle, value);
		}
	}

	public void Move(Vector2f offset)
	{
		ThrowIfDisposed();
		NativeBindings.TransformableMove(m_transformableHandle, offset);
	}

	public void Move(float x, float y)
	{
		Move(new Vector2f(x, y));
	}

	public void Rotate(float angle)
	{
		ThrowIfDisposed();
		NativeBindings.TransformableRotate(m_transformableHandle, angle);
	}

	public void ApplyScale(Vector2f factor)
	{
		ThrowIfDisposed();
		NativeBindings.TransformableScale(m_transformableHandle, factor);
	}

	public void ApplyScale(float factor)
	{
		ApplyScale(new Vector2f(factor, factor));
	}

	public void ApplyScale(float x, float y)
	{
		ApplyScale(new Vector2f(x, y));
	}
}
