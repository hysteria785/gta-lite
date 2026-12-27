#include "player.hpp"
#include "collision.hpp"
#include <raymath.h>

const int maxPushIterations = 10;

enum class Axis {
    X,
    Y,
    Z
};

static void setAxisValue(Vector3 &v, Axis axis, float f) {
    switch (axis) {
    case Axis::X:
        v.x = f;
        break;
    case Axis::Y:
        v.y = f;
        break;
    case Axis::Z:
        v.z = f;
        break;
    default:
        break;
    }
}

static float getAxisValue(const Vector3 &v, Axis axis) {
    switch (axis) {
    case Axis::X:
        return v.x;
    case Axis::Y:
        return v.y;
    case Axis::Z:
        return v.z;
    default:
        return 0.0f;
    }
}

static void moveAndCollideAxis(Vector3 &pos, const Vector3 &step, const Vector3 &halfExtents, const std::vector<Obstacle> &obstacles, Axis axis) {
    const float stepAxis = getAxisValue(step, axis);
    float posAxis = getAxisValue(pos, axis);
    posAxis += stepAxis;
    for (int i = 0; i < maxPushIterations; i++) {
        setAxisValue(pos, axis, posAxis);
        int hit = collidesWithAny(makeBox(pos, halfExtents), obstacles);
        if (hit != -1) {
            float halfExtentsAxis = getAxisValue(halfExtents, axis);
            float obstaclesHitAxis = getAxisValue(obstacles[hit].pos, axis);
            float obstaclesHitHalfExtentsAxis = getAxisValue(obstacles[hit].halfExtents, axis);
            if (stepAxis > 0) {
                posAxis = obstaclesHitAxis - obstaclesHitHalfExtentsAxis - halfExtentsAxis - 0.001f;
            } else if (stepAxis < 0) {
                posAxis = obstaclesHitAxis + obstaclesHitHalfExtentsAxis + halfExtentsAxis + 0.001f;
            }
        } else {
            break;
        }
    }
    setAxisValue(pos, axis, posAxis);
}

void Player::Update(Input input, float dt, const std::vector<Obstacle> &obstacles, const std::vector<Car> &cars) {
    Vector3 dir{0.0f, 0.0f, 0.0f};
    dir.x = input.moveX;
    dir.z = -input.moveY;
    if (Vector3Length(dir) > 1e-5f) {
        dir = Vector3Normalize(dir);
        Vector3 step = Vector3Scale(dir, speed * dt);
        moveAndCollideAxis(pos, step, halfExtents, obstacles, Axis::X);
        moveAndCollideAxis(pos, step, halfExtents, obstacles, Axis::Z);
    }
    for (const Car &car : cars) {
        Vector2 push;
        if (boxesOverlap(box2D(), car.box2D(), push)) {
            pos.x += push.x;
            pos.z += push.y;
        }
    }
}

Box2D Player::box2D() const {
    return {{pos.x, pos.z}, halfExtents.x, halfExtents.z, 0.0f};
}

void Player::Draw() {
    DrawCube(pos, halfExtents.x * 2.0f, halfExtents.y * 2.0f, halfExtents.z * 2.0f, RED);
}

void Player::Init() {

}

void Player::Unload() {

}
