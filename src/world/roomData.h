#pragma once

#include <array>
#include <string_view>

namespace tloz
{
	// W - Wall
	// w - Water
	// . - ground

	inline constexpr std::array<std::string_view, 11> room_test = {
		"WWWWWWWWWWWWWWWW",
		"................",
		".....WW......WWW",
		"www.............",
		"www.............",
		"www.............",
		"WWW......WWWWW..",
		"WWW......wwwww..",
		"WWW......WWWWW..",
		"www.............",
		"WWWWWWWWWWWWWWWW",
	};
}