using System;
using Orc;

namespace TestProject.Scripts;

public class SmokeTestScript : Orc.Script
{
	// Equals FRAMES_PER_LAYER in TestProject/source/DemoUtilities.cpp
	private const int FRAMES_PER_VISIT = 5;

	// Equals the frame time in getEngineConfig in TestProject/source/main.cpp
	private const float FIXED_FRAME_TIME = 1f / 60f;

	// Equals the mouse point in advanceSmokeTest in TestProject/source/DemoUtilities.cpp
	private static readonly Vector2f FIXED_MOUSE_POINT = new Vector2f(600f, 100f);

	private bool m_loggedLifecycle;
	private bool m_isAttached;
	private int m_updates;
	private int m_renders;

	public override void OnAttach()
	{
		Check(!m_isAttached, "OnAttach was called while the script is attached");
		m_isAttached = true;
		m_updates = 0;
		m_renders = 0;

		// ApplyZoom multiplies, like ApplyScale
		Context.Camera.Zoom = 2f;
		Context.Camera.ApplyZoom(1.5f);
		Check(Context.Camera.Zoom == 3f, $"Camera.ApplyZoom(1.5) made a zoom of 2 into {Context.Camera.Zoom}");
		Context.Camera.Zoom = 1f;

		// A new size, radius or texture rect takes effect at once, also after the bounds were read
		using (var rect = new Rectangle(new Vector2f(10f, 10f), new Vector2f(30f, 30f), Color.Red))
		{
			_ = rect.GlobalRect;
			rect.Size = new Vector2f(50f, 60f);
			Check(rect.GlobalRect == new FloatRect(10f, 10f, 50f, 60f), $"Rectangle.Size left the bounds at {rect.GlobalRect}");
		}
		using (var circle = new Circle(new Vector2f(50f, 50f), 15f, Color.Blue))
		{
			_ = circle.GlobalRect;
			circle.Radius = 20f;
			Check(circle.GlobalRect == new FloatRect(50f, 50f, 40f, 40f), $"Circle.Radius left the bounds at {circle.GlobalRect}");
		}
		using (var sprite = new Sprite(Context.TextureResources.GetResource("small_texture"), new Vector2f(70f, 10f)))
		{
			_ = sprite.GlobalRect;
			sprite.TextureRect = new FloatRect(10f, 5f, 20f, 15f);
			Check(sprite.GlobalRect == new FloatRect(70f, 10f, 20f, 15f), $"Sprite.TextureRect left the bounds at {sprite.GlobalRect}");
		}
	}

	public override void OnDetach()
	{
		Check(m_isAttached, "OnDetach was called while the script is detached");
		m_isAttached = false;

		// Menu requests the next layer in its last onUpdate; that frame is still finished
		Check(m_updates == FRAMES_PER_VISIT && m_renders == FRAMES_PER_VISIT,
			$"a visit to Menu had {m_updates} updates and {m_renders} renders, not {FRAMES_PER_VISIT}");
	}

	public override void OnUpdate(float deltaTime)
	{
		Check(m_isAttached, "OnUpdate was called while the script is detached");
		++m_updates;

		// The run is repeatable only when nothing depends on real time or on the real mouse
		Check(deltaTime == FIXED_FRAME_TIME, $"the frame time is {deltaTime}, not {FIXED_FRAME_TIME}");
		Check(Context.Input.MousePosition == FIXED_MOUSE_POINT, $"the mouse is at {Context.Input.MousePosition}, not {FIXED_MOUSE_POINT}");

		// Query keyboard and mouse state without needing input
		_ = Context.Input.IsKeyPressed(Key.Space);
		_ = Context.Input.WasKeyJustPressed(Key.Enter);
		_ = Context.Input.WasKeyJustReleased(Key.Escape);
		_ = Context.Input.SpecialKeys;
		_ = Context.Input.IsMouseButtonPressed(MouseButton.Left);
		_ = Context.Input.WasMouseButtonJustPressed(MouseButton.Right);
		_ = Context.Input.WasMouseButtonJustReleased(MouseButton.Scroll);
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
		Check(m_isAttached, "OnRender was called while the script is detached");
		++m_renders;

		// Mutate and restore Context.Camera
		Vector2f originalPos = Context.Camera.Position;
		float originalZoom = Context.Camera.Zoom;
		float originalRot = Context.Camera.Rotation;

		Context.Camera.Move(new Vector2f(5f, 5f));
		Context.Camera.Rotate(0.1f);
		Context.Camera.ApplyZoom(1.1f);

		Context.Camera.Position = originalPos;
		Context.Camera.Rotation = originalRot;
		Context.Camera.Zoom = originalZoom;

		// Create, transform, draw, and dispose Rectangle in small corner region
		using (var rect = new Rectangle(new Vector2f(10f, 10f), new Vector2f(30f, 30f), Color.Red))
		{
			rect.BorderColor = Color.Yellow;
			rect.BorderThickness = 0.07f;
			rect.Move(2f, 2f);
			rect.Rotate(5f);
			rect.ApplyScale(1.05f);
			Context.Renderer.Draw(rect);
		}

		// Create, transform, draw, and dispose Circle in small corner region
		using (var circle = new Circle(new Vector2f(50f, 50f), 15f, Color.Blue))
		{
			circle.BorderColor = Color.Green;
			circle.BorderThickness = 0.1f;
			circle.InnerRadius = 0.33f;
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
		using (var text = new Text(font, "Smoke test"))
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

	private static void Check(bool condition, string message)
	{
		if (!condition)
		{
			throw new InvalidOperationException($"Smoke test: {message}");
		}
	}
}
