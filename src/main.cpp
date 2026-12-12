#include <algorithm>
#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <vector>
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
    Color color;

    Obstacle(Vector3 pos, Vector3 halfExtents, Color color)
        : pos(pos), halfExtents(halfExtents), color(color) {}
};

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

    Mesh mesh = GenMeshCube(
        car.halfExtents.x * 2.0f,
        car.halfExtents.y * 2.0f,
        car.halfExtents.z * 2.0f);
    Model model = LoadModelFromMesh(mesh);

    std::vector<Obstacle> obstacles = {
        {{5.0f, 0.5f, 5.0f}, {0.5f, 0.5f, 0.5f}, GREEN},
        {{3.0f, 1.0f, 9.0f}, {1.5f, 1.0f, 0.5f}, ORANGE},
        {{-4.0f, 0.75f, -8.0f}, {0.5f, 0.75f, 2.0f}, SKYBLUE}};

    RenderTexture2D target = LoadRenderTexture(renderWidth, renderHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    SetTargetFPS(FPS);
    while (!WindowShouldClose()) {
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

            // Ось X
            pos.x += step.x;
            int hitX = collidesWithAny(makeBox(pos, halfExtents), obstacles);
            if (hitX != -1) {
                for (size_t i = 0; i < 10; i++) {
                    if (step.x > 0) {
                        pos.x = obstacles[hitX].pos.x - obstacles[hitX].halfExtents.x - halfExtents.x - 0.001f;
                    } else if (step.x < 0) {
                        pos.x = obstacles[hitX].pos.x + obstacles[hitX].halfExtents.x + halfExtents.x + 0.001f;
                    }
                    hitX = collidesWithAny(makeBox(pos, halfExtents), obstacles);
                    if (hitX == -1)
                        break;
                }
            }

            // Ось Z
            pos.z += step.z;
            int hitZ = collidesWithAny(makeBox(pos, halfExtents), obstacles);
            if (hitZ != -1) {
                for (size_t i = 0; i < 10; i++) {
                    if (step.z > 0) {
                        pos.z = obstacles[hitZ].pos.z - obstacles[hitZ].halfExtents.z - halfExtents.z - 0.001f;
                    } else if (step.z < 0) {
                        pos.z = obstacles[hitZ].pos.z + obstacles[hitZ].halfExtents.z + halfExtents.z + 0.001f;
                    }
                    hitZ = collidesWithAny(makeBox(pos, halfExtents), obstacles);
                    if (hitZ == -1)
                        break;
                }
            }
        }

        if (IsKeyPressed(KEY_E)) {
            if (playerState == PlayerState::OnFoot && Vector3Distance(pos, car.pos) <= 3) {
                playerState = PlayerState::Driving;
            } else if (playerState == PlayerState::Driving) {
                playerState = PlayerState::OnFoot;
                pos = Vector3Add(car.pos, Vector3Scale({sinf(car.heading), 0, cosf(car.heading)}, exitDist));
                pos.y = halfExtents.y;
            }
        }

        float steer = 0;
        float speedFactor = Clamp(car.speed / steerFullSpeed, -1.0f, 1.0f);
        float throttle = 0;

        if (playerState == PlayerState::Driving) {
            if (IsKeyDown(KEY_RIGHT)) {
                steer -= 1;
            }
            if (IsKeyDown(KEY_LEFT)) {
                steer += 1;
            }
            if (IsKeyDown(KEY_UP)) {
                throttle += 1;
                if (car.speed * throttle < 0) {
                    car.speed += brake * dt;
                } else {
                car.speed += accel * dt;
                }
            }
            if (IsKeyDown(KEY_DOWN)) {
                throttle -= 1;
                if (car.speed * throttle < 0) {
                    car.speed -= brake * dt;
                } else {
                car.speed -= accel * dt;
                }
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
        }
        car.speed = Clamp(car.speed, -maxSpeedReverse, maxSpeedForward);
        car.pos = Vector3Add(car.pos, Vector3Scale(forward, car.speed * dt));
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
