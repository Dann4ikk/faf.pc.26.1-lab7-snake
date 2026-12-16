#include "audio.h"

static const char *const MUSIC_PATH = "assets/music.mp3";
static const char *const EAT_PATH = "assets/eat_apple.wav";
static const char *const TURN_PATH = "assets/turn.wav";
static const char *const HIT_PATH = "assets/hit_lose.wav";

static void play_sound(const Audio *audio, Sound sound)
{
    if (audio->ready && IsSoundValid(sound))
        PlaySound(sound);
}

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

    audio->eat = LoadSound(EAT_PATH);
    audio->turn = LoadSound(TURN_PATH);
    audio->hit = LoadSound(HIT_PATH);

    audio->music.looping = true;
    PlayMusicStream(audio->music);
    audio->ready = true;
    return true;
}

void audio_unload(Audio *audio)
{
    if (audio->ready)
    {
        UnloadSound(audio->eat);
        UnloadSound(audio->turn);
        UnloadSound(audio->hit);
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

void audio_play_eat(const Audio *audio)
{
    play_sound(audio, audio->eat);
}

void audio_play_turn(const Audio *audio)
{
    play_sound(audio, audio->turn);
}

void audio_play_hit(const Audio *audio)
{
    play_sound(audio, audio->hit);
}
