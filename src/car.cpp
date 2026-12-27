#include "car.hpp"
#include "world.hpp"
#include <cmath>
#include <raylib.h>
#include <raymath.h>

const float turnRate = 2.2f;
const float accel = 12.0f;
const float brake = 25.0f;
const float maxSpeedForward = 16.0f;
const float maxSpeedReverse = 6.0f;
const float friction = 5.0f;
const float steerFullSpeed = 4.0f;
const float crashDamping = 0.1f;

Box2D Car::box2D() const {
    return {{pos.x, pos.z}, halfExtents.x, halfExtents.z, heading};
}

Car::~Car() {
}

void Car::Init() {
    Mesh mesh = GenMeshCube(
        halfExtents.x * 2.0f,
        halfExtents.y * 2.0f,
        halfExtents.z * 2.0f);
    model = LoadModelFromMesh(mesh);
}

void Car::Unload() {
    UnloadModel(model);
}

void Car::Update(Input input, float dt, const std::vector<Obstacle> &obstacles, std::vector<Car> &cars) {
    float steer = 0;
    float speedFactor = Clamp(speed / steerFullSpeed, -1.0f, 1.0f);
    float throttle = 0;

    steer = -input.moveX;
    throttle = input.moveY;

    heading += steer * speedFactor * turnRate * dt;
    Vector3 forward{cosf(heading), 0.0f, -sinf(heading)};

    if (throttle == 0) {
        float drop = friction * dt;
        if (speed > drop) {
            speed -= drop;
        } else if (speed < -drop) {
            speed += drop;
        } else {
            speed = 0;
        }
    } else if (speed * throttle < 0) {
        speed += brake * throttle * dt;
    } else {
        speed += accel * throttle * dt;
    }

    speed = Clamp(speed, -maxSpeedReverse, maxSpeedForward);
    pos = Vector3Add(pos, Vector3Scale(forward, speed * dt));
    bool hit = false;
    for (const Obstacle &o : obstacles) {
        Vector2 push;

        if (boxesOverlap(box2D(), toBox2D(o), push)) {
            pos.x += push.x;
            pos.z += push.y;
            hit = true;
        }
    }
    for (Car &other : cars) {
        Vector2 push;
        if (this != &other) {
            if (boxesOverlap(box2D(), other.box2D(), push)) {
                pos.x += push.x;
                pos.z += push.y;
                hit = true;
            }
        }
    }
    if (hit) {
        speed *= crashDamping;
    }
}

void Car::Draw() {
    model.transform = MatrixMultiply(
        MatrixRotateY(heading),
        MatrixTranslate(pos.x, pos.y, pos.z));
    DrawModel(model, Vector3{0.0f, 0.0f, 0.0f}, 1.0f, color);
}

std::vector<Car> makeCars() {
    return {{{5.0f, 0.5f, 0.0f}, {1.0f, 0.5f, 0.5f}, 0.0f, PI * 0.5f, DARKPURPLE},
            {{10.0f, 0.5f, 10.0f}, {1.0f, 0.5f, 0.5f}, 0.0f, PI * 0.5f, DARKPURPLE},
            {{15.0f, 0.5f, -15.0f}, {1.0f, 0.5f, 0.5f}, 0.0f, PI * 0.5f, DARKPURPLE}};
    // pos = Vector3{5.0f, 0.5f, 0.0f};
    // halfExtents = Vector3{1.0f, 0.5f, 0.5f};
    // speed = 0.0f;
    // heading = PI * 0.5f;
    // color = DARKPURPLE;
}
