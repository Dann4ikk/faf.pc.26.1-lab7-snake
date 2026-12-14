#include "raylib.h"
#include "render.h"
#include "field.h"
#include "globals.h"

int main(void)
{
    InitWindow(GRID_SIZE * TILE_SIZE, GRID_SIZE * TILE_SIZE, "Snack for Snek");
    if (!IsWindowReady())
    {
        return 1;
    }

    Renderer renderer;
    if (!render_load(&renderer))
    {
        CloseWindow();
        return 1;
    }

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        draw_field(&renderer);

        draw_tile(&renderer, TILE_SNAKE_HEAD, 10, 10, TILE_N);
        draw_tile(&renderer, TILE_SNAKE_BODY, 10, 11, TILE_N);
        draw_tile(&renderer, TILE_SNAKE_CURVE, 10, 12, TILE_W);
        draw_tile(&renderer, TILE_SNAKE_BODY, 9, 12, TILE_E);
        draw_tile(&renderer, TILE_SNAKE_TAIL, 8, 12, TILE_E);
        EndDrawing();
    }

    render_unload(&renderer);
    CloseWindow();
    return 0;
}
