#include "game.hpp"
#include "car.hpp"
#include <cmath>
#include <raylib.h>
#include <raymath.h>

const Vector3 camOffset{0.0f, 10.0f, 10.0f};
const int renderWidth = screenWidth / 2;
const int renderHeight = screenHeight / 2;

Game::Game() {
    input = {};
    playerState = OnFoot; // времено потом будет запоминать данные из прошлой сессии
    obstacles = makeObstacles();
    debugDraw = false;
    camera = {
        camOffset,                 // position
        Vector3{0.0f, 0.0f, 0.0f}, // target
        Vector3{0.0f, 1.0f, 0.0f}, // up
        45.0f,                     // fovy
        CAMERA_PERSPECTIVE         // projection
    };
}

Game::~Game() {
}

void Game::HandleInput() {
    input = {};
    if (IsKeyDown(KEY_D))
        input.moveX += 1.0f;
    if (IsKeyDown(KEY_A))
        input.moveX -= 1.0f;
    if (IsKeyDown(KEY_W))
        input.moveY += 1.0f;
    if (IsKeyDown(KEY_S))
        input.moveY -= 1.0f;
    if (IsKeyPressed(KEY_E))
        input.interactPressed = true;
    if (IsKeyPressed(KEY_F1))
        debugDraw = !debugDraw;
}

void Game::Update(float dt) {
    if (playerState == OnFoot) {
        player.Update(input, dt, obstacles);
        car.Update(Input{}, dt, obstacles);
    } else {
        player.Update(Input{}, dt, obstacles);
        car.Update(input, dt, obstacles);
    }

    if (input.interactPressed) {
        if (playerState == OnFoot && Vector3Distance(player.pos, car.pos) <= enterDist) {
            playerState = Driving;
        } else if (playerState == Driving) {
            Vector3 exitPos[] = {Vector3Scale({-sinf(car.heading), 0, -cosf(car.heading)}, exitDist),
                                 Vector3Scale({sinf(car.heading), 0, cosf(car.heading)}, exitDist),
                                 Vector3Scale({cosf(car.heading), 0, -sinf(car.heading)}, exitDist * 2),
                                 Vector3Scale({-cosf(car.heading), 0, sinf(car.heading)}, exitDist * 2)};
            bool found = false;
            for (const Vector3 &offset : exitPos) {
                Vector3 temp = Vector3Add(car.pos, offset);
                temp.y = player.halfExtents.y;
                if (collidesWithAny(makeBox(temp, player.halfExtents), obstacles) == -1) {
                    player.pos = temp;
                    found = true;
                    break;
                }
            }
            if (found) {
                playerState = OnFoot;
            }
        }
    }
    if (playerState == Driving) {
        player.pos = car.pos;
    }
    focus = player.pos;
    camera.target = focus;
    camera.position = Vector3Add(focus, camOffset);
}

void Game::Init() {
    player.Init();
    car.Init();
    target = LoadRenderTexture(renderWidth, renderHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
}

void Game::Unload() {
    player.Unload();
    car.Unload();
    UnloadRenderTexture(target);
}

void Game::Draw() {
    BeginTextureMode(target);
    ClearBackground(DARKGRAY);
    BeginMode3D(camera);

    DrawGrid(100, 1.0f);

    if (playerState == OnFoot) {
        player.Draw();
    }
    car.Draw();

    for (const Obstacle &o : obstacles) {
        DrawCube(o.pos, o.halfExtents.x * 2.0f, o.halfExtents.y * 2.0f, o.halfExtents.z * 2.0f, o.color);
    }

    if (debugDraw) {
        drawBox2D(car.box2D(), YELLOW);
        for (const Obstacle &o : obstacles) {
            drawBox2D(toBox2D(o), YELLOW);
        }
    }

    EndMode3D();
    EndTextureMode();

    BeginDrawing();
    DrawTexturePro(
        target.texture,
        Rectangle{0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height},
        Rectangle{0.0f, 0.0f, (float)screenWidth, (float)screenHeight},
        Vector2{0.0f, 0.0f},
        0.0f,
        WHITE);
    DrawFPS(10, 10);
    EndDrawing();
}
