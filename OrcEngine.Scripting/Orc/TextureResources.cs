using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class TextureResources
{
	private readonly void* m_nativeHandle;

	internal TextureResources(void* nativeHandle)
	{
		m_nativeHandle = nativeHandle;
	}

	public Texture GetResource(string name)
	{
		ArgumentNullException.ThrowIfNull(name);
		void* resourcePtr = NativeBindings.TextureResourcesGet(m_nativeHandle, name);
		return new Texture(resourcePtr);
	}
}
