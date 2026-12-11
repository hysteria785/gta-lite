#include <algorithm>
#include <raylib.h>
#include <raymath.h>
#include <vector>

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

        if (IsKeyDown(KEY_D))
            dir.x += 1.0f;
        if (IsKeyDown(KEY_A))
            dir.x -= 1.0f;
        if (IsKeyDown(KEY_W))
            dir.z -= 1.0f;
        if (IsKeyDown(KEY_S))
            dir.z += 1.0f;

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
                    if (hitX == -1) break;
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
                    if (hitZ == -1) break;
                }
            }
        }

        camera.target = pos;
        camera.position = Vector3Add(pos, camOffset);

        BeginTextureMode(target);
        ClearBackground(DARKGRAY);
        BeginMode3D(camera);

        DrawGrid(100, 1.0f);
        DrawCube(pos, halfExtents.x * 2.0f, halfExtents.y * 2.0f, halfExtents.z * 2.0f, RED);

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
    CloseWindow();
    return 0;
}
