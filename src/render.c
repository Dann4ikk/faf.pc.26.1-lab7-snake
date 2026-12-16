#include "render.h"
#include "globals.h"

#include <stdio.h>

bool render_load(Renderer *renderer)
{
    static const char *const paths[TILE_COUNT] = {
        [TILE_GRASS_LIGHT] = "assets/grass_light.png",
        [TILE_GRASS_DARK] = "assets/grass_dark.png",
        [TILE_BUSH] = "assets/bush.png",
        [TILE_APPLE] = "assets/apple.png",
        [TILE_SNAKE_HEAD] = "assets/snake_head.png",
        [TILE_SNAKE_BODY] = "assets/snake_body.png",
        [TILE_SNAKE_CURVE] = "assets/snake_curve.png",
        [TILE_SNAKE_TAIL] = "assets/snake_tail.png",
    };

    *renderer = (Renderer){0};
    for (int i = 0; i < TILE_COUNT; i++)
    {
        renderer->textures[i] = LoadTexture(paths[i]);
        if (!IsTextureValid(renderer->textures[i]))
        {
            render_unload(renderer);
            return false;
        }
    }
    return true;
}

void render_unload(Renderer *renderer)
{
    for (int i = 0; i < TILE_COUNT; i++)
    {
        if (renderer->textures[i].id != 0)
            UnloadTexture(renderer->textures[i]);
    }
    *renderer = (Renderer){0};
}

void draw_tile(const Renderer *renderer, Tile tile, int x, int y, TileOrientation orientation)
{
    if ((unsigned)tile >= TILE_COUNT || (unsigned)orientation > TILE_W ||
        x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE)
        return;

    Texture2D texture = renderer->textures[tile];
    Rectangle source = {0, 0, texture.width, texture.height};
    Vector2 center = {TILE_SIZE / 2.0f, TILE_SIZE / 2.0f};
    Rectangle destination = {
        x * TILE_SIZE + center.x, y * TILE_SIZE + center.y,
        TILE_SIZE, TILE_SIZE};

    DrawTexturePro(texture, source, destination, center, orientation * 90.0f, WHITE);
}

void draw_start_screen()
{
    int field = GRID_SIZE * TILE_SIZE;

    DrawRectangle(0, 0, field, field, Fade(BLACK, 0.6f));

    const char *title = "Snack for Snek";
    int title_size = field / 9;
    int y = field / 6;
    DrawText(title, (field - MeasureText(title, title_size)) / 2, y, title_size, GOLD);

    const char *controls[] = {
        "Move: WASD / Arrow keys",
        "Pause: P",
        "Restart: R",
        "Mute: M",
        "Quit: Esc",
    };
    int size = field / 18;
    y += title_size + size * 2;
    for (int i = 0; i < (int)(sizeof controls / sizeof controls[0]); i++)
    {
        DrawText(controls[i], (field - MeasureText(controls[i], size)) / 2, y, size, RAYWHITE);
        y += size + size / 2;
    }

    if ((int)(GetTime() * 2) % 2 == 0)
    {
        const char *prompt = "Press Enter to start";
        y += size;
        DrawText(prompt, (field - MeasureText(prompt, size)) / 2, y, size, RAYWHITE);
    }
}

void draw_hud(const Renderer *renderer, int score, int high_score, bool paused, bool muted)
{
    int top = GRID_SIZE * TILE_SIZE;
    int width = GRID_SIZE * TILE_SIZE;
    int font_size = HUD_HEIGHT * 6 / 10;
    int text_y = top + (HUD_HEIGHT - font_size) / 2;

    DrawRectangle(0, top, GRID_SIZE * TILE_SIZE, HUD_HEIGHT, (Color){40, 60, 30, 255});

    Texture2D apple = renderer->textures[TILE_APPLE];
    Rectangle source = {0, 0, apple.width, apple.height};
    Rectangle icon = {8, top + 4, HUD_HEIGHT - 8, HUD_HEIGHT - 8};
    DrawTexturePro(apple, source, icon, (Vector2){0, 0}, 0.0f, WHITE);

    char text[32];
    snprintf(text, sizeof text, "%d", score);
    DrawText(text, 8 + HUD_HEIGHT, text_y, font_size, RAYWHITE);

    snprintf(text, sizeof text, "Best: %d", high_score);
    int best_x = width - MeasureText(text, font_size) - 8;
    DrawText(text, best_x, text_y, font_size, GOLD);

    if (paused)
    {
        int bar_w = font_size / 4;
        int gap = bar_w;
        int symbol_w = bar_w * 2 + gap;
        int x = best_x - symbol_w - 12;
        DrawRectangle(x, text_y, bar_w, font_size, RAYWHITE);
        DrawRectangle(x + bar_w + gap, text_y, bar_w, font_size, RAYWHITE);
    }

    if (muted)
    {
        const char *label = "Muted";
        DrawText(label, (width - MeasureText(label, font_size)) / 2, text_y, font_size, LIGHTGRAY);
    }
}
