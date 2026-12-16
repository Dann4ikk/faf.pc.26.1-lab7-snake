#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

#include "raylib.h"

typedef struct Audio
{
  Music music;
  Sound eat;
  Sound turn;
  Sound hit;
  bool ready;
  bool muted;
} Audio;

bool audio_load(Audio *audio);

void audio_unload(Audio *audio);

void audio_update(Audio *audio);

void audio_toggle_mute(Audio *audio);

void audio_play_eat(const Audio *audio);

void audio_play_turn(const Audio *audio);

void audio_play_hit(const Audio *audio);

#endif
