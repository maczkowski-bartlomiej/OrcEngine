using Orc.Internal;

namespace Orc;

public sealed unsafe class ScriptContext
{
	internal NativeScriptContext NativeContext { get; }

	public Camera Camera { get; }
	public Renderer Renderer { get; }
	public TextureResources TextureResources { get; }
	public FontResources FontResources { get; }
	public Input Input { get; }
	public Audio Audio { get; }

	internal ScriptContext(NativeScriptContext nativeContext)
	{
		NativeContext = nativeContext;
		Camera = new Camera(nativeContext.camera);
		Renderer = new Renderer(nativeContext.renderer);
		TextureResources = new TextureResources(nativeContext.textureResources);
		FontResources = new FontResources(nativeContext.fontResources);
		Input = new Input(nativeContext.input);
		Audio = new Audio(nativeContext.audio);
	}
}
