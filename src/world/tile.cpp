#include "tile.h"

namespace tloz
{
	void Tile::draw(const Vector2 pos) const
	{
		switch (this->tile_type)
		{
		case TileType::wall:
			DrawRectangleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), TILE_SIZE, TILE_SIZE, BROWN);
			break;
		case TileType::water:
			DrawRectangleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), TILE_SIZE, TILE_SIZE, BLUE);
			break;
		case TileType::ground:
			DrawRectangleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), TILE_SIZE, TILE_SIZE, WHITE);
			break;
		case TileType::air:
			DrawRectangleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), TILE_SIZE, TILE_SIZE, GRAY);
			break;
		default:
			DrawRectangleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), TILE_SIZE, TILE_SIZE, GRAY);
			break;
		};
	}

	bool Tile::isWalkable() const
	{
		switch (tile_type)
		{
		case TileType::wall:	return false;
		case TileType::water:	return false;
		case TileType::ground:	return true;
		case TileType::air:		return true;
		default:				return false;
		};
	}
}