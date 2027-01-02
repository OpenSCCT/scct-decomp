// event_creation.cpp -- creates the playing events of an object (sound3d.c)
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

#define MAX_PLAYING_EVENTS 64

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
#define GSpareItemCount s_SpareItemCount
#pragma bss_seg(".bss$00")
static long GSpareItemCount;
#pragma data_seg(".data$entry0")
static long GNextEventId = 1;
#pragma bss_seg()
#pragma data_seg()

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void SetLastEvent(long object_type, const SoundEvent *event);
void AddEvent(PlayingEvent *playing);
void KeepObjectVolume(void *object, long object_type);
void StopEvent(PlayingEvent **playing);
int CollectStoppedEvents(PlayingEvent *playing);
void EndStoppedEvents(PlayingEvent *playing, float time, SND_tdeFadeType fade_type);
int StartThemeChange(SoundEvent *event);
int StartStop(void *object, long object_type, SoundEvent *event);
int StartStopAll(void *object, long object_type, SoundEvent *event);
int StartSwitch(long sub_object, void *object, long object_type, SoundEvent *event,
                       long unused,
                       float fade_in, SND_tdeFadeType fade_type, long start,
                           const VoiceParam *param,
                       PlayingEvent **result);
int StartSound(long sub_object, void *object, long object_type, SoundEvent *event,
                      float fade_in,
                      SND_tdeFadeType fade_type, long start, long synth_kind,
                          const VoiceParam *param,
                      PlayingEvent **result);
int StartVolumeChange(void *object, long object_type, SoundEvent *event);

static int StartEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                      long unused,
                      float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind,
                      const VoiceParam *param, PlayingEvent **result);

// GetSwitchPriority: the place of a new event among those of the same object
static long GetSwitchPriority(void *object, long object_type, const SoundEvent *event)
{
    PlayingEvent *playing;
    long highest = 0;

    if (!event->priority) {
        return -1;
    }
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        long priority;

        switch (playing->kind) {
        case PLAYING_RESOURCE:
            if (playing->object == object && playing->object_type == object_type
                && playing->event->priority) {
                return playing->sound.priority;
            }
            priority = playing->sound.priority;
            break;
        case PLAYING_SWITCH: {
            PlayingEvent *inner = playing->selection.playing;

            if (!inner) {
                continue;
            }
            if (inner->object == object && inner->object_type == object_type
                && inner->event->priority) {
                return playing->selection.playing->sound.priority;
            }
            priority = inner->sound.priority;
            break;
        }
        case PLAYING_STOP_AND_GO: {
            PlayingEvent *inner = playing->stop_and_go.playing;

            if (!inner) {
                continue;
            }
            if (inner->object == object && inner->object_type == object_type
                && inner->event->priority) {
                return playing->stop_and_go.playing->sound.priority;
            }
            priority = inner->sound.priority;
            break;
        }
        default:
            continue;
        }
        if (priority != -1 && highest < priority) {
            highest = priority;
        }
    }
    return highest + 1;
}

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

// GetEventPitch: 1 with the random part the event asks for
static SndReal GetEventPitch(const SoundEvent *event)
{
    SndReal range;

    switch (event->type) {
    case EVENT_PLAY:
        range = event->play.period;
        break;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        range = event->extra.period;
        break;
    default:
        return 0x10000;
    }
    if (range) {
        return GetRandomReal(range * 2) + 0x10000 - range;
    }
    return 0x10000;
}

// NewEventId
static long NewEventId()
{
    long id = GNextEventId;

    if (++GNextEventId == -1) {
        GNextEventId = 1;
    }
    return id;
}

