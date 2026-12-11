#include <raylib.h>

int main() {
    // потом в настройках добавить выбор фпс и размер окна
    SetTargetFPS(60);
    InitWindow(640, 640, "gta_lite");
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
