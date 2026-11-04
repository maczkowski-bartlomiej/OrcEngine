using Orc.Internal;

namespace Orc;

public sealed unsafe class Input
{
	private readonly void* m_handle;

	internal Input(void* handle)
	{
		m_handle = handle;
	}

	public bool IsKeyPressed(Key key) => NativeBindings.IsKeyPressed(m_handle, (int)key);
	public bool WasKeyJustPressed(Key key) => NativeBindings.WasKeyJustPressed(m_handle, (int)key);
	public bool WasKeyJustReleased(Key key) => NativeBindings.WasKeyJustReleased(m_handle, (int)key);

	public SpecialKeys SpecialKeys => NativeBindings.GetSpecialKeys(m_handle);

	public bool IsMouseButtonPressed(MouseButton button) => NativeBindings.IsMouseButtonPressed(m_handle, (int)button);
	public bool WasMouseButtonJustPressed(MouseButton button) => NativeBindings.WasMouseButtonJustPressed(m_handle, (int)button);
	public bool WasMouseButtonJustReleased(MouseButton button) => NativeBindings.WasMouseButtonJustReleased(m_handle, (int)button);

	public Vector2f MousePosition => NativeBindings.GetMousePosition(m_handle);
	public Vector2f MouseDelta => NativeBindings.GetMouseDelta(m_handle);
	public Vector2f MouseScrollDelta => NativeBindings.GetMouseScrollDelta(m_handle);
}
