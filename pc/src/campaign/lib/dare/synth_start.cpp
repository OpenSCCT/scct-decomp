// synth_start.cpp -- starts the synthetic sounds of an object (sound3d.c)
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
#define GLayerParam s_LayerParam
static MultiLayerControl GLayerParam;
#define GPlayingEvents s_PlayingEvents
static LinkedList<PlayingEvent> GPlayingEvents;
#define GEventsDisabled s_EventsDisabled
static int GEventsDisabled;
#define GNextDisabledEvent s_NextDisabledEvent
static long GNextDisabledEvent;
#define GMicrophoneCount s_MicrophoneCount
static long GMicrophoneCount;
#define GSoundInitialized s_SoundInitialized
static int GSoundInitialized;
#define GNextSynthId s_NextSynthId
static long GNextSynthId;
static ObjectType *GObjectTypeTable;

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void SetLastEvent(long object_type, const SoundEvent *event);
void GetObjectParam(long sub_object, VoiceParam *param, void *object, long object_type);
void CompleteParam(VoiceParam *param, PlayingEvent *playing);
tdstBlockResourceMem *GetEventResource(const SoundEvent *event);
SndReal GetEventFade(const SoundEvent *event);
SND_tdeFadeType GetEventFadeType(const SoundEvent *event);
long NewEventId();
PlayingEvent *FindEvent(long id);
PlayingEvent *NewEvent(long sub_object, void *object, long object_type, SoundEvent *event);
void AddEvent(PlayingEvent *playing);
void KeepObjectVolume(void *object, long object_type);
void RemoveUnusedVolume(PlayingEvent *playing);
void StopSound(PlayingEvent *playing);
SndReal GetSoundTime(PlayingEvent *playing);
int StartStopAndGo(long sub_object, void *object, long object_type, SoundEvent *event,
                          long unused,
                          float fade_in, SND_tdeFadeType fade_type, long start,
                              const VoiceParam *param,
                          PlayingEvent **result);
int StartThemeChange(SoundEvent *event);
int StartStop(void *object, long object_type, SoundEvent *event);
int StartStopAll(void *object, long object_type, SoundEvent *event);
int StartSwitch(long sub_object, void *object, long object_type, SoundEvent *event,
                       long unused,
                       float fade_in, SND_tdeFadeType fade_type, long start,
                           const VoiceParam *param,
                       PlayingEvent **result);
int StartVolumeChange(void *object, long object_type, SoundEvent *event);

static void StopEvent(PlayingEvent **playing);

// FindSynth: the synthesized sound of a kind that an object makes
static PlayingEvent *FindSynth(void *object, long object_type, long synth_kind)
{
    PlayingEvent *playing;

    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object == object && playing->object_type == object_type
            && playing->kind == PLAYING_RESOURCE
            && playing->sound.synth_kind == synth_kind) {
            return playing;
        }
    }
    return 0;
}

// GetImpactParam
static int GetImpactParam(PlayingEvent *playing, SynthParam *param)
{
    SynthCallback callback = GObjectTypeTable[playing->object_type].synth.impact;

    if (!callback) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid Synth Impact Callback.");
        return 0;
    }
    callback(playing->object, param);
    return 1;
}

// GetRollingParam
static int GetRollingParam(PlayingEvent *playing, SynthParam *param)
{
    SynthCallback callback = GObjectTypeTable[playing->object_type].synth.rolling;

    if (!callback) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid Synth Rolling Callback.");
        return 0;
    }
    callback(playing->object, param);
    return 1;
}

// GetScrapingParam
static int GetScrapingParam(PlayingEvent *playing, SynthParam *param)
{
    SynthCallback callback = GObjectTypeTable[playing->object_type].synth.scraping;

    if (!callback) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid Synth Scraping Callback.");
        return 0;
    }
    callback(playing->object, param);
    return 1;
}

