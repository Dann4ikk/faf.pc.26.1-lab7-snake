#include "highscore.h"
#include "raylib.h"

#include <stdio.h>

#define HIGHSCORE_FILE TextFormat("%shighscore.txt", GetApplicationDirectory())

int highscore_load(void)
{
    FILE *file = fopen(HIGHSCORE_FILE, "r");
    if (file == NULL)
        return 0;

    int score = 0;
    if (fscanf(file, "%d", &score) != 1 || score < 0)
        score = 0;
    fclose(file);
    return score;
}

void highscore_save(int score)
{
    FILE *file = fopen(HIGHSCORE_FILE, "w");
    if (file == NULL)
        return;
    fprintf(file, "%d\n", score);
    fclose(file);
}