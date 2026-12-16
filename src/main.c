#include "audio.h"
#include "food.h"
#include "highscore.h"
#include "raylib.h"
#include "render.h"
#include "field.h"
#include "globals.h"
#include "game.h"

#include <stddef.h>

int main(void)
{
    InitWindow(GRID_SIZE * TILE_SIZE, GRID_SIZE * TILE_SIZE + HUD_HEIGHT, "Snack for Snek");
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

    Audio audio;
    audio_load(&audio); // the game still runs without sound

    Game *const game = game_create();
    if (game == NULL)
    {
        audio_unload(&audio);
        render_unload(&renderer);
        CloseWindow();
        return 1;
    }

    SetTargetFPS(60);
    place_food(&game->snake, &game->food);

    bool started = false;
    bool score_checked = false;

    while (!WindowShouldClose())
    {
        audio_update(&audio);
        if (IsKeyPressed(KEY_M))
            audio_toggle_mute(&audio);

        if (!started) {
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                started = true;
            }
        } else if (!game->over && IsKeyPressed(KEY_P)) {
            game->paused = !game->paused;
        } else if (!game->over && !game->paused) {
            game_update(game, GetFrameTime());
            if (game->turned)
                audio_play_turn(&audio);
            if (game->ate)
                audio_play_eat(&audio);
            if (game->crashed)
                audio_play_hit(&audio);
        } else if (game->over && IsKeyPressed(KEY_R)) {
            if (!game_reset(game))
                break;
            score_checked = false;  
        }

        if (game->over && !score_checked) {
            if (game->score > game->high_score) {
                game->high_score = game->score;
                highscore_save(game->high_score);
            }
            score_checked = true;
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);

        draw_field(&renderer);
        draw_food(&game->food, &renderer);
        draw_hud(&renderer, game->score, game->high_score, game->paused, audio.muted);

        if (!started) {
            draw_start_screen();
        } else if (game->over) {
            const char *msg = game->won ? "You win!  Press R" : "Game over!  Press R";
            int font = 30;
            int w = MeasureText(msg, font);
            int field = GRID_SIZE * TILE_SIZE;
            DrawRectangle(0, 0, field, field, Fade(BLACK, 0.5f));
            DrawText(msg, (field - w) / 2, field / 2 - font / 2, font, RAYWHITE);
        } else {
            draw_snake(&game->snake, &renderer);
        }
        EndDrawing();
    }

    game_destroy(game);
    audio_unload(&audio);
    render_unload(&renderer);
    CloseWindow();
    return 0;
}
