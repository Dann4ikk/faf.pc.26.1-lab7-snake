#include "raylib.h"

int main(void)
{
    InitWindow(800, 600, "Snack for Snek");
    if (!IsWindowReady())
    {
        return 1;
    }

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
