#include <cstdio>
#include <raylib.h>

#include "core/game.h"
#include "world/room.h"

constexpr int targetFps = 60;

const int screenWidth = 768;
const int screenHeight = 720;

int main()
{

    InitWindow(screenWidth, screenHeight, "The Legend of Larping");
    SetTargetFPS(targetFps);

    tloz::Game game{};
    tloz::Room room(tloz::room_test);
    

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        BeginDrawing();
        ClearBackground(BLACK);

        bool isFree;
        auto player = game.getPlayer();

            if (IsKeyDown(KEY_RIGHT))
            {
                isFree = room.isPositionFree({ player->getPosition().x + (player->getSpeed() * dt), player->getPosition().y }, player->m_collision_box);
                if (isFree)
                    game.getPlayer()->move(player->getSpeed(), 0, dt);
            }
            else if (IsKeyDown(KEY_LEFT))
            {
                isFree = room.isPositionFree({ player->getPosition().x + (player->getSpeed() * -1 * dt), player->getPosition().y }, player->m_collision_box);
                if (isFree)
                    game.getPlayer()->move(player->getSpeed() * -1, 0, dt);
            }
            else if (IsKeyDown(KEY_UP))
            {
                isFree = room.isPositionFree({ player->getPosition().x, player->getPosition().y + (player->getSpeed() * -1 * dt)}, player->m_collision_box);
                if (isFree)
                    game.getPlayer()->move(0, player->getSpeed() * -1, dt);
            }
            else if (IsKeyDown(KEY_DOWN))
            {
                isFree = room.isPositionFree({ player->getPosition().x, player->getPosition().y + (player->getSpeed() * dt)}, player->m_collision_box);
                if (isFree)
                    game.getPlayer()->move(0, player->getSpeed(), dt);
            }

        game.update(dt);
        game.draw();
        room.draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}