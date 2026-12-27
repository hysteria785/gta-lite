#pragma once

#include "car.hpp"
#include "input.hpp"
#include "player.hpp"
#include "raylib.h"
#include "world.hpp"

const float exitDist = 1.3f;
const float enterDist = 3.0f;
const int FPS = 60;
const int screenWidth = 800;
const int screenHeight = 800;

enum PlayerState {
    OnFoot,
    Driving
};

struct Game {
    Game();
    ~Game();
    void HandleInput();
    void Update(float dt);
    void Draw();
    void Init();
    void Unload();

    std::vector<Car> cars;
    int carNumber;
    Player player;
    Camera3D camera;
    RenderTexture2D target;
    bool debugDraw;
    bool isSpotFree(Vector3 pos) const;
    Input input;
    PlayerState playerState;
    std::vector<Obstacle> obstacles;
};
