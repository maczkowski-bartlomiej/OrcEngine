using Orc.Internal;

namespace Orc;

public abstract unsafe class Texturable : Transformable
{
	internal void* m_texturableHandle;
	private Texture? m_texture;

	internal Texturable(void* transformableHandle, void* texturableHandle)
		: base(transformableHandle)
	{
		m_texturableHandle = texturableHandle;
	}

	public Texture? Texture
	{
		get
		{
			ThrowIfDisposed();
			return m_texture;
		}
		set
		{
			ThrowIfDisposed();
			m_texture = value;
			NativeBindings.TexturableSetTexture(m_texturableHandle, value != null ? value.NativeHandle : null);
		}
	}

	public FloatRect TextureRect
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TexturableGetTextureRect(m_texturableHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TexturableSetTextureRect(m_texturableHandle, value);
		}
	}

	public FloatRect LocalRect
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TexturableGetLocalRect(m_texturableHandle);
		}
	}

	public FloatRect GlobalRect
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TexturableGetGlobalRect(m_texturableHandle);
		}
	}
}
