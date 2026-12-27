#pragma once

#include <raylib.h>
#include <raymath.h>

struct Box2D {
    Vector2 center; // x = x, z = y because 2d
    float halfLength;
    float halfWidth;
    float heading; // = 0 means forward axis x, like car, radian
};


void getAxes(const Box2D &b, Vector2 &axisLength, Vector2 &axisWidth);

bool boxesOverlap(const Box2D &a, const Box2D &b, Vector2 &push);
bool boxesOverlap(const Box2D &a, const Box2D &b);

void drawBox2D(const Box2D &b, Color color);

BoundingBox makeBox(const Vector3 &pos, const Vector3 &halfExtents);

