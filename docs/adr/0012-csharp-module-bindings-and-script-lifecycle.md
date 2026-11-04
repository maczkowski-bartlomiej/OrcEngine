# 0012: C# Module Bindings, Native Interop Seam & Script Lifecycle

## Context & Problem Statement

OrcEngine embeds the .NET 10 CoreCLR runtime via `hostfxr` (ADR 0008). While ADR 0008 established native hosting and entry point lookup via `load_assembly_and_get_function_pointer`, it left the engine with only a bootstrap `Hello` call. Expanding C# into an engine scripting solution requires solving managed assembly topology, static library interop without symbol exports, type identity across consumer assemblies, and fail-fast exception propagation.

Specifically:
1. **Assembly Topology & Load Context**: If interop glue is placed in an intermediate `OrcEngine.ScriptingGlue` project, or if the consumer game assembly (`TestProject.Scripts`) is loaded into an isolated `AssemblyLoadContext`, type identity splits (`Orc.Script` in one context != `Orc.Script` in another) and the consumer binds to an uninitialized native function table.
2. **Static Library Seam**: `OrcEngine` is compiled as a static library linked into `TestProject`. Traditional `[DllImport]` / `[LibraryImport]` P/Invoke calls would require dynamic exports or custom resolvers. Furthermore, struct returns and boolean sizes differ across platform ABIs (MSVC x64 vs. SysV x64).
3. **Fail-Fast Crash Contract**: ADR 0009 requires that errors terminate the process immediately. Unhandled exceptions escaping managed code or thread boundary violations must abort the process instead of being caught or ignored.

## Decision

We establish the C# interop architecture based on the following decisions:

1. **Single Managed SDK Assembly (`OrcEngine.Scripting`) + Consumer Assembly (`TestProject.Scripts`) in One Load Context**:
   - `OrcEngine.Scripting` is the sole Engine C# SDK. Public APIs live in `namespace Orc`, while internal glue live in `namespace Orc.Internal` with `internal` visibility.
   - `TestProject.Scripts` is a separate consumer project referencing `OrcEngine.Scripting`.
   - Both assemblies are loaded into the default `AssemblyLoadContext`: `Scripting` uses `hdt_load_assembly` + `hdt_get_function_pointer` to load `OrcEngine.Scripting.dll` and invoke `Orc.Internal.ScriptRuntime.Initialize`, which then loads the consumer assembly specified by `Config::scriptAssemblyPath` via `AssemblyLoadContext.Default.LoadFromAssemblyPath`. This ensures single type identity and a single initialized native function table.

2. **Bidirectional Size-Validated Function Pointer Tables (`NativeApiTable` & `ManagedLifecycleTable`)**:
   - Unmanaged function pointer tables replace P/Invoke: C++ passes `NativeApiTable` to C#, and C# returns `ManagedLifecycleTable` to C++.
   - Both structs start with `uint32_t structSize`, validated with `static_assert`s on C++ and runtime size assertions on both sides to prevent table drift.
   - Native glue functions are static functions in an anonymous namespace in private `OrcEngine/source/Orc/Script/` sources (C++ linkage, avoiding MSVC C4190).

3. **POD Interop Mirror Structs, `InteropDrawableHandles` & `DisableRuntimeMarshalling`**:
   - Complex types (`glm` vectors, `orc::Color`, `orc::Rect`) are never passed by value across the unmanaged seam due to ABI differences on MSVC x64.
   - A private header (`ScriptInterop.hpp`) defines POD mirror structs (`InteropVector2f`, `InteropVector3f`, `InteropColor`, `InteropFloatRect`, `InteropSpecialKeys`) verified with `static_assert(std::is_trivial_v<T>)` and `static_assert(std::is_standard_layout_v<T>)`.
   - Polymorphic drawables return `InteropDrawableHandles { void* object; Transformable* transformable; Texturable* texturable; }` populated via real C++ upcasts (`static_cast`). C# dispatches shared transformation/texture operations and `transformableDestroy` through typed base pointers, ensuring C++ never casts `void*` directly to a base class.
   - `OrcEngine.Scripting` specifies `[assembly: DisableRuntimeMarshalling]`, guaranteeing 1-byte `bool` representation and zero marshaling overhead.

4. **Fail-Fast Exception & Thread Safety Routing**:
   - `NativeApiTable` provides `fatal(const char* message)` backed by `ORC_FATAL("{}", message)`.
   - Every `[UnmanagedCallersOnly]` entry point wraps its body in `try { ... } catch (Exception exception) { NativeBindings.Fatal(exception.ToString()); }`.
   - `ScriptRuntime` captures the main managed thread ID at initialization; any subsequent call across `NativeBindings` from a background thread immediately triggers fail-fast termination.

