using System;
using Orc.Internal;

namespace Orc;

public sealed unsafe class Text : Transformable, IDisposable
{
	internal void* m_objectHandle;
	private Font? m_font;
	private string m_textString;
	private bool m_isDisposed;

	internal void* NativeObjectHandle
	{
		get
		{
			ThrowIfDisposed();
			return m_objectHandle;
		}
	}

	public Text(Font font, string textString = "")
		: base(null)
	{
		m_font = font;
		m_textString = textString ?? string.Empty;
		NativeBindings.TextCreate(font != null ? font.NativeHandle : null, m_textString, out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		ScriptRuntime.RegisterWrapper(typeof(Text));
	}

	public Text(string textString)
		: base(null)
	{
		m_textString = textString ?? string.Empty;
		NativeBindings.TextCreate(null, m_textString, out InteropDrawableHandles handles);
		m_objectHandle = handles.Object;
		m_transformableHandle = handles.Transformable;
		ScriptRuntime.RegisterWrapper(typeof(Text));
	}

	public Text()
		: this(string.Empty)
	{
	}

	public Font? Font
	{
		get
		{
			ThrowIfDisposed();
			return m_font;
		}
		set
		{
			ThrowIfDisposed();
			m_font = value;
			NativeBindings.TextSetFont(m_objectHandle, value != null ? value.NativeHandle : null);
		}
	}

	public string TextString
	{
		get
		{
			ThrowIfDisposed();
			return m_textString;
		}
		set
		{
			ThrowIfDisposed();
			m_textString = value ?? string.Empty;
			NativeBindings.TextSetString(m_objectHandle, m_textString);
		}
	}

	public Color Color
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TextGetColor(m_objectHandle);
		}
		set
		{
			ThrowIfDisposed();
			NativeBindings.TextSetColor(m_objectHandle, value);
		}
	}

	public FloatRect LocalRect
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TextGetLocalRect(m_objectHandle);
		}
	}

	public FloatRect GlobalRect
	{
		get
		{
			ThrowIfDisposed();
			return NativeBindings.TextGetGlobalRect(m_objectHandle);
		}
	}

	protected override void ThrowIfDisposed()
	{
		if (m_isDisposed)
		{
			throw new ObjectDisposedException(nameof(Text));
		}
	}

	public void Dispose()
	{
		if (m_isDisposed)
		{
			return;
		}

		m_isDisposed = true;
		ScriptRuntime.UnregisterWrapper(typeof(Text));
		NativeBindings.TransformableDestroy(m_transformableHandle);
		m_objectHandle = null;
		m_transformableHandle = null;
	}
}
