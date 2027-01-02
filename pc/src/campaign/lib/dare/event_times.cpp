// event_times.cpp -- how long sound events take and how long they have played (sound3d.c)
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

// GetEventResource: the resource an event plays
static tdstBlockResourceMem *GetEventResource(const SoundEvent *event)
{
    tdstBlockResourceMem *resource = 0;

    switch (event->type) {
    case EVENT_PLAY:
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
    case EVENT_PLAY_ALL_EXTRAS:
        resource = event->play.resource;
        break;
    }
    return resource;
}

// GetSynthTime
static SndReal GetSynthTime(PlayingEvent *playing)
{
    SndReal time;

    switch (playing->sound.synth_kind) {
    case SYNTH_ROLLING:
        time = GetSynthPlayer()->GetRollingTime((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_SCRAPING:
        time = GetSynthPlayer()->GetScrapingTime((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_IMPACT:
        time = GetSynthPlayer()->GetImpactTime((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_STOP_ROLLING:
    case SYNTH_STOP_SCRAPING:
        time = DEFAULT_TIME;
        break;
    default:
        time = DEFAULT_TIME;
        break;
    }
    return time;
}

// GetSoundTime: how long the sound of an event has played
static SndReal GetSoundTime(PlayingEvent *playing)
{
    SndReal time;

    if (playing->sound.synth_kind) {
        time = GetSynthTime(playing);
    } else {
        time = GetResourceVoiceTime(playing->sound.voice);
    }
    return time;
}

// GetEventTime: the same in seconds, for the end of a chain of switches
static float GetEventTime(PlayingEvent *playing)
{
    SndReal time;

    switch (playing->kind) {
    case PLAYING_RESOURCE:
        time = GetSoundTime(playing);
        if (time == UNKNOWN_TIME) {
            return -2.0f;
        }
        if (time == DEFAULT_TIME) {
            return -1.0f;
        }
        return REAL_TO_FLOAT(time);
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            return GetEventTime(playing->selection.playing);
        }
        return -1.0f;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            return GetEventTime(playing->stop_and_go.playing);
        }
        return 0.0f;
    default:
        return -1.0f;
    }
}

// GetEventLength: the length in seconds of the sound of a playing event (name invented)
static float GetEventLength(PlayingEvent *playing)
{
    switch (playing->kind) {
    case PLAYING_RESOURCE:
        return REAL_TO_FLOAT(GetResourceLength(playing->sound.resource));
    case PLAYING_SWITCH:
        return -1.0f;
    case PLAYING_STOP_AND_GO:
        return -1.0f;
    default:
        return -1.0f;
    }
}

// GetPlayingTime: how long an event has played, in seconds
float GetPlayingTime(long id)
{
    PlayingEvent *playing;
    float time;

    if (GEventsDisabled) {
        return -1.0f;
    }
    if (id == -1) {
        return -1.0f;
    }
    ENTER_SOUND(6562);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->id == id) {
            break;
        }
    }
    if (playing) {
        time = GetEventTime(playing);
    } else {
        time = -2.0f;
    }
    QUIT_SOUND();
    return time;
}

// GetPlayingLength: the length of a playing event in seconds
float GetPlayingLength(long id)
{
    PlayingEvent *playing;
    float length;

    if (GEventsDisabled) {
        return -1.0f;
    }
    ENTER_SOUND(6601);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->id == id) {
            break;
        }
    }
    if (playing) {
        length = GetEventLength(playing);
    } else {
        length = -1.0f;
    }
    QUIT_SOUND();
    return length;
}

// GetLengthOfEvent: the length of an event's sound in seconds
float GetLengthOfEvent(SoundEvent *handle)
{
    SoundEvent *event = handle;
    float length;

    if (GEventsDisabled) {
        return -1.0f;
    }
    ENTER_SOUND(6645);
    switch (event->type) {
    case EVENT_PLAY:
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
    case EVENT_PLAY_ALL_EXTRAS:
        length = REAL_TO_FLOAT(GetResourceLength(GetEventResource(event)));
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 8:
    case 10:
    case 11:
        length = -1.0f;
        break;
    default:
        SND_fn_vDisplayErrorEx(E_uwSndInvalidTypeOfEvent, "Invalid sound event type.", 3);
        length = -1.0f;
        break;
    }
    QUIT_SOUND();
    return length;
}
