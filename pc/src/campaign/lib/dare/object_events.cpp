// object_events.cpp -- starts an event of an object (sound3d.c)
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

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
#pragma bss_seg(".bss$00")
static long GObjectTypeCount;
#pragma bss_seg(".bss$01")
static ObjectType *GObjectTypeTable;
#pragma bss_seg()

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void GetObjectParam(long sub_object, VoiceParam *param, void *object, long object_type);
void CompleteParam(VoiceParam *param, PlayingEvent *playing);
tdstBlockResourceMem *GetEventResource(const SoundEvent *event);
SndReal GetEventFade(const SoundEvent *event);
SND_tdeFadeType GetEventFadeType(const SoundEvent *event);
long NewEventId();
PlayingEvent *NewEvent(long sub_object, void *object, long object_type, SoundEvent *event);
void KeepObjectVolume(void *object, long object_type);
void StopEvent(PlayingEvent **playing);
SndReal GetSoundTime(PlayingEvent *playing);
int CollectStoppedEvents(PlayingEvent *playing);
void EndStoppedEvents(PlayingEvent *playing, float time, SND_tdeFadeType fade_type);
int StartThemeChange(SoundEvent *event);
int StartStop(void *object, long object_type, SoundEvent *event);
int StartStopAll(void *object, long object_type, SoundEvent *event);
SoundEvent *ChooseEvent(SoundEvent *event, long value);
ResourceVoice *StartSynth(PlayingEvent **playing, const VoiceParam *param, long synth_kind);
int StartVolumeChange(void *object, long object_type, SoundEvent *event);

static int StartEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                      long unused,
                      float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind,
                      const VoiceParam *param, PlayingEvent **result);

// SetLastEvent
static void SetLastEvent(long object_type, const SoundEvent *event)
{
    if (object_type < GObjectTypeCount && object_type >= 0) {
        GObjectTypeTable[object_type].last_event = event;
    }
}

// AddEvent: puts an event behind another of the same object, else at the end
static void AddEvent(PlayingEvent *playing)
{
    PlayingEvent *item;

    for (item = GPlayingEvents.first; item; item = item->next) {
        if (item->object == playing->object && item->object_type == playing->object_type) {
            PlayingEvent *next = item->next;

            REMOVE_FROM_LIST(playing);
            playing->next = next;
            playing->previous = item;
            item->next = playing;
            playing->list = item->list;
            if (next) {
                next->previous = playing;
                playing->list = next->list;
            } else {
                item->list->last = playing;
            }
            playing->list->count++;
            return;
        }
    }
    REMOVE_FROM_LIST(playing);
    playing->previous = GPlayingEvents.last;
    playing->list = &GPlayingEvents;
    if (!GPlayingEvents.first) {
        GPlayingEvents.first = playing;
    } else {
        GPlayingEvents.last->next = playing;
    }
    GPlayingEvents.last = playing;
    GPlayingEvents.count++;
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

// StartSwitch
static int StartSwitch(long sub_object, void *object, long object_type, SoundEvent *event,
                       long unused,
                       float fade_in, SND_tdeFadeType fade_type, long start,
                           const VoiceParam *param,
                       PlayingEvent **result)
{
    PlayingEvent *playing;
    SoundEvent *chosen;
    long value;

    *result = 0;
    value = GObjectTypeTable[object_type].callbacks.get_switch(object,
                                                            event->selection.switch_id);
    chosen = ChooseEvent(event, value);
    if (chosen) {
        playing = NewEvent(sub_object, object, object_type, event);
        if (!playing) {
            return 0;
        }
        playing->selection.value = value;
        if (!StartEvent(sub_object, object, object_type, chosen, unused, fade_in, fade_type, start,
                        0, param,
                        &playing->selection.playing)) {
            StopEvent(&playing);
            return 0;
        }
        *result = playing;
    }
    return 1;
}

// StartSound: starts the sound of an event
static int StartSound(long sub_object, void *object, long object_type, SoundEvent *event,
                      float fade_in,
                      SND_tdeFadeType fade_type, long start, long synth_kind,
                          const VoiceParam *param,
                      PlayingEvent **result)
{
    PlayingEvent *playing;
    ResourceVoice *voice;
    VoiceParam sound_param;
    SndReal duration;
    SND_tdeFadeType type;

    SND_fn_vMemsetSnd(&sound_param, 0, sizeof(sound_param));
    *result = 0;
    if (!GetEventResource(event)) {
        return 0;
    }
    playing = NewEvent(sub_object, object, object_type, event);
    if (!playing) {
        return 0;
    }
    if (fade_in > 0.0f) {
        duration = FLOAT_TO_REAL(fade_in);
        type = fade_type;
    } else {
        duration = GetEventFade(event);
        type = GetEventFadeType(event);
    }
    if (!param) {
        sound_param.iNbLinks = GMicrophoneCount;
        GetObjectParam(playing->sub_object, &sound_param, playing->object, playing->object_type);
    } else {
        SND_fn_vMemCopySnd(&sound_param, param, sizeof(sound_param));
    }
    CompleteParam(&sound_param, playing);
    if (duration > 0 || duration == DEFAULT_TIME) {
        playing->sound.fade_in.timer = SND_fn_lCreateTimer();
        playing->sound.fade_in.type = type;
        playing->sound.fade_in.duration = duration;
        playing->sound.fade_in.elapsed = 0;
        sound_param.rVol_dB = SND_VOLUME_MIN_DB;
    }
    sound_param.start = start;
    if (playing->event->synth_kind) {
        voice = StartSynth(&playing, &sound_param, synth_kind);
        if (!playing) {
            return 1;
        }
    } else {
        voice = PlayResource(playing->sound.resource, playing->sound.priority, &sound_param,
                             playing->event->owner, playing->event->unk_54, &GLayerParam);
    }
    playing->sound.voice = voice;
    if (voice == NO_VOICE) {
        StopEvent(&playing);
        return 0;
    }
    if (playing->sound.fade_in.timer != SND_TIMER_NONE && !GetSoundTime(playing)) {
        playing->sound.fade_in.paused = 1;
        SND_fn_vPauseTimer(playing->sound.fade_in.timer);
    } else {
        playing->sound.fade_in.paused = 0;
    }
    *result = playing;
    return 1;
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
