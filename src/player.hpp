#pragma once

#include "input.hpp"
#include "world.hpp"
#include "car.hpp"
#include <raylib.h>



struct Player {
    Vector3 pos{0.0f, 0.5f, 0.0f};
    Vector3 halfExtents{0.5f, 0.5f, 0.5f};
    float speed = 5.0f;

    // Player();
    // ~Player();

    void Init();
    void Unload();
    void Update(Input input, float dt, const std::vector<Obstacle> &obstacles, const std::vector<Car> &car);
    void Draw();
    Box2D box2D() const;
};
