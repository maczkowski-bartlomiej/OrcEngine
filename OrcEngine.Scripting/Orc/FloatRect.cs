using System;
using System.Runtime.InteropServices;

namespace Orc;

[StructLayout(LayoutKind.Sequential)]
public struct FloatRect : IEquatable<FloatRect>
{
	public float Left;
	public float Top;
	public float Width;
	public float Height;

	public Vector2f Position
	{
		get => new(Left, Top);
		set
		{
			Left = value.X;
			Top = value.Y;
		}
	}

	public Vector2f Size
	{
		get => new(Width, Height);
		set
		{
			Width = value.X;
			Height = value.Y;
		}
	}

	public FloatRect(float left, float top, float width, float height)
	{
		Left = left;
		Top = top;
		Width = width;
		Height = height;
	}

	public FloatRect(Vector2f position, Vector2f size)
		: this(position.X, position.Y, size.X, size.Y)
	{
	}

	public bool Intersects(FloatRect other)
	{
		return Left < other.Left + other.Width
			&& Left + Width > other.Left
			&& Top < other.Top + other.Height
			&& Top + Height > other.Top;
	}

	public static bool operator ==(FloatRect left, FloatRect right)
	{
		return left.Left == right.Left
			&& left.Top == right.Top
			&& left.Width == right.Width
			&& left.Height == right.Height;
	}

	public static bool operator !=(FloatRect left, FloatRect right) => !(left == right);

	public bool Equals(FloatRect other)
	{
		return Left == other.Left
			&& Top == other.Top
			&& Width == other.Width
			&& Height == other.Height;
	}

	public override bool Equals(object? obj) => obj is FloatRect other && Equals(other);

	public override int GetHashCode() => HashCode.Combine(Left, Top, Width, Height);

	public override string ToString() => $"FloatRect({Left}, {Top}, {Width}, {Height})";
}
