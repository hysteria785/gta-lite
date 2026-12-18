#include <algorithm>
#include <raylib.h>
#include <raymath.h>

#include "game.hpp"

int main() {
    InitWindow(screenWidth, screenHeight, "gta_lite");

    Game game;
    game.Init();

    SetTargetFPS(FPS);

    while (!WindowShouldClose()) {
        float dt = std::min(GetFrameTime(), 0.05f);
        game.HandleInput();
        game.Update(dt);
        game.Draw();
    }

    game.Unload();
    CloseWindow();
    return 0;
}
