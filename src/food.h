#ifndef FOOD_H
#define FOOD_H

#include "snake.h"

#include <stdbool.h>

typedef struct Food {
    int x;
    int y;
} Food;

void place_food(Snake *snake, Food *food);

void draw_food(const Food *food, const Renderer *renderer);

#endif