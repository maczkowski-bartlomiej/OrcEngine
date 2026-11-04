using System;
using System.Runtime.InteropServices;

namespace Orc;

[StructLayout(LayoutKind.Sequential)]
public readonly struct SpecialKeys : IEquatable<SpecialKeys>
{
	public readonly bool Alt;
	public readonly bool Shift;
	public readonly bool System;
	public readonly bool Control;
	public readonly bool NumLock;
	public readonly bool CapsLock;

	public SpecialKeys(bool alt, bool shift, bool system, bool control, bool numLock, bool capsLock)
	{
		Alt = alt;
		Shift = shift;
		System = system;
		Control = control;
		NumLock = numLock;
		CapsLock = capsLock;
	}

	public bool Equals(SpecialKeys other)
	{
		return Alt == other.Alt &&
			Shift == other.Shift &&
			System == other.System &&
			Control == other.Control &&
			NumLock == other.NumLock &&
			CapsLock == other.CapsLock;
	}

	public override bool Equals(object? obj) => obj is SpecialKeys other && Equals(other);

	public override int GetHashCode() => HashCode.Combine(Alt, Shift, System, Control, NumLock, CapsLock);

	public static bool operator ==(SpecialKeys left, SpecialKeys right) => left.Equals(right);
	public static bool operator !=(SpecialKeys left, SpecialKeys right) => !left.Equals(right);
}
