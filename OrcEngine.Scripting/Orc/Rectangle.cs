using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Rectangle : Texturable, IDisposable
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

	public Rectangle(Vector2f position, Vector2f size, Color fillColor)
		: base(null, null)
	{
		NativeBindings.RectangleCreate(position, size, fillColor, out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		m_texturableHandle = handles.Texturable;
		ScriptRuntime.RegisterWrapper(typeof(Rectangle));
	}

	public Rectangle(Vector2f position, Vector2f size)
		: this(position, size, Color.White)
	{
	}

	public Rectangle(Vector2f size, Color fillColor)
		: this(Vector2f.Zero, size, fillColor)
	{
	}

	public Rectangle(Vector2f size)
		: this(Vector2f.Zero, size, Color.White)
	{
	}

	public Rectangle()
		: this(Vector2f.Zero, Vector2f.Zero, Color.White)
	{
	}

	public Vector2f Size
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.RectangleGetSize(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.RectangleSetSize(m_objectHandle, value);
		}
	}

	public Color FillColor
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.RectangleGetFillColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.RectangleSetFillColor(m_objectHandle, value);
		}
	}

	public Color BorderColor
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.RectangleGetBorderColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.RectangleSetBorderColor(m_objectHandle, value);
		}
	}

	public float BorderThickness
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.RectangleGetBorderThickness(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.RectangleSetBorderThickness(m_objectHandle, value);
		}
	}

	protected override void ThrowIfDisposed()
	{
		if (m_isDisposed)
		{
			throw new ObjectDisposedException(nameof(Rectangle));
		}
	}

	public void Dispose()
	{
		if (m_isDisposed)
		{
			return;
		}

		m_isDisposed = true;
		ScriptRuntime.UnregisterWrapper(typeof(Rectangle));
		NativeBindings.TransformableDestroy(m_transformableHandle);
		m_objectHandle = null;
		m_transformableHandle = null;
		m_texturableHandle = null;
	}
}
