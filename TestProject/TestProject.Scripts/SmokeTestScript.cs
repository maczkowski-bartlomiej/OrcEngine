using Orc;

namespace TestProject.Scripts;

public class SmokeTestScript : Orc.Script
{
	private bool m_loggedLifecycle;

	public override void OnUpdate(float deltaTime)
	{
		// Query keyboard and mouse state without needing input
		_ = Context.Input.IsKeyPressed(Key.Space);
		_ = Context.Input.WasKeyJustPressed(Key.Enter);
		_ = Context.Input.WasKeyJustReleased(Key.Escape);
		_ = Context.Input.SpecialKeys;
		_ = Context.Input.IsMouseButtonPressed(MouseButton.Left);
		_ = Context.Input.WasMouseButtonJustPressed(MouseButton.Right);
		_ = Context.Input.WasMouseButtonJustReleased(MouseButton.Scroll);
		_ = Context.Input.MousePosition;
		_ = Context.Input.MouseDelta;
		_ = Context.Input.MouseScrollDelta;

		// Get and read a Bus without audible playback, then dispose it
		using (Bus bus = Context.Audio.GetBus("bus:/"))
		{
			_ = bus.Volume;
			_ = bus.IsPaused;
		}
	}

	public override void OnRender()
	{
		// Mutate and restore Context.Camera
		Vector2f originalPos = Context.Camera.Position;
		float originalZoom = Context.Camera.Zoom;
		float originalRot = Context.Camera.Rotation;

		Context.Camera.Move(new Vector2f(5f, 5f));
		Context.Camera.Rotate(10f);
		Context.Camera.ApplyZoom(1.1f);

		Context.Camera.Position = originalPos;
		Context.Camera.Rotation = originalRot;
		Context.Camera.Zoom = originalZoom;

		// Create, transform, draw, and dispose Rectangle in small corner region
		using (var rect = new Rectangle(new Vector2f(10f, 10f), new Vector2f(30f, 30f), Color.Red))
		{
			rect.BorderColor = Color.Yellow;
			rect.BorderThickness = 2f;
			rect.Move(2f, 2f);
			rect.Rotate(5f);
			rect.ApplyScale(1.05f);
			Context.Renderer.Draw(rect);
		}

		// Create, transform, draw, and dispose Circle in small corner region
		using (var circle = new Circle(new Vector2f(50f, 50f), 15f, Color.Blue))
		{
			circle.BorderColor = Color.Green;
			circle.BorderThickness = 1.5f;
			circle.InnerRadius = 5f;
			circle.Move(1f, 1f);
			circle.Rotate(2f);
			Context.Renderer.Draw(circle);
		}

		// Look up resources and create, draw, and dispose Sprite and Text
		Texture texture = Context.TextureResources.GetResource("small_texture");
		using (var sprite = new Sprite(texture, new Vector2f(70f, 10f)))
		{
			sprite.Color = Color.White;
			sprite.Move(1f, 1f);
			Context.Renderer.Draw(sprite);
		}

		Font font = Context.FontResources.GetResource("arial_font");
		using (var text = new Text(font, "Smokeasd Tesasdaasdasdsdt"))
		{
			text.Color = Color.Green;
			text.Position = new Vector2f(10f, 70f);
			text.Move(1f, 1f);
			Context.Renderer.Draw(text);
		}

		// Draw line
		Context.Renderer.DrawLine(new Vector2f(10f, 10f), new Vector2f(60f, 60f), Color.White, 2f);

		if (!m_loggedLifecycle)
		{
			Orc.Logger.Info("SmokeTestScript: lifecycle OK");
			m_loggedLifecycle = true;
		}
	}
}
