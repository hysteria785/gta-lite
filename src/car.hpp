#pragma once

#include <raylib.h>
#include <vector>
#include "collision.hpp"
#include "input.hpp"
#include "world.hpp"

struct Car {
    Vector3 pos;
    Vector3 halfExtents;
    float speed;
    float heading;
    Color color;
    Model model;

    Car();
    ~Car();
    Box2D box2D() const;
    void Init();
    void Unload();
    void Update(Input input, float dt, const std::vector<Obstacle> &obstacles);
    void Draw();
};


