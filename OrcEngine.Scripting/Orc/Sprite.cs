using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Sprite : Texturable, IDisposable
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

	public Sprite(Texture texture, Vector2f position)
		: base(null, null)
	{
		ArgumentNullException.ThrowIfNull(texture);
		NativeBindings.SpriteCreateWithTexture(texture.NativeHandle, position, out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		m_texturableHandle = handles.Texturable;
		Texture = texture;
		ScriptRuntime.RegisterWrapper(typeof(Sprite));
	}

	public Sprite(Texture texture)
		: this(texture, Vector2f.Zero)
	{
	}

	public Sprite()
		: base(null, null)
	{
		NativeBindings.SpriteCreate(out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		m_texturableHandle = handles.Texturable;
		ScriptRuntime.RegisterWrapper(typeof(Sprite));
	}

	public Color Color
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.SpriteGetColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.SpriteSetColor(m_objectHandle, value);
		}
	}

	protected override void ThrowIfDisposed()
	{
		if (m_isDisposed)
		{
			throw new ObjectDisposedException(nameof(Sprite));
		}
	}

	public void Dispose()
	{
		if (m_isDisposed)
		{
			return;
		}

		m_isDisposed = true;
		ScriptRuntime.UnregisterWrapper(typeof(Sprite));
		NativeBindings.TransformableDestroy(m_transformableHandle);
		m_objectHandle = null;
		m_transformableHandle = null;
		m_texturableHandle = null;
	}
}
