#ifndef GAME_H
#define GAME_H

#include "snake.h"

typedef struct Game
{
    Snake snake;
} Game;

Game *game_create(void);

void game_destroy(Game *game);

#endif