5. **Diagnostic Logging Across the Seam**:
   - `Orc.Logger` forwards source location metadata (`[CallerFilePath]`, `[CallerLineNumber]`, `[CallerMemberName]`) through `NativeApiTable.log` to a raw `orc::Logger::log` overload, preserving source transparency in engine log files.

6. **Script Lifecycle, `[ThreadStatic]` Ambient Context & RAII Ownership**:
   - `Orc.Script` is the abstract base class for consumer scripts. Scripts declare a parameterless constructor. During instantiation (`ScriptRuntime.CreateScript`), the native layer's `NativeScriptContext` is staged into a `[ThreadStatic]` slot (`Script.s_pendingContext`), read by the `Script` base constructor into `Context`, and cleared immediately to prevent leaking stale context.
   - Native `GameLayer` owns attached scripts in `std::vector<orc::Script>`, where `orc::Script` is a move-only RAII handle managing an allocated managed `GCHandle`.
   - Dispatch flows: `attachScripts()` invokes `OnAttach()`, `detachScripts()` invokes `OnDetach()`, `updateScripts(float)` invokes `OnUpdate(float)`, and `renderScripts()` automatically opens an active Scene Scope (`renderer.beginScene(m_camera)` ... `renderer.endScene()`) before invoking `OnRender()`.
   - `Renderer::beginScene` asserts `!m_isSceneActive` to guarantee scenes are strictly single-scope and non-nested.
   - Script destruction invokes `OnDestroy()` before freeing the managed `GCHandle`.

7. **Native Wrapper Registry & Graceful Shutdown Verification**:
   - Managed wrappers holding unmanaged native pointers register with `ScriptRuntime` via `RegisterWrapper` and `UnregisterWrapper`.
   - When the engine shuts down (`Engine::~Engine`), all game layers are cleared (destroying all attached `orc::Script` handles and invoking `OnDestroy()`), followed by `Scripting::verifyShutdown()`.
   - `VerifyShutdown` verifies that zero scripts remain alive (`s_liveScriptCount == 0`) and zero native wrappers remain active in the registry. Any dangling managed object or unreleased native wrapper triggers fail-fast termination.

8. **Resource Handles & Future `ResourceLoader` Address Stability**:
   - Resource lookups (`Context.TextureResources.GetResource`, `Context.FontResources.GetResource`) return non-owning pointer references (`const Ref<T>*`) pointing directly into persistent engine storage (`Resources<T>::m_resources`, `std::unordered_map` bucket nodes).
   - These pointers remain valid and address-stable until `Resources::clear()` (which runs after `verifyShutdown`).
   - *Future Architectural Direction*: Any future refactoring toward a decoupled `ResourceLoader` subsystem must preserve this pointer/address-stability invariant or provide an equivalent handle-stability guarantee so that long-lived managed `Texture` and `Font` wrapper references remain valid throughout script lifecycles without incurring heap allocation or GC tracking.

9. **Input Subsystem Snapshot Interop**:
   - `orc::Input` state snapshots are exposed to C# via `Context.Input`.
   - `Orc.Key` and `Orc.MouseButton` enums mirror native `orc::Keyboard::Key` and `orc::Mouse::Button` with explicit numeric values.
   - The native interop layer guards enum alignment via `static_assert` on the last enumerator of each enum (`Backspace == 117`, `Extra5 == 7`) to prevent drift.
   - Modifier keys are passed as a blittable 6-byte struct (`InteropSpecialKeys` / `SpecialKeys`).
   - Mouse position, per-frame delta, and scroll wheel delta are exposed directly as `Vector2f` structs.

10. **Audio & Bus Lifetime Management**:
    - `orc::Audio` is exposed via `Context.Audio.Play(eventPath)` and `Context.Audio.GetBus(busName)`.
    - Dynamic bus lookup allocates an `orc::Bus` wrapper whose ownership is transferred across the interop seam to a managed `Orc.Bus` class.
    - `Orc.Bus` implements `IDisposable` (without finalizer, per engine standards), registers in the `ScriptRuntime` live-wrapper registry upon construction, and unregisters upon `Dispose()`, deleting the native `orc::Bus` through `busDestroy`.

## Status

Accepted.

## Consequences

- The C# build is strictly enforced with zero warnings, nullable checks, and code style validation at build time.
- Static linking of `OrcEngine` is preserved with zero symbol exports or DLL import tables.
- The single default `AssemblyLoadContext` guarantees unified type identity across SDK and consumer assemblies.
- Any unhandled managed exception, invalid assembly path, or off-main-thread engine call aborts immediately via the fail-fast crash contract.
- Script attachment and detachment are fully synchronized with GameLayer transitions (`setActiveLayer`, layer pop/push).
- Engine shutdown guarantees complete managed teardown and leak detection before CLR shutdown.

