#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#include "snake.h"

enum
{
    TURN_QUEUE_SIZE = 3
};

typedef struct Game
{
    Snake snake;
    Direction turns[TURN_QUEUE_SIZE];
    int turn_count;
    float move_timer;
    bool over;
} Game;

Game *game_create(void);

void game_destroy(Game *game);

void game_update(Game *game, float dt);

#endif
