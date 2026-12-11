#include <raylib.h>
#include <raymath.h>

int main() {
    // потом в настройках добавить выбор фпс и размер окна? хз потом короче
    const int FPS = 60;
    const int screenWidth = 800;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "gta_lite");

    const Vector3 camOffset{0.0f, 10.0f, 10.0f};
    Camera3D camera{
        camOffset,                 // position
        Vector3{0.0f, 0.0f, 0.0f}, // target
        Vector3{0.0f, 1.0f, 0.0f}, // up
        45.0f,                     // fovy
        CAMERA_PERSPECTIVE         // projection
    };

    Vector3 pos{0, 0.5f, 0};
    const float speed = 5.0f;

    SetTargetFPS(FPS);
    while (!WindowShouldClose()) {
        Vector3 dir{0, 0, 0};
        float dt = GetFrameTime();

        if (IsKeyDown(KEY_D)) {
            dir.x += 1;
        }
        if (IsKeyDown(KEY_A)) {
            dir.x -= 1;
        }
        if (IsKeyDown(KEY_W)) {
            dir.z -= 1;
        }
        if (IsKeyDown(KEY_S)) {
            dir.z += 1;
        }
        if (Vector3Length(dir) > 1e-5f) {
            dir = Vector3Normalize(dir);
            pos = Vector3Add(pos, Vector3Scale(dir, speed * dt));
        }

        camera.target = pos;
        camera.position = Vector3Add(pos, camOffset);

        BeginDrawing();
        ClearBackground(DARKGRAY);

        BeginMode3D(camera);
        DrawGrid(100, 1.0f);
        DrawCube(pos, 1.0f, 1.0f, 1.0f, RED);
        EndMode3D();

        DrawFPS(10, 10);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
