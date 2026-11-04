using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Audio
{
	private readonly void* m_handle;

	internal Audio(void* handle)
	{
		m_handle = handle;
	}

	public void Play(string eventPath)
	{
		ArgumentNullException.ThrowIfNull(eventPath);
		NativeBindings.AudioPlay(m_handle, eventPath);
	}

	public Bus GetBus(string busName)
	{
		ArgumentNullException.ThrowIfNull(busName);
		void* busHandle = NativeBindings.AudioGetBus(m_handle, busName);
		return new Bus(busHandle);
	}
}
