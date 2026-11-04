using System.Runtime.InteropServices;

namespace Orc.Internal;

[StructLayout(LayoutKind.Sequential)]
internal struct InteropVector2f
{
	public float X;
	public float Y;

	public InteropVector2f(float x, float y)
	{
		X = x;
		Y = y;
	}

	public static implicit operator InteropVector2f(Vector2f v) => new(v.X, v.Y);
	public static implicit operator Vector2f(InteropVector2f v) => new(v.X, v.Y);
}

[StructLayout(LayoutKind.Sequential)]
internal struct InteropVector3f
{
	public float X;
	public float Y;
	public float Z;

	public InteropVector3f(float x, float y, float z)
	{
		X = x;
		Y = y;
		Z = z;
	}

	public static implicit operator InteropVector3f(Vector3f v) => new(v.X, v.Y, v.Z);
	public static implicit operator Vector3f(InteropVector3f v) => new(v.X, v.Y, v.Z);
}

[StructLayout(LayoutKind.Sequential)]
internal struct InteropColor
{
	public byte R;
	public byte G;
	public byte B;
	public byte A;

	public InteropColor(byte r, byte g, byte b, byte a)
	{
		R = r;
		G = g;
		B = b;
		A = a;
	}

	public static implicit operator InteropColor(Color c) => new(c.R, c.G, c.B, c.A);
	public static implicit operator Color(InteropColor c) => new(c.R, c.G, c.B, c.A);
}

[StructLayout(LayoutKind.Sequential)]
internal struct InteropFloatRect
{
	public float Left;
	public float Top;
	public float Width;
	public float Height;

	public InteropFloatRect(float left, float top, float width, float height)
	{
		Left = left;
		Top = top;
		Width = width;
		Height = height;
	}

	public static implicit operator InteropFloatRect(FloatRect r) => new(r.Left, r.Top, r.Width, r.Height);
	public static implicit operator FloatRect(InteropFloatRect r) => new(r.Left, r.Top, r.Width, r.Height);
}

[StructLayout(LayoutKind.Sequential)]
internal struct InteropSpecialKeys
{
	public bool Alt;
	public bool Shift;
	public bool System;
	public bool Control;
	public bool NumLock;
	public bool CapsLock;

	public InteropSpecialKeys(bool alt, bool shift, bool system, bool control, bool numLock, bool capsLock)
	{
		Alt = alt;
		Shift = shift;
		System = system;
		Control = control;
		NumLock = numLock;
		CapsLock = capsLock;
	}

	public static implicit operator InteropSpecialKeys(SpecialKeys s) => new(s.Alt, s.Shift, s.System, s.Control, s.NumLock, s.CapsLock);
	public static implicit operator SpecialKeys(InteropSpecialKeys s) => new(s.Alt, s.Shift, s.System, s.Control, s.NumLock, s.CapsLock);
}

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct InteropDrawableHandles
{
	public void* Object;
	public void* Transformable;
	public void* Texturable;
}
