using System.Runtime.InteropServices;

namespace Orc.Internal;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeScriptContext
{
	public void* renderer;
	public void* input;
	public void* audio;
	public void* camera;
	public void* textureResources;
	public void* fontResources;
}
