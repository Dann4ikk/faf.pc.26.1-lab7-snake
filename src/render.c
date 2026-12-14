#include "render.h"
#include "globals.h"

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
