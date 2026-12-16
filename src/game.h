#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#include "snake.h"
#include "food.h"

enum
{
    TURN_QUEUE_SIZE = 3
};

typedef struct Game
{
    Snake snake;
    Food food;
    int score;
    int high_score;
    Direction turns[TURN_QUEUE_SIZE];
    int turn_count;
    float move_timer;
    bool over;
    bool won;
    bool paused;
    bool turned;
    bool ate;
    bool crashed;
} Game;

Game *game_create(void);

void game_destroy(Game *game);

void game_update(Game *game, float dt);

bool game_reset(Game *game);

#endif
