using System;
using Orc;

namespace TestProject.Scripts;

public class ScriptTestScript : Orc.Script
{
	private const float CAMERA_ROTATION_SPEED = MathF.PI / 4f; // radians per second; drawables use degrees
	private const float MIN_CAMERA_ZOOM = 0.1f;

	private Rectangle? m_rectangle;
	private Circle? m_circle;
	private Sprite? m_sprite;
	private Text? m_text;
	private Bus? m_sfxBus;
	private float m_rotation;

	public override void OnAttach()
	{
		// Everything is placed to the right of the navigation menu.
		// BorderThickness and InnerRadius are fractions of the shape, not pixels.
		m_rectangle = new Rectangle(new Vector2f(370f, 250f), new Vector2f(100f, 100f), Color.Green);
		m_rectangle.Origin = m_rectangle.GlobalRect.Size / 2f;
		m_rectangle.BorderColor = Color.White;
		m_rectangle.BorderThickness = 0.03f;

		m_circle = new Circle(new Vector2f(520f, 250f), 60f, Color.Red);
		m_circle.Origin = m_circle.GlobalRect.Size / 2f;
		m_circle.BorderColor = Color.Yellow;
		m_circle.BorderThickness = 0.07f;
		m_circle.InnerRadius = 0.33f;

		Texture texture = Context.TextureResources.GetResource("soldier_texture");
		m_sprite = new Sprite(texture, new Vector2f(690f, 250f));
		m_sprite.ApplyScale(0.5f);
		m_sprite.Origin = m_sprite.GlobalRect.Size / 2f;

		Font font = Context.FontResources.GetResource("arial_font");
		m_text = new Text(font, "OrcEngine C# Scripting Showcase");
		m_text.Color = Color.Yellow;
		m_text.ApplyScale(0.25f);
		m_text.Position = new Vector2f(300f, 60f);

		m_sfxBus = Context.Audio.GetBus("bus:/SFX");
	}

	public override void OnUpdate(float deltaTime)
	{
		// Keyboard camera controls
		if (Context.Input.IsKeyPressed(Key.W) || Context.Input.IsKeyPressed(Key.Up))
		{
			Context.Camera.Move(new Vector2f(0f, -250f * deltaTime));
		}
		if (Context.Input.IsKeyPressed(Key.S) || Context.Input.IsKeyPressed(Key.Down))
		{
			Context.Camera.Move(new Vector2f(0f, 250f * deltaTime));
		}
		if (Context.Input.IsKeyPressed(Key.A) || Context.Input.IsKeyPressed(Key.Left))
		{
			Context.Camera.Move(new Vector2f(-250f * deltaTime, 0f));
		}
		if (Context.Input.IsKeyPressed(Key.D) || Context.Input.IsKeyPressed(Key.Right))
		{
			Context.Camera.Move(new Vector2f(250f * deltaTime, 0f));
		}
		if (Context.Input.IsKeyPressed(Key.Q))
		{
			Context.Camera.Rotate(-CAMERA_ROTATION_SPEED * deltaTime);
		}
		if (Context.Input.IsKeyPressed(Key.E))
		{
			Context.Camera.Rotate(CAMERA_ROTATION_SPEED * deltaTime);
		}

		// Mouse camera controls
		if (Context.Input.IsMouseButtonPressed(MouseButton.Right))
		{
			Vector2f mouseDelta = Context.Input.MouseDelta;
			Context.Camera.Move(new Vector2f(-mouseDelta.X, -mouseDelta.Y));
		}
		Vector2f scrollDelta = Context.Input.MouseScrollDelta;
		if (scrollDelta.Y != 0f)
		{
			// A zoom of zero or less would collapse or flip the picture
			Context.Camera.Zoom = MathF.Max(MIN_CAMERA_ZOOM, Context.Camera.Zoom + scrollDelta.Y * 0.1f);
		}

		// Audio playback on key press
		if (Context.Input.WasKeyJustPressed(Key.Space))
		{
			Context.Audio.Play("event:/SFX/sfx1");
		}

		// Bus controls on key press
		if (m_sfxBus != null)
		{
			if (Context.Input.WasKeyJustPressed(Key.P))
			{
				if (m_sfxBus.IsPaused)
				{
					m_sfxBus.Resume();
				}
				else
				{
					m_sfxBus.Pause();
				}
			}

			if (Context.Input.IsKeyPressed(Key.Equal) || Context.Input.IsKeyPressed(Key.NumpadAdd))
			{
				m_sfxBus.Volume = Math.Clamp(m_sfxBus.Volume + 0.5f * deltaTime, 0f, 1f);
			}
			if (Context.Input.IsKeyPressed(Key.Minus) || Context.Input.IsKeyPressed(Key.NumpadMinus))
			{
				m_sfxBus.Volume = Math.Clamp(m_sfxBus.Volume - 0.5f * deltaTime, 0f, 1f);
			}
		}

		// Animate shapes
		m_rotation += 45f * deltaTime;
		if (m_rectangle != null)
		{
			m_rectangle.Rotation = m_rotation;
		}
		if (m_circle != null)
		{
			m_circle.Rotation = -m_rotation;
		}
		if (m_sprite != null)
		{
			m_sprite.Rotation = m_rotation * 0.5f;
		}

		if (m_text != null)
		{
			float vol = m_sfxBus?.Volume ?? 0f;
			bool paused = m_sfxBus?.IsPaused ?? false;
			m_text.TextString = $"WASD/Arrows: Move | Q/E: Rotate | Scroll/RMB: Zoom/Pan\nSpace: Play SFX | P: Pause/Resume SFX | +/-: Vol ({vol:0.00})\nPaused: {paused}";
		}
	}

	public override void OnRender()
	{
		if (m_rectangle != null)
		{
			Context.Renderer.Draw(m_rectangle);
		}
		if (m_circle != null)
		{
			Context.Renderer.Draw(m_circle);
		}
		if (m_sprite != null)
		{
			Context.Renderer.Draw(m_sprite);
		}
		if (m_text != null)
		{
			Context.Renderer.Draw(m_text);
		}

		Context.Renderer.DrawLine(new Vector2f(300f, 400f), new Vector2f(760f, 540f), Color.Cyan, 3f);
	}

	public override void OnDestroy()
	{
		m_sfxBus?.Dispose();
		m_sfxBus = null;
		m_rectangle?.Dispose();
		m_rectangle = null;
		m_circle?.Dispose();
		m_circle = null;
		m_sprite?.Dispose();
		m_sprite = null;
		m_text?.Dispose();
		m_text = null;
	}
}
