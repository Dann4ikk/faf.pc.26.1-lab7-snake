#include "snake.h"
#include "food.h"
#include "globals.h"

#include <stdbool.h>
#include <stdlib.h>

bool snake_create(Snake *snake, int head_x, int head_y)
{
  *snake = (Snake){0};

  snake->segments = malloc(6 * sizeof *snake->segments);
  if (snake->segments == NULL)
    return false;

  snake->segment_capacity = 6;
  snake->length = 3;
  snake->direction = DIR_RIGHT;

  snake->segments[0] = (Segment){head_x, head_y};
  snake->segments[1] = (Segment){head_x - 1, head_y};
  snake->segments[2] = (Segment){head_x - 2, head_y};

  return true;
}

void snake_destroy(Snake *snake)
{
  free(snake->segments);
  *snake = (Snake){0};
}

Direction direction_between(Segment from, Segment to)
{
  if (to.x > from.x)
    return DIR_RIGHT;
  if (to.x < from.x)
    return DIR_LEFT;
  if (to.y > from.y)
    return DIR_DOWN;
  return DIR_UP;
}

Direction opposite(Direction direction)
{
  return (Direction)((direction + 2) % 4);
}

TileOrientation orientation_of(Direction direction)
{
  return (TileOrientation)direction;
}

TileOrientation curve_orientation(Direction side_a, Direction side_b)
{
  bool b_follows_a = side_b == (side_a + 1) % 4;
  return orientation_of(b_follows_a ? side_a : side_b);
}

void draw_body_segment(const Renderer *renderer,
                       Segment previous, Segment current, Segment next)
{
  Direction to_previous = direction_between(current, previous);
  Direction to_next = direction_between(current, next);

  if (to_next == opposite(to_previous))
  {
    bool vertical = to_previous == DIR_UP || to_previous == DIR_DOWN;
    draw_tile(renderer, TILE_SNAKE_BODY, current.x, current.y, vertical ? TILE_N : TILE_E);
  }
  else
  {
    draw_tile(renderer, TILE_SNAKE_CURVE, current.x, current.y,
              curve_orientation(to_previous, to_next));
  }
}

void draw_snake(const Snake *snake, const Renderer *renderer)
{
  if (snake->segments == NULL || snake->length < 2)
    return;

  const Segment *segments = snake->segments;
  Segment head = segments[0];
  Segment neck = segments[1];
  Segment tail = segments[snake->length - 1];
  Segment before_tail = segments[snake->length - 2];

  draw_tile(renderer, TILE_SNAKE_HEAD, head.x, head.y,
            orientation_of(direction_between(neck, head)));

  for (int i = 1; i < snake->length - 1; i++)
    draw_body_segment(renderer, segments[i - 1], segments[i], segments[i + 1]);

  draw_tile(renderer, TILE_SNAKE_TAIL, tail.x, tail.y,
            orientation_of(direction_between(tail, before_tail)));
}

void move_snake(Snake *snake)
{
  int last = snake->grow_pending ? snake->length : snake->length - 1;
  for (int i = last; i > 0; i--)
    snake->segments[i] = snake->segments[i - 1];

  if (snake->grow_pending)
  {
    snake->length++;
    snake->grow_pending = false;
  }

  Segment *head = &snake->segments[0];
  switch (snake->direction)
  {
  case DIR_UP:
    head->y--;
    break;
  case DIR_RIGHT:
    head->x++;
    break;
  case DIR_DOWN:
    head->y++;
    break;
  case DIR_LEFT:
    head->x--;
    break;
  }
}

bool grow_snake(Snake *snake)
{
  if (snake->length + 1 > snake->segment_capacity)
  {
    int new_capacity = snake->segment_capacity * 2;
    Segment *segments = realloc(snake->segments, new_capacity * sizeof *segments);
    if (segments == NULL)
      return false;

    snake->segments = segments;
    snake->segment_capacity = new_capacity;
  }

  snake->grow_pending = true;
  return true;
}

bool snake_won(const Snake *snake) {
  return snake->length == (GRID_SIZE-2) * (GRID_SIZE-2);
}

bool snake_hit_wall(const Snake *snake)
{
  Segment head = snake->segments[0];
  return head.x <= 0 || head.x >= GRID_SIZE - 1 ||
         head.y <= 0 || head.y >= GRID_SIZE - 1;
}

bool snake_hit_self(const Snake *snake)
{
  Segment head = snake->segments[0];
  for (int i = 1; i < snake->length; i++)
  {
    if (snake->segments[i].x == head.x && snake->segments[i].y == head.y)
      return true;
  }
  return false;
}

bool snake_reached_food(Snake *snake, const Food *food)
{
  Segment head = snake->segments[0];
  return head.x == food->x && head.y == food->y;
}
