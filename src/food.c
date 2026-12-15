#include "food.h"
#include "globals.h"
#include "render.h"

#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

bool place_food(Snake *snake, Food *food) {
    srand(time(0));
    bool occupied[GRID_SIZE][GRID_SIZE] = {0};
    for (int i = 0; i < snake->length; i++)
        occupied[snake->segments[i].y][snake->segments[i].x] = true;

    int free_x[GRID_SIZE * GRID_SIZE], free_y[GRID_SIZE * GRID_SIZE];
    int free_count = 0;
    for (int y = 1; y < GRID_SIZE - 1; y++)
        for (int x = 1; x < GRID_SIZE - 1; x++)
            if (!occupied[y][x] && !(x == food->x && y == food->y)) {
                free_x[free_count] = x;
                free_y[free_count] = y;
                free_count++;
            }

    if (free_count == 0)
        return false;

    int pick = rand() % free_count;
    food->x = free_x[pick];
    food->y = free_y[pick];
    return true;
}

void draw_food(const Food *food, const Renderer *renderer) {
    draw_tile(renderer, TILE_APPLE, food->x, food->y, TILE_N);
}