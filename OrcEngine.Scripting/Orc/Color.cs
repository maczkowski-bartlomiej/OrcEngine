using System;
using System.Runtime.InteropServices;

namespace Orc;

[StructLayout(LayoutKind.Sequential)]
public struct Color : IEquatable<Color>
{
	public byte R;
	public byte G;
	public byte B;
	public byte A;

	public static Color White => new(255, 255, 255, 255);
	public static Color Black => new(0, 0, 0, 255);
	public static Color Red => new(255, 0, 0, 255);
	public static Color Green => new(0, 255, 0, 255);
	public static Color Blue => new(0, 0, 255, 255);
	public static Color Yellow => new(255, 255, 0, 255);
	public static Color Magenta => new(255, 0, 255, 255);
	public static Color Cyan => new(0, 255, 255, 255);
	public static Color Transparent => new(0, 0, 0, 0);

	public Color()
		: this(255, 255, 255, 255)
	{
	}

	public Color(byte r)
		: this(r, 255, 255, 255)
	{
	}

	public Color(byte r, byte g, byte b, byte a = 255)
	{
		R = r;
		G = g;
		B = b;
		A = a;
	}

	public static bool operator ==(Color left, Color right) => left.R == right.R && left.G == right.G && left.B == right.B && left.A == right.A;
	public static bool operator !=(Color left, Color right) => !(left == right);

	public bool Equals(Color other) => R == other.R && G == other.G && B == other.B && A == other.A;

	public override bool Equals(object? obj) => obj is Color other && Equals(other);

	public override int GetHashCode() => HashCode.Combine(R, G, B, A);

	public override string ToString() => $"Color({R}, {G}, {B}, {A})";
}
