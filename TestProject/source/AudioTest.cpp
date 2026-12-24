#include "AudioTest.hpp"

namespace {

struct PlayButton
{
	const char* label;
	const char* eventPath;
};

constexpr PlayButton PLAY_BUTTONS[] = {
	{.label = "SFX 1", .eventPath = "event:/SFX/sfx1"},
	{.label = "SFX 2", .eventPath = "event:/SFX/sfx2"},
	{.label = "SFX 3", .eventPath = "event:/SFX/sfx3"},
	{.label = "Music 1", .eventPath = "event:/Music/music1"},
	{.label = "Music 2", .eventPath = "event:/Music/music2"},
	{.label = "Music 3", .eventPath = "event:/Music/music3"},
};

void renderBusPanel(const char* title, orc::Bus& bus)
{
	ImGui::Begin(title);
	{
		if (ImGui::Button("Pause", {200, 50}))
		{
			bus.pause();
		}
		if (ImGui::Button("Resume", {200, 50}))
		{
			bus.resume();
		}
		if (ImGui::Button("Stop", {200, 50}))
		{
			bus.stop();
		}
		float volume = bus.getVolume();
		if (ImGui::SliderFloat("Volume", &volume, 0.0f, 1.0f))
		{
			bus.setVolume(volume);
		}
		ImGui::Text("Volume = %f", bus.getVolume());
		ImGui::Text("Is paused = %s", bus.isPaused() ? "True" : "False");
	}
	ImGui::End();
}

}

AudioTest::AudioTest(orc::LayerContext& layerContext, std::string_view name)
	: TestLayer(layerContext, name)
{
	m_buses[Buses::Master] = m_layerContext.audio.getBus("bus:/");
	m_buses[Buses::Sfx] = m_layerContext.audio.getBus("bus:/SFX");
	m_buses[Buses::Music] = m_layerContext.audio.getBus("bus:/Music");
}

void AudioTest::renderGui()
{
	ImGui::Begin("Audio testing");
	{
		for (const PlayButton& button : PLAY_BUTTONS)
		{
			if (ImGui::Button(button.label, {200, 50}))
			{
				m_layerContext.audio.play(button.eventPath);
			}
		}
		// Not in the table: it aborts the app on purpose.
		if (ImGui::Button("Play not existing event", {200, 50}))
		{
			m_layerContext.audio.play("bad_event");
		}
	}
	ImGui::End();

	renderBusPanel("SFX bus control", *m_buses[Buses::Sfx]);
	renderBusPanel("Music bus control", *m_buses[Buses::Music]);
	renderBusPanel("Master bus control", *m_buses[Buses::Master]);
}
