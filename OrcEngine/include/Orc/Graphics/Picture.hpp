#pragma once

#include <cstdint>
#include <vector>

#include "Core/Types.hpp"

namespace orc {

// The pixels of one drawn frame, without ImGui
struct Picture
{
	uint32_t width = 0;
	uint32_t height = 0;
	std::vector<uint8_t> pixels; // RGB, 3 bytes per pixel, the top row first, no padding

	void saveToFile(const FilePath& filePath) const; // PNG; the folder must exist
};

}
