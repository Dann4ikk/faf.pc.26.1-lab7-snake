#include "field.h"
#include "globals.h"

void draw_field(const Renderer *renderer)
{
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            Tile grass = (x + y) % 2 ? TILE_GRASS_DARK : TILE_GRASS_LIGHT;
            draw_tile(renderer, grass, x, y, TILE_N);
        }
    }

    for (int x = 0; x < GRID_SIZE; x++)
    {
        draw_tile(renderer, TILE_BUSH, x, 0, TILE_N);
        draw_tile(renderer, TILE_BUSH, x, GRID_SIZE - 1, TILE_N);
    }
    for (int y = 1; y < GRID_SIZE - 1; y++)
    {
        draw_tile(renderer, TILE_BUSH, 0, y, TILE_N);
        draw_tile(renderer, TILE_BUSH, GRID_SIZE - 1, y, TILE_N);
    }
}
