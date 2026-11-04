using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.Loader;
using System.Text;

namespace Orc.Internal;

internal static unsafe class ScriptRuntime
{
	private static Assembly? s_scriptAssembly;
	private static int s_liveScriptCount;
	private static readonly Dictionary<string, int> s_liveWrappers = new();

	internal static Assembly? ScriptAssembly => s_scriptAssembly;

	internal static void RegisterWrapper(string typeName)
	{
		NativeBindings.EnsureMainThread();
		ref int count = ref CollectionsMarshal.GetValueRefOrAddDefault(s_liveWrappers, typeName, out _);
		count++;
	}

	internal static void RegisterWrapper(Type type)
	{
		RegisterWrapper(type.Name);
	}

	internal static void UnregisterWrapper(string typeName)
	{
		NativeBindings.EnsureMainThread();
		ref int count = ref CollectionsMarshal.GetValueRefOrNullRef(s_liveWrappers, typeName);
		if (!Unsafe.IsNullRef(ref count))
		{
			count--;
		}
	}

	internal static void UnregisterWrapper(Type type)
	{
		UnregisterWrapper(type.Name);
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void Initialize(NativeApiTable* apiTable, ManagedLifecycleTable* outLifecycleTable)
	{
		try
		{
			if (apiTable == null || apiTable->structSize != (uint)sizeof(NativeApiTable))
			{
				throw new InvalidOperationException($"NativeApiTable structSize mismatch or null pointer. Expected {sizeof(NativeApiTable)}, got {(apiTable != null ? apiTable->structSize : 0)}.");
			}

			if (outLifecycleTable == null)
			{
				throw new ArgumentNullException(nameof(outLifecycleTable));
			}

			int mainThreadId = Environment.CurrentManagedThreadId;
			NativeBindings.Initialize(apiTable, mainThreadId);

			outLifecycleTable->structSize = (uint)sizeof(ManagedLifecycleTable);
			outLifecycleTable->loadScriptAssembly = &LoadScriptAssembly;
			outLifecycleTable->createScript = &CreateScript;
			outLifecycleTable->destroyScript = &DestroyScript;
			outLifecycleTable->onAttach = &OnAttach;
			outLifecycleTable->onDetach = &OnDetach;
			outLifecycleTable->onUpdate = &OnUpdate;
			outLifecycleTable->onRender = &OnRender;
			outLifecycleTable->verifyShutdown = &VerifyShutdown;

			Logger.Info("Scripting: managed runtime initialized");
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void LoadScriptAssembly(byte* assemblyPathUtf8)
	{
		try
		{
			NativeBindings.EnsureMainThread();

			if (assemblyPathUtf8 == null)
			{
				throw new ArgumentNullException(nameof(assemblyPathUtf8));
			}

			string assemblyPath = Marshal.PtrToStringUTF8((IntPtr)assemblyPathUtf8)
				?? throw new ArgumentException("Failed to decode assembly path UTF-8 string.", nameof(assemblyPathUtf8));

			if (!File.Exists(assemblyPath))
			{
				throw new FileNotFoundException($"Script assembly file not found: {assemblyPath}", assemblyPath);
			}

			string fullPath = Path.GetFullPath(assemblyPath);
			s_scriptAssembly = AssemblyLoadContext.Default.LoadFromAssemblyPath(fullPath);
			if (s_scriptAssembly == null)
			{
				throw new InvalidOperationException($"AssemblyLoadContext.Default failed to load assembly at: {fullPath}");
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void* CreateScript(byte* typeNameUtf8, NativeScriptContext* context)
	{
		try
		{
			NativeBindings.EnsureMainThread();

			if (typeNameUtf8 == null)
			{
				throw new ArgumentNullException(nameof(typeNameUtf8));
			}
			if (context == null)
			{
				throw new ArgumentNullException(nameof(context));
			}
			if (s_scriptAssembly == null)
			{
				throw new InvalidOperationException("Cannot create script: no script assembly has been loaded.");
			}

			string typeName = Marshal.PtrToStringUTF8((IntPtr)typeNameUtf8)
				?? throw new ArgumentException("Failed to decode script type name UTF-8 string.", nameof(typeNameUtf8));

			Type? scriptType = s_scriptAssembly.GetType(typeName);
			if (scriptType == null)
			{
				throw new TypeLoadException($"Script type '{typeName}' was not found in assembly '{s_scriptAssembly.FullName}'.");
			}

			if (scriptType.IsAbstract || !typeof(Script).IsAssignableFrom(scriptType))
			{
				throw new InvalidOperationException($"Type '{typeName}' is either abstract or does not derive from Orc.Script.");
			}

			ScriptContext scriptContext = new(*context);
			Script.PendingContext = scriptContext;
			Script scriptInstance;
			try
			{
				scriptInstance = (Script)(Activator.CreateInstance(scriptType)
					?? throw new InvalidOperationException($"Failed to instantiate script '{typeName}'."));
			}
			finally
			{
				Script.PendingContext = null;
			}

			s_liveScriptCount++;
			GCHandle handle = GCHandle.Alloc(scriptInstance, GCHandleType.Normal);
			return (void*)GCHandle.ToIntPtr(handle);
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
			return null;
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void DestroyScript(void* scriptHandle)
	{
		try
		{
			NativeBindings.EnsureMainThread();
			if (scriptHandle == null)
			{
				return;
			}

			GCHandle handle = GCHandle.FromIntPtr((IntPtr)scriptHandle);
			if (handle.Target is Script script)
			{
				try
				{
					script.OnDestroy();
				}
				finally
				{
					handle.Free();
					s_liveScriptCount--;
				}
			}
			else
			{
				handle.Free();
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void OnAttach(void* scriptHandle)
	{
		try
		{
			NativeBindings.EnsureMainThread();
			if (scriptHandle == null)
			{
				return;
			}

			GCHandle handle = GCHandle.FromIntPtr((IntPtr)scriptHandle);
			if (handle.Target is Script script)
			{
				script.OnAttach();
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void OnDetach(void* scriptHandle)
	{
		try
		{
			NativeBindings.EnsureMainThread();
			if (scriptHandle == null)
			{
				return;
			}

			GCHandle handle = GCHandle.FromIntPtr((IntPtr)scriptHandle);
			if (handle.Target is Script script)
			{
				script.OnDetach();
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void OnUpdate(void* scriptHandle, float deltaTime)
	{
		try
		{
			NativeBindings.EnsureMainThread();
			if (scriptHandle == null)
			{
				return;
			}

			GCHandle handle = GCHandle.FromIntPtr((IntPtr)scriptHandle);
			if (handle.Target is Script script)
			{
				script.OnUpdate(deltaTime);
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void OnRender(void* scriptHandle)
	{
		try
		{
			NativeBindings.EnsureMainThread();
			if (scriptHandle == null)
			{
				return;
			}

			GCHandle handle = GCHandle.FromIntPtr((IntPtr)scriptHandle);
			if (handle.Target is Script script)
			{
				script.OnRender();
			}
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}

	[UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
	public static void VerifyShutdown()
	{
		try
		{
			NativeBindings.EnsureMainThread();

			int leakedWrappersCount = 0;
			StringBuilder sb = new();
			if (s_liveScriptCount > 0)
			{
				sb.Append($"\n\tOrc.Script: {s_liveScriptCount} surviving instance(s)");
			}

			foreach (var (typeName, count) in s_liveWrappers)
			{
				if (count > 0)
				{
					leakedWrappersCount += count;
					sb.Append($"\n\t{typeName}: {count} surviving instance(s)");
				}
			}

			if (s_liveScriptCount > 0 || leakedWrappersCount > 0)
			{
				NativeBindings.Fatal($"Scripting shutdown leak check failed with active instances:{sb}");
			}

			Logger.Info("Scripting: shutdown verified");
		}
		catch (Exception exception)
		{
			NativeBindings.Fatal(exception.ToString());
		}
	}
}
