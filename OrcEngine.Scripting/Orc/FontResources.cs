using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class FontResources
{
	private readonly void* m_nativeHandle;

	internal FontResources(void* nativeHandle)
	{
		m_nativeHandle = nativeHandle;
	}

	public Font GetResource(string name)
	{
		ArgumentNullException.ThrowIfNull(name);
		void* resourcePtr = NativeBindings.FontResourcesGet(m_nativeHandle, name);
		return new Font(resourcePtr);
	}
}
