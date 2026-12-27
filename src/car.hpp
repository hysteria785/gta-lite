#pragma once

#include "collision.hpp"
#include "input.hpp"
#include "world.hpp"
#include <raylib.h>
#include <vector>

struct Car {
    Vector3 pos;
    Vector3 halfExtents;
    float speed;
    float heading;
    Color color;
    Model model;

    Car(Vector3 pos, Vector3 halfExtents, float speed, float heading, Color color)
        : pos(pos), halfExtents(halfExtents), speed(speed), heading(heading), color(color) {};
    ~Car();
    Box2D box2D() const;
    void Init();
    void Unload();
    void Update(Input input, float dt, const std::vector<Obstacle> &obstacles, std::vector<Car> &cars);
    void Draw();
};

std::vector<Car> makeCars();
