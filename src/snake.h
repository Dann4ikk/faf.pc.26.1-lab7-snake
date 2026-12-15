#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include "render.h"

struct Food;

typedef enum Direction
{
  DIR_UP,
  DIR_RIGHT,
  DIR_DOWN,
  DIR_LEFT
} Direction;

typedef struct Segment
{
  int x;
  int y;
} Segment;

typedef struct Snake
{
  Segment *segments;
  int segment_capacity;
  int length;
  Direction direction;
  bool grow_pending;
} Snake;

bool snake_create(Snake *snake, int head_x, int head_y);

void snake_destroy(Snake *snake);

Direction opposite(Direction direction);

void draw_snake(const Snake *snake, const Renderer *renderer);

void move_snake(Snake *snake);

bool grow_snake(Snake *snake);

bool snake_won(const Snake *snake);

bool snake_hit_wall(const Snake *snake);

bool snake_hit_self(const Snake *snake);

bool snake_reached_food(Snake *snake, const struct Food *food);

#endif