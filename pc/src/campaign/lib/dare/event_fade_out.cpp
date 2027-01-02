// event_fade_out.cpp -- stops a playing event, at once or with a fade (sound3d.c)
#include "sound3d_player.h"
#include <stdio.h>
#include <string.h>

#define SOUND3D_FILE                                                                               \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private\\engine\\common" \
    "\\src\\sound3d.c"

#define ENTER_SOUND(line)                                                                          \
    do {                                                                                           \
        SND_fn_vEnterCriticalSectionThreadSnd_();                                                  \
        SND_fn_vMouchardThreadsnd(SOUND3D_FILE, line);                                             \
    } while (0)

#define QUIT_SOUND() SND_fn_vQuitCriticalSectionThreadSnd()

#define DESTROY_FADE_TIMER(fade)                                                                   \
    do {                                                                                           \
        SND_fn_vDestroyTimer((fade).timer);                                                        \
        (fade).timer = SND_TIMER_NONE;                                                             \
    } while (0)

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void StopSynth(PlayingEvent *playing);
void ForgetTypeVolumes(long object_type);
void RemoveUnusedVolume(PlayingEvent *playing);
void StopStopAndGo(PlayingEvent **playing);

void StopEvent(PlayingEvent **playing);

// StopSound: stops the renderer's part of an event
static void StopSound(PlayingEvent *playing)
{
    if (playing->sound.voice != NO_VOICE) {
        if (playing->sound.synth_kind) {
            StopSynth(playing);
        } else {
            StopResourceVoice(playing->sound.voice);
        }
        playing->sound.voice = NO_VOICE;
    }
    if (playing->sound.fade_in.timer != SND_TIMER_NONE) {
        DESTROY_FADE_TIMER(playing->sound.fade_in);
    }
    if (playing->sound.fade_out.timer != SND_TIMER_NONE) {
        DESTROY_FADE_TIMER(playing->sound.fade_out);
    }
    if (playing->pause.timer != SND_TIMER_NONE) {
        SND_fn_vDestroyTimer(playing->pause.timer);
        playing->pause.timer = SND_TIMER_NONE;
        playing->pause_count = 0;
        playing->resume_requested = 0;
        playing->pause.state = PAUSE_NONE;
    }
}

// StopSwitch
static void StopSwitch(PlayingEvent **playing)
{
    if ((*playing)->selection.playing) {
        StopEvent(&(*playing)->selection.playing);
    }
}

// StopEvent: ends an event and releases its record
void StopEvent(PlayingEvent **playing)
{
    switch ((*playing)->kind) {
    case PLAYING_RESOURCE:
        StopSound(*playing);
        break;
    case PLAYING_SWITCH:
        StopSwitch(playing);
        break;
    case PLAYING_STOP_AND_GO:
        StopStopAndGo(playing);
        break;
    }
    RemoveUnusedVolume(*playing);
    REMOVE_FROM_LIST(*playing);
    SND_fn_vFreeSnd(*playing);
    *playing = 0;
}

// FadeEventOut: lets an event end after a time
static void FadeEventOut(PlayingEvent **playing, SndReal time, SND_tdeFadeType fade_type)
{
    if (!time) {
        StopEvent(playing);
        return;
    }
    switch ((*playing)->kind) {
    case PLAYING_RESOURCE:
        if ((*playing)->sound.fade_out.timer != SND_TIMER_NONE) {
            SndReal left = (*playing)->sound.fade_out.duration
                - SND_fn_rGetCurrentTime((*playing)->sound.fade_out.timer);

            if (left > time) {
                (*playing)->sound.fade_out.duration += time - left;
            }
        } else {
            (*playing)->sound.fade_out.timer = SND_fn_lCreateTimer();
            (*playing)->sound.fade_out.duration = time;
            (*playing)->sound.fade_out.elapsed = 0;
        }
        (*playing)->sound.fade_out.type = fade_type;
        break;
    case PLAYING_SWITCH:
        if ((*playing)->selection.playing) {
            FadeEventOut(&(*playing)->selection.playing, time, fade_type);
        }
        break;
    case PLAYING_STOP_AND_GO:
        if ((*playing)->stop_and_go.playing) {
            FadeEventOut(&(*playing)->stop_and_go.playing, time, fade_type);
        } else {
            StopEvent(playing);
        }
        break;
    }
}

// EndTypeEvents: ends all events of a type of objects
static void EndTypeEvents(long object_type, SndReal time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing = GPlayingEvents.first;
    PlayingEvent *previous = 0;

    while (playing) {
        if (playing->object_type == object_type) {
            FadeEventOut(&playing, time, fade_type);
            if (!playing) {
                if (previous) {
                    playing = previous->next;
                } else {
                    playing = GPlayingEvents.first;
                }
                continue;
            }
        }
        previous = playing;
        playing = playing->next;
    }
}

// StopTypeWithFade: ends all events of a type of objects
void StopTypeWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    ENTER_SOUND(5820);
    ForgetTypeVolumes(object_type);
    EndTypeEvents(object_type, FLOAT_TO_REAL(time), fade_type);
    QUIT_SOUND();
}

// IsStillPlaying: whether the sound at the end of a chain of switches plays; ends the events when not
int IsStillPlaying(PlayingEvent **playing)
{
    switch ((*playing)->kind) {
    case PLAYING_RESOURCE:
        if (IsResourceVoiceActive((*playing)->sound.voice)) {
            return 1;
        }
        (*playing)->sound.voice = NO_VOICE;
        StopEvent(playing);
        break;
    case PLAYING_STOP_AND_GO:
        if (IsStillPlaying(&(*playing)->stop_and_go.playing)) {
            return 1;
        }
        StopEvent(playing);
        break;
    case PLAYING_SWITCH:
        if (IsStillPlaying(&(*playing)->selection.playing)) {
            return 1;
        }
        StopEvent(playing);
        break;
    }
    return 0;
}
