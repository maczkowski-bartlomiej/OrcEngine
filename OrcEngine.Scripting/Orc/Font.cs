namespace Orc;

public sealed unsafe class Font
{
	internal void* NativeHandle { get; }

	internal Font(void* nativeHandle)
	{
		NativeHandle = nativeHandle;
	}
}
