#pragma once

#include <array>
#include <string_view>
#include <assert.h>

#include "roomData.h"
#include "tile.h"

namespace tloz
{
	constexpr int ROOM_LENGTH = 16;
	constexpr int ROOM_HEIGHT = 11;
	constexpr int ROOM_OFFSET_Y = 200; // (0,0) of the Room
	constexpr int HUD_OFFSET = 4 * TILE_SIZE;

	class Room
	{
	public:
		
		Room(const std::array<std::string_view, ROOM_HEIGHT>& data)
		{
			this->load(data);
		}

		void draw() const;
		bool isPositionFree(Vector2, const Rectangle&) const;

	private:

		bool isWalkableAt(int ln, int col) const;
		void load(const std::array<std::string_view,ROOM_HEIGHT>& data);

	private:
		std::array<Tile, ROOM_LENGTH * ROOM_HEIGHT> m_tiles{};
	};
}