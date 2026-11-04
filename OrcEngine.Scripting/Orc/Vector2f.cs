using System;
using System.Runtime.InteropServices;

namespace Orc;

[StructLayout(LayoutKind.Sequential)]
public struct Vector2f : IEquatable<Vector2f>
{
	public float X;
	public float Y;

	public static Vector2f Zero => new(0f, 0f);
	public static Vector2f One => new(1f, 1f);

	public Vector2f(float x, float y)
	{
		X = x;
		Y = y;
	}

	public Vector2f(float value)
		: this(value, value)
	{
	}

	public float Length() => MathF.Sqrt(LengthSquared());

	public float LengthSquared() => (X * X) + (Y * Y);

	public Vector2f Normalize()
	{
		float len = Length();
		return len > 0f ? this / len : Zero;
	}

	public static Vector2f operator +(Vector2f left, Vector2f right) => new(left.X + right.X, left.Y + right.Y);
	public static Vector2f operator -(Vector2f left, Vector2f right) => new(left.X - right.X, left.Y - right.Y);
	public static Vector2f operator -(Vector2f value) => new(-value.X, -value.Y);
	public static Vector2f operator *(Vector2f left, Vector2f right) => new(left.X * right.X, left.Y * right.Y);
	public static Vector2f operator *(Vector2f vector, float scalar) => new(vector.X * scalar, vector.Y * scalar);
	public static Vector2f operator *(float scalar, Vector2f vector) => new(vector.X * scalar, vector.Y * scalar);
	public static Vector2f operator /(Vector2f left, Vector2f right) => new(left.X / right.X, left.Y / right.Y);
	public static Vector2f operator /(Vector2f vector, float scalar) => new(vector.X / scalar, vector.Y / scalar);

	public static bool operator ==(Vector2f left, Vector2f right) => left.X == right.X && left.Y == right.Y;
	public static bool operator !=(Vector2f left, Vector2f right) => !(left == right);

	public bool Equals(Vector2f other) => X == other.X && Y == other.Y;

	public override bool Equals(object? obj) => obj is Vector2f other && Equals(other);

	public override int GetHashCode() => HashCode.Combine(X, Y);

	public override string ToString() => $"Vector2f({X}, {Y})";
}
