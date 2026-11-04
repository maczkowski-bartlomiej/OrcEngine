using System.Runtime.InteropServices;

namespace Orc.Internal;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct ManagedLifecycleTable
{
	public uint structSize;
	public delegate* unmanaged[Cdecl]<byte*, void> loadScriptAssembly;
	public delegate* unmanaged[Cdecl]<byte*, NativeScriptContext*, void*> createScript;
	public delegate* unmanaged[Cdecl]<void*, void> destroyScript;
	public delegate* unmanaged[Cdecl]<void*, void> onAttach;
	public delegate* unmanaged[Cdecl]<void*, void> onDetach;
	public delegate* unmanaged[Cdecl]<void*, float, void> onUpdate;
	public delegate* unmanaged[Cdecl]<void*, void> onRender;
	public delegate* unmanaged[Cdecl]<void> verifyShutdown;
}
