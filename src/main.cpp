#include <algorithm>
#include <cfloat>
#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <vector>

struct Box2D {
    Vector2 center; // x = x, z = y because 2d
    float halfLength;
    float halfWidth;
    float heading; // = 0 means forward axis x, like car, radian
};

void getAxes(const Box2D &b, Vector2 &axisLength, Vector2 &axisWidth) {
    axisLength = {cosf(b.heading), -sinf(b.heading)};
    axisWidth = {sinf(b.heading), cosf(b.heading)};
}

float projectionRadius(const Box2D &b, Vector2 axis) { // axis must be unit length
    Vector2 axisLength;
    Vector2 axisWidth;
    getAxes(b, axisLength, axisWidth);
    return fabsf(Vector2DotProduct(axisLength, axis)) * b.halfLength +
           fabsf(Vector2DotProduct(axisWidth, axis)) * b.halfWidth;
}

float overlapOnAxis(const Box2D &a, const Box2D &b, Vector2 axis) {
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

struct Car {
    Vector3 pos;
    Vector3 halfExtents;
    float speed;
    float heading;
    Color color;
};

enum PlayerState {
    OnFoot,
    Driving
};

struct Obstacle {
    Vector3 pos;
    Vector3 halfExtents;
    float heading;
    Color color;

    Obstacle(Vector3 pos, Vector3 halfExtents, float heading, Color color)
        : pos(pos), halfExtents(halfExtents), heading(heading), color(color) {}
};

Box2D toBox2D(const Car &car) {
    return {{car.pos.x, car.pos.z}, car.halfExtents.x, car.halfExtents.z, car.heading};
}

Box2D toBox2D(const Obstacle &obstacle) {
    return {{obstacle.pos.x, obstacle.pos.z}, obstacle.halfExtents.x, obstacle.halfExtents.z, obstacle.heading};
}

BoundingBox makeBox(const Vector3 &pos, const Vector3 &halfExtents) {
    return {
        Vector3Subtract(pos, halfExtents),
        Vector3Add(pos, halfExtents)};
}

int collidesWithAny(const BoundingBox &playerBox, const std::vector<Obstacle> &obstacles) {
    for (size_t i = 0; i < obstacles.size(); i++) {
        if (CheckCollisionBoxes(playerBox, makeBox(obstacles[i].pos, obstacles[i].halfExtents))) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

enum class Axis {
    X,
    Y,
    Z
};

void setAxisValue(Vector3 &v, Axis axis, float f) {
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

float getAxisValue(const Vector3 &v, Axis axis) {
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

const int maxPushIterations = 10;

void moveAndCollideAxis(Vector3 &pos, const Vector3 &step, const Vector3 &halfExtents, const std::vector<Obstacle> &obstacles, Axis axis) {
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

int main() {
    const int FPS = 60;
    const int screenWidth = 800;
    const int screenHeight = 800;
    const int renderWidth = screenWidth / 2;
    const int renderHeight = screenHeight / 2;

    InitWindow(screenWidth, screenHeight, "gta_lite");

    const Vector3 camOffset{0.0f, 10.0f, 10.0f};
    Camera3D camera{
        camOffset,                 // position
        Vector3{0.0f, 0.0f, 0.0f}, // target
        Vector3{0.0f, 1.0f, 0.0f}, // up
        45.0f,                     // fovy
        CAMERA_PERSPECTIVE         // projection
    };

    Vector3 pos{0.0f, 0.5f, 0.0f};
    Vector3 halfExtents{0.5f, 0.5f, 0.5f};
    const float speed = 5.0f;

    PlayerState playerState = PlayerState::OnFoot;
    Vector3 focus = pos;

    Car car{
        Vector3{5.0f, 0.5f, 0.0f}, // pos
        Vector3{1.0f, 0.5f, 0.5f}, // halfExtents (длина 2.0, высота 1.0, ширина 1.0)
        0.0f,                      // Speed
        PI * 0.5f,                 // heading (радианы)
        DARKPURPLE                 // color
    };

    const float turnRate = 2.2f;
    const float accel = 12.0f;
    const float brake = 25.0f;
    const float maxSpeedForward = 16.0f;
    const float maxSpeedReverse = 6.0f;
    const float friction = 5.0f;
    const float steerFullSpeed = 4.0f;
    const float exitDist = 1.3f;
    const int enterDist = 3;
    const float crashDamping = 0.1f;

    Mesh mesh = GenMeshCube(
        car.halfExtents.x * 2.0f,
        car.halfExtents.y * 2.0f,
        car.halfExtents.z * 2.0f);
    Model model = LoadModelFromMesh(mesh);

    std::vector<Obstacle> obstacles = {
        {{5.0f, 0.5f, 5.0f}, {0.5f, 0.5f, 0.5f}, 0.0f, GREEN},
        {{3.0f, 1.0f, 9.0f}, {1.5f, 1.0f, 0.5f}, 0.0f, ORANGE},
        {{-4.0f, 0.75f, -8.0f}, {0.5f, 0.75f, 2.0f}, 0.0f, SKYBLUE}};

    RenderTexture2D target = LoadRenderTexture(renderWidth, renderHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    bool debugDraw = false;

    SetTargetFPS(FPS);
    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_F1))
            debugDraw = !debugDraw;

        Vector3 dir{0.0f, 0.0f, 0.0f};
        float dt = std::min(GetFrameTime(), 0.05f);

        if (playerState == PlayerState::OnFoot) {
            if (IsKeyDown(KEY_D))
                dir.x += 1.0f;
            if (IsKeyDown(KEY_A))
                dir.x -= 1.0f;
            if (IsKeyDown(KEY_W))
                dir.z -= 1.0f;
            if (IsKeyDown(KEY_S))
                dir.z += 1.0f;
        }

        if (Vector3Length(dir) > 1e-5f) {
            dir = Vector3Normalize(dir);
            Vector3 step = Vector3Scale(dir, speed * dt);
            moveAndCollideAxis(pos, step, halfExtents, obstacles, Axis::X);
            moveAndCollideAxis(pos, step, halfExtents, obstacles, Axis::Z);
        }
        if (IsKeyPressed(KEY_E)) {
            if (playerState == PlayerState::OnFoot && Vector3Distance(pos, car.pos) <= enterDist) {
                playerState = PlayerState::Driving;
            } else if (playerState == PlayerState::Driving) {
                Vector3 exitPos[] = {Vector3Scale({-sinf(car.heading), 0, -cosf(car.heading)}, exitDist),
                                     Vector3Scale({sinf(car.heading), 0, cosf(car.heading)}, exitDist),
                                     Vector3Scale({cosf(car.heading), 0, -sinf(car.heading)}, exitDist * 2),
                                     Vector3Scale({-cosf(car.heading), 0, sinf(car.heading)}, exitDist * 2)};
                bool found = false;
                for (const Vector3 &offset : exitPos) {
                    Vector3 temp = Vector3Add(car.pos, offset);
                    temp.y = halfExtents.y;
                    if (collidesWithAny(makeBox(temp, halfExtents), obstacles) == -1) {
                        pos = temp;
                        found = true;
                        break;
                    }
                }
                if (found) {
                    playerState = PlayerState::OnFoot;
                }
            }
        }

        float steer = 0;
        float speedFactor = Clamp(car.speed / steerFullSpeed, -1.0f, 1.0f);
        float throttle = 0;

        if (playerState == PlayerState::Driving) {
            if (IsKeyDown(KEY_D)) {
                steer -= 1;
            }
            if (IsKeyDown(KEY_A)) {
                steer += 1;
            }
            if (IsKeyDown(KEY_W)) {
                throttle += 1;
            }
            if (IsKeyDown(KEY_S)) {
                throttle -= 1;
            }
        }
        car.heading += steer * speedFactor * turnRate * dt;
        Vector3 forward{cosf(car.heading), 0.0f, -sinf(car.heading)};

        if (throttle == 0) {
            float drop = friction * dt;
            if (car.speed > drop) {
                car.speed -= drop;
            } else if (car.speed < -drop) {
                car.speed += drop;
            } else {
                car.speed = 0;
            }
        } else if (car.speed * throttle < 0) {
            car.speed += brake * throttle * dt;
        } else {
            car.speed += accel * throttle * dt;
        }

        car.speed = Clamp(car.speed, -maxSpeedReverse, maxSpeedForward);
        car.pos = Vector3Add(car.pos, Vector3Scale(forward, car.speed * dt));

        bool hit = false;
        for (const Obstacle &o : obstacles) {
            Vector2 push;

            if (boxesOverlap(toBox2D(car), toBox2D(o), push)) {
                car.pos.x += push.x;
                car.pos.z += push.y;
                hit = true;
            }
        }
        if (hit) {
            car.speed *= crashDamping;
        }
        if (playerState == PlayerState::Driving) {
            pos = car.pos;
        }

        if (playerState == PlayerState::OnFoot) {
            focus = pos;
        } else {
            focus = car.pos;
        }
        camera.target = focus;
        camera.position = Vector3Add(focus, camOffset);

        BeginTextureMode(target);
        ClearBackground(DARKGRAY);
        BeginMode3D(camera);

        DrawGrid(100, 1.0f);

        model.transform = MatrixMultiply(
            MatrixRotateY(car.heading),
            MatrixTranslate(car.pos.x, car.pos.y, car.pos.z));
        DrawModel(model, Vector3{0.0f, 0.0f, 0.0f}, 1.0f, car.color);

        if (playerState == PlayerState::OnFoot) {
            DrawCube(pos, halfExtents.x * 2.0f, halfExtents.y * 2.0f, halfExtents.z * 2.0f, RED);
        }

        for (const Obstacle &o : obstacles) {
            DrawCube(o.pos, o.halfExtents.x * 2.0f, o.halfExtents.y * 2.0f, o.halfExtents.z * 2.0f, o.color);
        }

        if (debugDraw) {
            drawBox2D(toBox2D(car), YELLOW);
            for (const Obstacle &o : obstacles) {
                drawBox2D(toBox2D(o), YELLOW);
            }
        }

        EndMode3D();
        EndTextureMode();

        BeginDrawing();
        DrawTexturePro(
            target.texture,
            Rectangle{0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height},
            Rectangle{0.0f, 0.0f, (float)screenWidth, (float)screenHeight},
            Vector2{0.0f, 0.0f},
            0.0f,
            WHITE);
        DrawFPS(10, 10);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    UnloadModel(model);
    CloseWindow();
    return 0;
}
