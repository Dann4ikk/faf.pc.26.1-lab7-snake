#include "food.h"
#include "raylib.h"
#include "render.h"
#include "field.h"
#include "globals.h"
#include "game.h"

#include <stddef.h>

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

    Game *const game = game_create();
    if (game == NULL)
    {
        render_unload(&renderer);
        CloseWindow();
        return 1;
    }

    SetTargetFPS(60);
    place_food(&game->snake, &game->food);

    while (!WindowShouldClose())
    {
        game_update(game, GetFrameTime());
        if (game->over)
            break;

        BeginDrawing();
        ClearBackground(DARKGRAY);

        draw_field(&renderer);
        draw_food(&game->food, &renderer);
        draw_snake(&game->snake, &renderer);

        EndDrawing();
    }

    game_destroy(game);
    render_unload(&renderer);
    CloseWindow();
    return 0;
}
