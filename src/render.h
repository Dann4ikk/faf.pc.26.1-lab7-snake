#ifndef RENDER_H
#define RENDER_H

#include "raylib.h"

enum
{
  GRID_SIZE = 22,
  TILE_SIZE = 32
};

typedef enum Tile
{
  TILE_GRASS_LIGHT,
  TILE_GRASS_DARK,
  TILE_BUSH,
  TILE_APPLE,
  TILE_SNAKE_HEAD,
  TILE_SNAKE_BODY,
  TILE_SNAKE_CURVE,
  TILE_SNAKE_TAIL,
  TILE_COUNT
} Tile;

// Clockwise quarter turns from the original sprite.
typedef enum TileOrientation
{
  TILE_N,
  TILE_E,
  TILE_S,
  TILE_W
} TileOrientation;

typedef struct Renderer
{
  Texture2D textures[TILE_COUNT];
} Renderer;

bool render_load(Renderer *renderer);

void render_unload(Renderer *renderer);

void draw_tile(const Renderer *renderer, Tile tile, int x, int y, TileOrientation orientation);

#endif
