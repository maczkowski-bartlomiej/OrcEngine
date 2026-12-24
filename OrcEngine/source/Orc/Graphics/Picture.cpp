#include "Graphics/Picture.hpp"

#include <stb_image_write.h>

#include "Core/Debug.hpp"

namespace orc {

void Picture::saveToFile(const FilePath& filePath) const
{
	constexpr int CHANNELS = 3;

	const int result = stbi_write_png(filePath.string().c_str(), static_cast<int>(width), static_cast<int>(height), CHANNELS, pixels.data(), static_cast<int>(width) * CHANNELS);
	ORC_FATAL_CHECK(result != 0, "Failed to save picture at path '{}'", filePath.string());
}

}
