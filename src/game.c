#include "game.h"
#include "globals.h"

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
