namespace Orc;

public abstract class Script
{
	[ThreadStatic]
	private static ScriptContext? s_pendingContext;

	internal static ScriptContext? PendingContext
	{
		get => s_pendingContext;
		set => s_pendingContext = value;
	}

	protected ScriptContext Context { get; }

	protected Script()
	{
		Context = s_pendingContext ?? throw new InvalidOperationException(
			"Orc.Script cannot be instantiated directly via new. It must be created by the engine via GameLayer.addScript.");
	}

	public virtual void OnAttach()
	{
	}

	public virtual void OnDetach()
	{
	}

	public virtual void OnUpdate(float deltaTime)
	{
	}

	public virtual void OnRender()
	{
	}

	public virtual void OnDestroy()
	{
	}
}
