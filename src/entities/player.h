#pragma once

#include <raylib.h>
#include <raymath.h>

using HurtBox = Rectangle;
using CollisionBox = Rectangle;

namespace tloz
{
    class Player
    {
    public:

        Player(){}
        Player(const Vector2& position) : m_position(position)
        {
            m_hurt_box.width = 35;
            m_hurt_box.height = 35;
            m_collision_box.width = 46;
            m_collision_box.height = 46;
            m_hurt_box.x = m_position.x - m_hurt_box.width /2 ;
            m_hurt_box.y = m_position.y - m_hurt_box.height / 2;
            m_collision_box.x = m_position.x - m_collision_box.width / 2;
            m_collision_box.y = m_position.y - m_collision_box.height / 2;
        }

        ~Player() = default;

        void draw() const;
        void move(float dx, float dy, float dt);
        
    public:
        Vector2 getPosition() const { return m_position; }
        int     getHealth() const { return m_health; }
        float   getSpeed() const { return m_speed; }
        
        void    setPosition(Vector2 nPos) { m_position = nPos; }
        void    setHealth(int nHealth) { m_health = nHealth; }
    private:
        Vector2      m_position{};
        float        m_speed{150};
        int          m_health{};
    public:
        HurtBox      m_hurt_box{};
        CollisionBox m_collision_box{};
    };
}
