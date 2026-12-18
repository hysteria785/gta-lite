#pragma once

#include "input.hpp"
#include "car.hpp"
#include "player.hpp"
#include "raylib.h"
#include "world.hpp"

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

    Car car;
    Player player;
    Camera3D camera;
    RenderTexture2D target;
    bool debugDraw;
    Vector3 focus;
    Input input;
    PlayerState playerState;
    std::vector<Obstacle> obstacles;
};

const float exitDist = 1.3f;
const int enterDist = 3;
const int FPS = 60;
const int screenWidth = 800;
const int screenHeight = 800;
