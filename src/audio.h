#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

#include "raylib.h"

typedef struct Audio
{
  Music music;
  bool ready;
  bool muted;
} Audio;

// Opens the audio device and starts the looping background music.
// Returns false if audio is unavailable; the game can still run without it.
bool audio_load(Audio *audio);

void audio_unload(Audio *audio);

// Refills the music stream buffer; call once per frame.
void audio_update(Audio *audio);

void audio_toggle_mute(Audio *audio);

#endif
