#pragma once

#include <string_view>
#include <utility>
#include <vector>

#include <Orc/Orc.hpp>

#include "DemoUtilities.hpp"

namespace demo {

// The drawables of one Test Layer, each with a label above it, and the lines between the cells
template <typename T>
class LabeledGrid
{
public:
	explicit LabeledGrid(orc::Ref<orc::Font> font)
		: m_font(std::move(font))
	{
	}

	// Scale the drawable before, because this puts its origin in the middle of its global size; rotate it after, because
	// a rotation makes that size larger. The reference is valid until the next add.
	T& add(T drawable, std::string_view label)
	{
		drawable.setOrigin(drawable.getGlobalRect().getSize() / 2.0f);
		orc::Text text = createGridLabel(m_font, label, drawable.getPosition() + orc::Vector2f(0.0f, -55.0f));
		m_cells.push_back(Cell{.drawable = std::move(drawable), .label = std::move(text)});
		return m_cells.back().drawable;
	}

	T& getDrawable(size_t index)
	{
		return m_cells[index].drawable;
	}

	void draw(orc::Renderer& renderer) const
	{
		for (const Cell& cell : m_cells)
		{
			renderer.draw(cell.drawable);
			renderer.draw(cell.label);
		}

		drawGrid(renderer);
	}

private:
	struct Cell
	{
		T drawable;
		orc::Text label;
	};

	orc::Ref<orc::Font> m_font;
	std::vector<Cell> m_cells;
};

}
