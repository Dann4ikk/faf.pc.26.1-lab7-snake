#include "food.h"
#include "globals.h"
#include "render.h"

#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

void place_food(Snake *snake, Food *food) {
    srand(time(0));
    int randX, randY;
    bool isNotValid = true;
    bool foodOnSnake;

    while (isNotValid) {
        foodOnSnake = false;
        randX = rand() % (GRID_SIZE-2)+1, randY = rand() % (GRID_SIZE-2)+1;
        if (randX == food->x && randX == food->y) continue;

        for (int i = 0; i < snake->length; i++) {
            Segment segment = snake->segments[i];
            if (segment.x == randX && segment.y == randY) {
                foodOnSnake = true;
                break;
            }
        }
        
        if (!foodOnSnake) isNotValid = false;
    }

    food->x = randX, food->y = randY;
}

void draw_food(const Food *food, const Renderer *renderer) {
    draw_tile(renderer, TILE_APPLE, food->x, food->y, TILE_N);
}