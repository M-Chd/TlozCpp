#include "player.h"

namespace tloz
{
	void Player::draw() const
	{
		DrawCircle(static_cast<int>(m_position.x), static_cast<int>(m_position.y), 10, WHITE);
		DrawRectangleLines(static_cast<int>(m_hurt_box.x), static_cast<int>(m_hurt_box.y), 
			static_cast<int>(m_hurt_box.height), static_cast<int>(m_hurt_box.width), RED);
		DrawRectangleLines(static_cast<int>(m_collision_box.x), static_cast<int>(m_collision_box.y),
			static_cast<int>(m_collision_box.height), static_cast<int>(m_collision_box.width), SKYBLUE);
	}

	void Player::move(float dx, float dy, float dt)
	{
		Vector2 vec = { dx,dy };

		if (dx != 0 || dy != 0)
			Vector2Normalize(vec);

		m_position.x += vec.x * dt;
		m_position.y += vec.y * dt;
		m_hurt_box.x += vec.x * dt;
		m_hurt_box.y += vec.y * dt;
		m_collision_box.x += vec.x * dt;
		m_collision_box.y += vec.y * dt;
	}
}