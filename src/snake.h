#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include "globals.h"

typedef enum SegmentType
{
  SEGMENT_HEAD,
  SEGMENT_BODY,
  SEGMENT_CURVE,
  SEGMENT_TAIL
} SegmentType;

typedef struct Segment
{
  int x;
  int y;
  SegmentType type;
} Segment;

typedef enum Direction
{
  DIR_UP,
  DIR_RIGHT,
  DIR_DOWN,
  DIR_LEFT
} Direction;

typedef struct Snake
{
  Segment *segments;
  int segment_capacity;
  int length;
  Direction direction;
} Snake;

#endif