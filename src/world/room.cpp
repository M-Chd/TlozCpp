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

	bool Room::isPositionFree(Vector2 next_pos, const Rectangle& collision_box) const
	{	
		int length = (int)collision_box.width;
		int height = (int)collision_box.height;
		int x = (int)next_pos.x - (int)collision_box.width/2;
		int lx = x + length - 1;
		int y = ((int)next_pos.y - (int)collision_box.height/2 )- ROOM_OFFSET_Y;
		int ly = y + height - 1;


		int l_col = x / TILE_SIZE;
		int r_col = lx / TILE_SIZE;
		int up_ln = y / TILE_SIZE;
		int down_ln = ly / TILE_SIZE;

		if (x < 0 || y < 0 || r_col >= ROOM_LENGTH || down_ln >= ROOM_HEIGHT)
			return false;

		if (!isWalkableAt(up_ln,l_col)   ||
			!isWalkableAt(up_ln,r_col)   ||
			!isWalkableAt(down_ln,l_col) ||
			!isWalkableAt(down_ln, r_col))
		{
			return false;
		}
		return true;
	}

	bool Room::isWalkableAt(int ln, int col) const
	{
		if (col >= ROOM_LENGTH || ln >= ROOM_HEIGHT || col < 0 || ln < 0)
			return false;

		return m_tiles[ln * ROOM_LENGTH + col].isWalkable();
	}
}