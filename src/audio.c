#include "audio.h"

static const char *const MUSIC_PATH = "assets/music.mp3";

bool audio_load(Audio *audio)
{
    *audio = (Audio){0};

    InitAudioDevice();
    if (!IsAudioDeviceReady())
        return false;

    audio->music = LoadMusicStream(MUSIC_PATH);
    if (!IsMusicValid(audio->music))
    {
        CloseAudioDevice();
        audio->music = (Music){0};
        return false;
    }

    audio->music.looping = true;
    PlayMusicStream(audio->music);
    audio->ready = true;
    return true;
}

void audio_unload(Audio *audio)
{
    if (audio->ready)
    {
        UnloadMusicStream(audio->music);
        CloseAudioDevice();
    }
    *audio = (Audio){0};
}

void audio_update(Audio *audio)
{
    if (audio->ready)
        UpdateMusicStream(audio->music);
}

void audio_toggle_mute(Audio *audio)
{
    audio->muted = !audio->muted;
    if (audio->ready)
        SetMasterVolume(audio->muted ? 0.0f : 1.0f);
}
