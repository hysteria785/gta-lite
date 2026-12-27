#include "collision.hpp"
#include <cfloat>
#include <cmath>

void getAxes(const Box2D &b, Vector2 &axisLength, Vector2 &axisWidth) {
    axisLength = {cosf(b.heading), -sinf(b.heading)};
    axisWidth = {sinf(b.heading), cosf(b.heading)};
}

static float projectionRadius(const Box2D &b, Vector2 axis) { // axis must be unit length
    Vector2 axisLength;
    Vector2 axisWidth;
    getAxes(b, axisLength, axisWidth);
    return fabsf(Vector2DotProduct(axisLength, axis)) * b.halfLength +
           fabsf(Vector2DotProduct(axisWidth, axis)) * b.halfWidth;
}

static float overlapOnAxis(const Box2D &a, const Box2D &b, Vector2 axis) {
    return projectionRadius(a, axis) + projectionRadius(b, axis) -
           fabsf(Vector2DotProduct(Vector2Subtract(a.center, b.center), axis));
}

bool boxesOverlap(const Box2D &a, const Box2D &b, Vector2 &push) {
    Vector2 arr[4];
    getAxes(a, arr[0], arr[1]);
    getAxes(b, arr[2], arr[3]);
    push = {0, 0};
    float minOverlap = FLT_MAX;
    Vector2 bestAxis = {0, 0};
    for (const Vector2 &axis : arr) {
        float overlap = overlapOnAxis(a, b, axis);
        if (overlap <= 0)
            return false;
        if (overlap < minOverlap) {
            minOverlap = overlap;
            bestAxis = axis;
        }
    }
    if (Vector2DotProduct(Vector2Subtract(a.center, b.center), bestAxis) < 1e-5f) {
        bestAxis = Vector2Scale(bestAxis, -1.0f);
    }
    push = Vector2Scale(bestAxis, minOverlap);
    return true;
}

bool boxesOverlap(const Box2D &a, const Box2D &b) {
    Vector2 push = {0, 0};
    return boxesOverlap(a, b, push);
}

void drawBox2D(const Box2D &b, Color color) {
    Vector2 axisLength, axisWidth;
    getAxes(b, axisLength, axisWidth);
    const float signs[4][2] = {{1, 1}, {1, -1}, {-1, -1}, {-1, 1}};
    Vector3 corners[4];
    for (int i = 0; i < 4; i++) {
        Vector2 c = Vector2Add(
            b.center,
            Vector2Add(Vector2Scale(axisLength, signs[i][0] * b.halfLength),
                       Vector2Scale(axisWidth, signs[i][1] * b.halfWidth)));
        corners[i] = {c.x, 0.1f, c.y}; // y у Vector2 это мировая Z
    }
    for (int i = 0; i < 4; i++) {
        DrawLine3D(corners[i], corners[(i + 1) % 4], color);
    }
}

BoundingBox makeBox(const Vector3 &pos, const Vector3 &halfExtents) {
    return {
        Vector3Subtract(pos, halfExtents),
        Vector3Add(pos, halfExtents)};
}
