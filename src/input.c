#include "input.h"
#include "raylib.h"

bool key_to_direction(int key, Direction *out)
{
    switch (key)
    {
    case KEY_W:
    case KEY_UP:
        *out = DIR_UP;
        return true;
    case KEY_D:
    case KEY_RIGHT:
        *out = DIR_RIGHT;
        return true;
    case KEY_S:
    case KEY_DOWN:
        *out = DIR_DOWN;
        return true;
    case KEY_A:
    case KEY_LEFT:
        *out = DIR_LEFT;
        return true;
    default:
        return false;
    }
}

bool read_direction_input(Direction *out)
{
    int key;
    while ((key = GetKeyPressed()) != 0)
    {
        if (key_to_direction(key, out))
            return true;
    }
    return false;
}
