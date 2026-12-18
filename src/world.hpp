#pragma once

#include <vector>
#include <raylib.h>
#include "collision.hpp"

struct Obstacle {
    Vector3 pos;
    Vector3 halfExtents;
    float heading;
    Color color;

    Obstacle(Vector3 pos, Vector3 halfExtents, float heading, Color color)
        : pos(pos), halfExtents(halfExtents), heading(heading), color(color) {}
};

int collidesWithAny(const BoundingBox &playerBox, const std::vector<Obstacle> &obstacles);

Box2D toBox2D(const Obstacle &obstacle);

std::vector<Obstacle> makeObstacles();