// NewEvent: creates the record of an event that starts to play
static PlayingEvent *NewEvent(long sub_object, void *object, long object_type, SoundEvent *event)
{
    PlayingEvent *playing;

    if (GPlayingEvents.count >= MAX_PLAYING_EVENTS + 1) {
        SND_fn_vDisplayErrorEx(E_uwSndTooManyEvents, "", 3);
        return 0;
    }
    playing = (PlayingEvent *)SND_fn_pvMallocSnd(sizeof(PlayingEvent));
    if (playing) {
        playing->sub_object = sub_object;
        playing->object = object;
        playing->next = 0;
        playing->previous = 0;
        playing->list = 0;
        playing->forget_volume = 0;
        playing->active = 1;
        playing->stopping = 0;
        playing->object_type = object_type;
        playing->id = NewEventId();
        playing->event = event;
        playing->selectors_read = 0;
        playing->pause.paused = 0;
        playing->pause.type = SND_E_FADE_LINEAR;
        playing->pause.timer = SND_TIMER_NONE;
        playing->pause.duration = 0;
        playing->pause.state = PAUSE_NONE;
        playing->pause_count = 0;
        playing->resume_requested = 0;
        SND_fn_vMemsetSnd(&playing->sound, 0, sizeof(playing->sound));
        switch (playing->event->type) {
        case EVENT_PLAY:
        case EVENT_PLAY_PITCHED:
        case EVENT_PLAY_VOLUME:
        case EVENT_PLAY_PANNED:
        case EVENT_PLAY_ALL_EXTRAS:
            playing->kind = PLAYING_RESOURCE;
            playing->sound.fade_in.timer = SND_TIMER_NONE;
            playing->sound.fade_in.paused = 0;
            playing->sound.fade_in.type = SND_E_FADE_LINEAR;
            playing->sound.fade_in.duration = 0;
            playing->sound.fade_in.elapsed = 0;
            playing->sound.fade_in.state = 0;
            playing->sound.fade_out.timer = SND_TIMER_NONE;
            playing->sound.fade_out.paused = 0;
            playing->sound.fade_out.type = SND_E_FADE_LINEAR;
            playing->sound.fade_out.duration = 0;
            playing->sound.fade_out.elapsed = 0;
            playing->sound.fade_out.state = 0;
            playing->sound.voice = NO_VOICE;
            playing->sound.priority = GetSwitchPriority(object, object_type, event);
            playing->sound.pitch = GetEventPitch(event);
            playing->sound.resource = GetEventResource(event);
            playing->sound.synth_kind = SYNTH_NONE;
            playing->sound.synth_id = -1;
            break;
        case EVENT_SWITCH:
            playing->kind = PLAYING_SWITCH;
            playing->selection.value = -2;
            playing->selection.playing = 0;
            break;
        case EVENT_STOP_AND_GO:
            playing->kind = PLAYING_STOP_AND_GO;
            playing->stop_and_go.playing = 0;
            playing->stop_and_go.stopped.first = 0;
            playing->stop_and_go.stopped.count = 0;
            playing->stop_and_go.stopped.last = 0;
            break;
        }
    }
    return playing;
}

// StartStopAndGo: ends events of an object and starts another now or when they have ended
static int StartStopAndGo(long sub_object, void *object, long object_type, SoundEvent *event,
                          long unused,
                          float fade_in, SND_tdeFadeType fade_type, long start,
                              const VoiceParam *param,
                          PlayingEvent **result)
{
    PlayingEvent *playing;
    SndReal fade;
    int at_once;

    *result = 0;
    fade = event->stop_and_go.fade;
    at_once = 0;
    if (fade == DEFAULT_TIME) {
        fade = GetDefaultCrossFade();
        if (!fade) {
            at_once = 1;
        }
    } else if (!fade || event->stop_and_go.no_wait
               || !event->stop_and_go.stop_all && !event->stop_and_go.stopped->can_fade_out) {
        at_once = 1;
    }
    playing = NewEvent(sub_object, object, object_type, event);
    if (!playing) {
        return 0;
    }
    if (!at_once && CollectStoppedEvents(playing)) {
        playing->stop_and_go.playing = 0;
        EndStoppedEvents(playing, fade_in, fade_type);
        *result = playing;
        return 1;
    }
    EndStoppedEvents(playing, fade_in, fade_type);
    if (!StartEvent(sub_object, object, object_type, event->stop_and_go.started, unused, 0.0f,
                    SND_E_FADE_LINEAR,
                    start, 0, param, &playing->stop_and_go.playing)) {
        StopEvent(&playing);
        return 0;
    }
    *result = playing;
    return 1;
}

