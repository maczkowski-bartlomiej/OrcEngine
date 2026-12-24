#pragma once

#include <cstddef>
#include <string_view>

namespace orc {

struct StringViewHash
{
	using HashType = std::hash<std::string_view>;
	using is_transparent = void;

	std::size_t operator()(std::string_view str) const
	{
		return HashType{}(str);
	}
};

}
