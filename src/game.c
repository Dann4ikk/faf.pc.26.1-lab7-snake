#include "game.h"
#include "globals.h"
#include "input.h"

#include <math.h>
#include <stdlib.h>

Game *game_create(void)
{
    Game *game = calloc(1, sizeof *game);
    if (game == NULL)
        return NULL;

    if (!snake_create(&game->snake, GRID_SIZE / 2, GRID_SIZE / 2))
    {
        free(game);
        return NULL;
    }
    return game;
}

void game_destroy(Game *game)
{
    if (game == NULL)
        return;

    snake_destroy(&game->snake);
    free(game);
}

Direction last_planned_direction(const Game *game)
{
    if (game->turn_count > 0)
        return game->turns[game->turn_count - 1];
    return game->snake.direction;
}

void queue_turn(Game *game, Direction direction)
{
    if (game->turn_count == TURN_QUEUE_SIZE)
        return;

    Direction previous = last_planned_direction(game);
    if (direction == previous || direction == opposite(previous))
        return;

    game->turns[game->turn_count++] = direction;
}

void apply_next_turn(Game *game)
{
    if (game->turn_count == 0)
        return;

    game->snake.direction = game->turns[0];
    for (int i = 1; i < game->turn_count; i++)
        game->turns[i - 1] = game->turns[i];
    game->turn_count--;
}

void game_update(Game *game, float dt)
{
    Direction pressed;
    while (read_direction_input(&pressed))
        queue_turn(game, pressed);

    const float step_interval = 1.0f / SNAKE_SPEED;
    game->move_timer += dt;
    if (game->move_timer < step_interval)
        return;

    game->move_timer = fmodf(game->move_timer, step_interval);
    apply_next_turn(game);
    move_snake(&game->snake);
    if (snake_reached_food(&game->snake, &game->food)) {
        grow_snake(&game->snake);
        place_food(&game->snake, &game->food);
    }

    if (snake_hit_wall(&game->snake) || snake_hit_self(&game->snake))
        game->over = true;
}
