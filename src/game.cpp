#include "game.hpp"
#include "car.hpp"
#include "collision.hpp"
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
    cars = makeCars();
    carNumber = -1;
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

bool Game::isSpotFree(Vector3 pos) const {
    if (collidesWithAny(makeBox(pos, player.halfExtents), obstacles) != -1) {
        return false;
    }
    Box2D spot = {
        {pos.x, pos.z},
        player.halfExtents.x,
        player.halfExtents.z,
        0.0f};
    for (int i = 0; i < cars.size(); i++) {
        if (carNumber != i) {
            if (boxesOverlap(spot, cars[i].box2D())) {
                return false;
            }
        }
    }
    return true;
}

void Game::Update(float dt) {
    if (playerState == OnFoot) {
        player.Update(input, dt, obstacles, cars);
        for (Car &car : cars)
            car.Update(Input{}, dt, obstacles, cars);
    } else {
        player.Update(Input{}, dt, obstacles, cars);
        for (int i = 0; i < cars.size(); i++) {
            if (i == carNumber) {
                cars[i].Update(input, dt, obstacles, cars);
            } else {
                cars[i].Update(Input{}, dt, obstacles, cars);
            }
        }
    }

    if (input.interactPressed) {
        if (playerState == OnFoot) {
            int closestIndex = -1;
            float minDist = enterDist;
            for (int i = 0; i < (int)cars.size(); i++) {
                float dist = Vector3Distance(player.pos, cars[i].pos);
                if (dist < minDist) {
                    minDist = dist;
                    closestIndex = i;
                }
            }
            if (closestIndex != -1) {
                playerState = Driving;
                carNumber = closestIndex;
            }
        } else if (playerState == Driving) {
            Vector3 exitPos[] = {Vector3Scale({-sinf(cars[carNumber].heading), 0, -cosf(cars[carNumber].heading)}, exitDist),
                                 Vector3Scale({sinf(cars[carNumber].heading), 0, cosf(cars[carNumber].heading)}, exitDist),
                                 Vector3Scale({cosf(cars[carNumber].heading), 0, -sinf(cars[carNumber].heading)}, exitDist * 2),
                                 Vector3Scale({-cosf(cars[carNumber].heading), 0, sinf(cars[carNumber].heading)}, exitDist * 2)};
            bool found = false;
            for (Vector3 &offset : exitPos) {
                Vector3 temp = Vector3Add(cars[carNumber].pos, offset);
                temp.y = player.halfExtents.y;
                found = isSpotFree(temp);
                if (found) {
                    playerState = OnFoot;
                    player.pos = temp;
                    carNumber = -1;
                    break;
                }
            }
        }
    }
    if (playerState == Driving) {
        player.pos = cars[carNumber].pos;
    }
    UpdateCamera();
}

void Game::UpdateCamera() {
    camera.target = player.pos;
    camera.position = Vector3Add(player.pos, camOffset);
}

void Game::Init() {
    player.Init();
    for (Car &car : cars)
        car.Init();
    target = LoadRenderTexture(renderWidth, renderHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
}

void Game::Unload() {
    player.Unload();
    for (Car &car : cars)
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
    for (Car &car : cars)
        car.Draw();

    for (const Obstacle &o : obstacles) {
        DrawCube(o.pos, o.halfExtents.x * 2.0f, o.halfExtents.y * 2.0f, o.halfExtents.z * 2.0f, o.color);
    }

    if (debugDraw) {
        for (Car &car : cars)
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