// GetSynthId: the number that synthesized sounds of one object and resource share
static long GetSynthId(PlayingEvent *playing)
{
    PlayingEvent *other;

    if (!playing->event->synth_kind) {
        return -1;
    }
    for (other = GPlayingEvents.first; other; other = other->next) {
        switch (other->kind) {
        case PLAYING_RESOURCE:
            if (other->object == playing->object && other->object_type == playing->object_type
                && other->event->synth_kind && other->sound.resource == playing->sound.resource) {
                return other->sound.synth_id;
            }
            break;
        }
    }
    return GNextSynthId++;
}

// StopSwitch
static void StopSwitch(PlayingEvent **playing)
{
    if ((*playing)->selection.playing) {
        StopEvent(&(*playing)->selection.playing);
    }
}

// StopStopAndGo: stops the events that still had to end and the one that followed
static void StopStopAndGo(PlayingEvent **playing)
{
    EventId *item = (*playing)->stop_and_go.stopped.first;
    EventId *next;
    PlayingEvent *stopped;

    if (item) {
        for (next = item->next; item; item = next, next = item ? item->next : 0) {
            stopped = FindEvent(item->id);
            if (stopped) {
                StopEvent(&stopped);
            }
            REMOVE_FROM_LIST(item);
            SND_fn_vFreeSnd(item);
        }
    }
    if ((*playing)->stop_and_go.playing) {
        StopEvent(&(*playing)->stop_and_go.playing);
    }
}

// StopEvent: ends an event and releases its record
static void StopEvent(PlayingEvent **playing)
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

// StartSynth: starts or ends a synthesized sound; null when there is nothing left to play
static ResourceVoice *StartSynth(PlayingEvent **playing, const VoiceParam *param, long synth_kind)
{
    PlayingEvent *started = *playing;
    SynthParam synth_param;

    if (!started) {
        return NO_VOICE;
    }
    started->sound.synth_kind = synth_kind;
    started->sound.synth_id = GetSynthId(started);
    switch (synth_kind) {
    case SYNTH_IMPACT:
        if (GetImpactParam(started, &synth_param)) {
            return (ResourceVoice *)GetSynthPlayer()->StartImpact(started->sound.synth_id, &started->sound.resource,
                                                 param,
                                                 &synth_param, started->event->owner,
                                                     started->event->unk_54);
        }
        break;
    case SYNTH_ROLLING:
        if (GetRollingParam(started, &synth_param)) {
            return (ResourceVoice *)GetSynthPlayer()->StartRolling(started->sound.synth_id, &started->sound.resource,
                                                  param,
                                                  &synth_param, started->event->owner,
                                                      started->event->unk_54);
        }
        break;
    case SYNTH_SCRAPING:
        if (GetScrapingParam(started, &synth_param)) {
            return (ResourceVoice *)GetSynthPlayer()->StartScraping(started->sound.synth_id,
                                                   &started->sound.resource, param,
                                                   &synth_param, started->event->owner,
                                                       started->event->unk_54);
        }
        break;
    case SYNTH_STOP_ROLLING: {
        PlayingEvent *ended = FindSynth(started->object, started->object_type, SYNTH_ROLLING);
        if (ended && !GetSynthPlayer()->StopRolling((SynthVoice *)ended->sound.voice)) {
            ended->sound.voice = NO_VOICE;
            StopEvent(&ended);
        }
        StopEvent(&started);
        *playing = 0;
        return 0;
    }
    case SYNTH_STOP_SCRAPING: {
        PlayingEvent *ended = FindSynth(started->object, started->object_type, SYNTH_SCRAPING);
        if (ended && !GetSynthPlayer()->StopScraping((SynthVoice *)ended->sound.voice)) {
            ended->sound.voice = NO_VOICE;
            StopEvent(&ended);
        }
        StopEvent(&started);
        *playing = 0;
        return 0;
    }
    }
    return NO_VOICE;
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
