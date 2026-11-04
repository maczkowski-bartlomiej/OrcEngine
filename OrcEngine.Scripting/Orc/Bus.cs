using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Bus : IDisposable
{
	private void* m_handle;
	private bool m_isDisposed;

	internal Bus(void* handle)
	{
		m_handle = handle;
		ScriptRuntime.RegisterWrapper(typeof(Bus));
	}

	public void Stop()
	{
		ThrowIfDisposed();
		NativeBindings.BusStop(m_handle);
	}

	public void Pause()
	{
		ThrowIfDisposed();
		NativeBindings.BusPause(m_handle);
	}

	public void Resume()
	{
		ThrowIfDisposed();
		NativeBindings.BusResume(m_handle);
	}

	public float Volume
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.BusGetVolume(m_handle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.BusSetVolume(m_handle, value);
		}
	}

	public bool IsPaused
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.BusIsPaused(m_handle);
		}
	}

	private void ThrowIfDisposed()
	{
		if (m_isDisposed)
		{
			throw new ObjectDisposedException(nameof(Bus));
		}
	}

	public void Dispose()
	{
		if (m_isDisposed)
		{
			return;
		}

		m_isDisposed = true;
		ScriptRuntime.UnregisterWrapper(typeof(Bus));
		NativeBindings.BusDestroy(m_handle);
		m_handle = null;
	}
}
