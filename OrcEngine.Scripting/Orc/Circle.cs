using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Circle : Texturable, IDisposable
{
	internal void* m_objectHandle;
	private bool m_isDisposed;

	internal void* NativeObjectHandle
	{
		get
		{
			ThrowIfDisposed();
			return m_objectHandle;
		}
	}

	public Circle(Vector2f position, float radius, Color fillColor)
		: base(null, null)
	{
		NativeBindings.CircleCreate(position, radius, fillColor, out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		m_texturableHandle = handles.Texturable;
		ScriptRuntime.RegisterWrapper(typeof(Circle));
	}

	public Circle(Vector2f position, float radius)
		: this(position, radius, Color.White)
	{
	}

	public Circle(float radius, Color fillColor)
		: this(Vector2f.Zero, radius, fillColor)
	{
	}

	public Circle(float radius)
		: this(Vector2f.Zero, radius, Color.White)
	{
	}

	public Circle()
		: this(Vector2f.Zero, 0f, Color.White)
	{
	}

	public float Radius
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.CircleGetRadius(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.CircleSetRadius(m_objectHandle, value);
		}
	}

	public float InnerRadius
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.CircleGetInnerRadius(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.CircleSetInnerRadius(m_objectHandle, value);
		}
	}

	public Color FillColor
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.CircleGetFillColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.CircleSetFillColor(m_objectHandle, value);
		}
	}

	public Color BorderColor
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.CircleGetBorderColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.CircleSetBorderColor(m_objectHandle, value);
		}
	}

	public float BorderThickness
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.CircleGetBorderThickness(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.CircleSetBorderThickness(m_objectHandle, value);
		}
	}

	protected override void ThrowIfDisposed()
	{
		if (m_isDisposed)
		{
			throw new ObjectDisposedException(nameof(Circle));
		}
	}

	public void Dispose()
	{
		if (m_isDisposed)
		{
			return;
		}

		m_isDisposed = true;
		ScriptRuntime.UnregisterWrapper(typeof(Circle));
		NativeBindings.TransformableDestroy(m_transformableHandle);
		m_objectHandle = null;
		m_transformableHandle = null;
		m_texturableHandle = null;
	}
}
