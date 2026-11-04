using System;
using System.Runtime.InteropServices;

namespace Orc;

[StructLayout(LayoutKind.Sequential)]
public struct Vector3f : IEquatable<Vector3f>
{
	public float X;
	public float Y;
	public float Z;

	public static Vector3f Zero => new(0f, 0f, 0f);
	public static Vector3f One => new(1f, 1f, 1f);

	public Vector3f(float x, float y, float z)
	{
		X = x;
		Y = y;
		Z = z;
	}

	public Vector3f(float value)
		: this(value, value, value)
	{
	}

	public float Length() => MathF.Sqrt(LengthSquared());

	public float LengthSquared() => (X * X) + (Y * Y) + (Z * Z);

	public Vector3f Normalize()
	{
		float len = Length();
		return len > 0f ? this / len : Zero;
	}

	public static Vector3f operator +(Vector3f left, Vector3f right) => new(left.X + right.X, left.Y + right.Y, left.Z + right.Z);
	public static Vector3f operator -(Vector3f left, Vector3f right) => new(left.X - right.X, left.Y - right.Y, left.Z - right.Z);
	public static Vector3f operator -(Vector3f value) => new(-value.X, -value.Y, -value.Z);
	public static Vector3f operator *(Vector3f left, Vector3f right) => new(left.X * right.X, left.Y * right.Y, left.Z * right.Z);
	public static Vector3f operator *(Vector3f vector, float scalar) => new(vector.X * scalar, vector.Y * scalar, vector.Z * scalar);
	public static Vector3f operator *(float scalar, Vector3f vector) => new(vector.X * scalar, vector.Y * scalar, vector.Z * scalar);
	public static Vector3f operator /(Vector3f left, Vector3f right) => new(left.X / right.X, left.Y / right.Y, left.Z / right.Z);
	public static Vector3f operator /(Vector3f vector, float scalar) => new(vector.X / scalar, vector.Y / scalar, vector.Z / scalar);

	public static bool operator ==(Vector3f left, Vector3f right) => left.X == right.X && left.Y == right.Y && left.Z == right.Z;
	public static bool operator !=(Vector3f left, Vector3f right) => !(left == right);

	public bool Equals(Vector3f other) => X == other.X && Y == other.Y && Z == other.Z;

	public override bool Equals(object? obj) => obj is Vector3f other && Equals(other);

	public override int GetHashCode() => HashCode.Combine(X, Y, Z);

	public override string ToString() => $"Vector3f({X}, {Y}, {Z})";
}