// NewSpareItem
SpareItem *NewSpareItem()
{
    SpareItem *item;

    ENTER_SOUND(7032);
    if (!GSpareItemCount) {
        GSpareItems.first = 0;
        GSpareItems.last = 0;
        GSpareItems.count = 0;
    }
    item = (SpareItem *)SND_fn_pvMallocSnd(sizeof(SpareItem));
    SND_fn_vMemsetSnd(item, 0, sizeof(SpareItem));
    item->next = 0;
    item->previous = 0;
    item->list = 0;
    APPEND_TO_LIST(GSpareItems, item);
    item->value = 0;
    GSpareItemCount++;
    QUIT_SOUND();
    return item;
}

// StartEvent: does what an event asks for
static int StartEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                      long unused,
                      float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind,
                      const VoiceParam *param, PlayingEvent **result)
{
    *result = 0;
    if (!event->loaded) {
        char message[128];

        sprintf(message, "Sound3D cannot play event 0x%x; event is not loaded.", event->id);
        SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        return 0;
    }
    switch (event->type) {
    case EVENT_PLAY:
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
    case EVENT_PLAY_ALL_EXTRAS:
        return StartSound(sub_object, object, object_type, event, fade_in, fade_type, start,
                          synth_kind, param,
                          result);
    case EVENT_SWITCH:
        return StartSwitch(sub_object, object, object_type, event, unused, fade_in, fade_type,
                           start, param, result);
    case EVENT_STOP_AND_GO:
        return StartStopAndGo(sub_object, object, object_type, event, unused, fade_in, fade_type,
                              start, param,
                              result);
    case EVENT_STOP:
        return StartStop(object, object_type, event);
    case EVENT_STOP_ALL:
        return StartStopAll(object, object_type, event);
    case EVENT_CHANGE_THEME:
        return StartThemeChange(event);
    case EVENT_CHANGE_VOLUME:
        return StartVolumeChange(object, object_type, event);
    default:
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfEvent, "");
        return 0;
    }
}

// PlayObjectEvent: plays an event for an object and gives its number
static long PlayObjectEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                            long unused,
                            float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind)
{
    PlayingEvent *playing;
    long id;

    if (!GSoundInitialized) {
        return -1;
    }
    if (!event) {
        return -1;
    }
    if (GEventsDisabled) {
        return GNextDisabledEvent++;
    }
    KeepObjectVolume(object, object_type);
    if (!event->loaded) {
        char message[128];

        sprintf(message, "Sound3D cannot play event 0x%x; event is not loaded.", event->id);
        SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        return -1;
    }
    if (StartEvent(sub_object, object, object_type, event, unused, fade_in, fade_type, start,
                   synth_kind, 0,
                   &playing)) {
        if (playing) {
            AddEvent(playing);
            id = playing->id;
        } else {
            id = NewEventId();
        }
    } else {
        id = -1;
    }
    SetLastEvent(object_type, event);
    return id;
}

// PlaySynthEvent: plays an event whose sound is synthesized
long PlaySynthEvent(void *object, long object_type, SoundEvent *event, long unused, long synth_kind,
                    float fade_in, SND_tdeFadeType fade_type)
{
    long id;

    ENTER_SOUND(6225);
    id = PlayObjectEvent(NO_SUB_OBJECT, object, object_type, event, unused, fade_in, fade_type,
                         NO_START,
                         synth_kind);
    QUIT_SOUND();
    return id;
}
