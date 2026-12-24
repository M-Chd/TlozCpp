#include "room.h"

namespace tloz
{
	void Room::load(const std::array<std::string_view, ROOM_HEIGHT>& data)
	{
		for (int y = 0; y < ROOM_HEIGHT; y++)
		{
			//assert(data[y].size() > ROOM_LENGTH);

			for (int x = 0; x < ROOM_LENGTH; x++)
			{
				switch (data[y][x])
				{
				case 'W':
					m_tiles[y * ROOM_LENGTH + x] = Tile(
						TileType::wall,
						TileTexture::none
					);
					break;
				case 'w':
					m_tiles[y * ROOM_LENGTH + x] = Tile(
						TileType::water,
						TileTexture::none
					);
					break;
				case '.':
					m_tiles[y * ROOM_LENGTH + x] = Tile(
						TileType::ground,
						TileTexture::none
					);
					break;
				case ' ':
					m_tiles[y * ROOM_LENGTH + x] = Tile(
						TileType::air,
						TileTexture::none
					);
					break;
				default:
					m_tiles[y * ROOM_LENGTH + x] = Tile(
						TileType::none,
						TileTexture::none
					);
				};
			}
		}
	}

	void Room::draw() const
	{
		if (!m_tiles.empty())
		{
			for (size_t i = 0; i < m_tiles.size(); i++)
			{
				int col = i % ROOM_LENGTH;
				int lg = (int)i / ROOM_LENGTH;
				int x = col * TILE_SIZE;
				int y = ROOM_OFFSET_Y + lg * TILE_SIZE;

				m_tiles[i].draw({ (float)x, (float)y });
			}
		}
	}

	bool Room::isPositionFree(Vector2 center, const Rectangle& box) const
	{	
		int w = (int)box.width;
		int h = (int)box.height;
		int x0 = (int)center.x - w / 2;
		int y0 = (int)center.y - h / 2 - ROOM_OFFSET_Y;
		int x1 = x0 + w - 1;
		int y1 = y0 + h - 1;

		if (x0 < 0 || y0 < 0) return false;

		int l_col = x0 / TILE_SIZE;
		int r_col = x1 / TILE_SIZE;
		int up_ln = y0 / TILE_SIZE;
		int down_ln = y1 / TILE_SIZE;

		return isWalkableAt(up_ln, l_col) && isWalkableAt(up_ln, r_col) &&
			isWalkableAt(down_ln, l_col) && isWalkableAt(down_ln, r_col);
	}

	bool Room::isWalkableAt(int ln, int col) const
	{
		if (col >= ROOM_LENGTH || ln >= ROOM_HEIGHT || col < 0 || ln < 0)
			return false;

		return m_tiles[ln * ROOM_LENGTH + col].isWalkable();
	}
}