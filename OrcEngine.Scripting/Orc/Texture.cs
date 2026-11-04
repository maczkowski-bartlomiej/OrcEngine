using Orc.Internal;

namespace Orc;

public sealed unsafe class Texture
{
	internal void* NativeHandle { get; }

	internal Texture(void* nativeHandle)
	{
		NativeHandle = nativeHandle;
	}

	public float Width => Size.X;

	public float Height => Size.Y;

	public Vector2f Size => NativeBindings.TextureGetSize(NativeHandle);
}
