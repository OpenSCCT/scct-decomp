// event_updates.cpp -- brings the playing events and the renderer up to date (sound3d.c)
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

// Puts a fade that has ended back into its first state.
#define CLEAR_FADE(fade)                                                                           \
    do {                                                                                           \
        (fade).paused = 0;                                                                         \
        (fade).type = SND_E_FADE_LINEAR;                                                           \
        (fade).duration = 0;                                                                       \
        (fade).state = FADE_NONE;                                                                  \
        (fade).elapsed = 0;                                                                        \
    } while (0)

#define DESTROY_FADE_TIMER(fade)                                                                   \
    do {                                                                                           \
        SND_fn_vDestroyTimer((fade).timer);                                                        \
        (fade).timer = SND_TIMER_NONE;                                                             \
    } while (0)

#define TO_REAL_VECTOR(target, source)                                                             \
    do {                                                                                           \
        (target).x = FLOAT_TO_REAL((source).x);                                                    \
        (target).y = FLOAT_TO_REAL((source).y);                                                    \
        (target).z = FLOAT_TO_REAL((source).z);                                                    \
    } while (0)

// Adds attenuation to a volume in decibels and keeps it above the lowest one.
#define ADD_VOLUME(volume, change)                                                                 \
    do {                                                                                           \
        (volume) += (change);                                                                      \
        if ((volume) < SND_VOLUME_MIN_DB) {                                                        \
            (volume) = SND_VOLUME_MIN_DB;                                                          \
        }                                                                                          \
    } while (0)

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
#define GMicrophones s_Microphones
#pragma bss_seg(".bss$00")
static LinkedList<Microphone> GMicrophones;
#define GPlayingEvents s_PlayingEvents
#pragma bss_seg(".bss$01")
static LinkedList<PlayingEvent> GPlayingEvents;
#define GMicrophoneCount s_MicrophoneCount
#pragma bss_seg(".bss$02")
static long GMicrophoneCount;
#pragma bss_seg(".bss$03")
static ObjectType *GObjectTypeTable;
#pragma bss_seg()

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void TransformVector(const FloatVector *origin, const FloatVector *vector,
                            const FloatVector *axis_x,
                            const FloatVector *axis_y, const FloatVector *axis_z,
                                FloatVector *result);
void ToRealVector(SndVector *target, const FloatVector *source);
void CompleteParam(VoiceParam *param, PlayingEvent *playing);
int UpdateSynth(PlayingEvent *playing, const VoiceParam *param);
void RemoveUnusedVolume(PlayingEvent *playing);
void StopSound(PlayingEvent *playing);
void PauseEvent(PlayingEvent *playing);
SoundEvent *ChooseEvent(SoundEvent *event, long value);
void UpdateFadeIn(PlayingEvent *playing, VoiceParam *param);
void DeactivateEvent(long sub_object, void *object, long object_type);
int StartEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                      long unused,
                      float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind,
                      const VoiceParam *param, PlayingEvent **result);

void StopEvent(PlayingEvent **playing);
static int UpdateEvent(PlayingEvent **playing, const VoiceParam *param);

// GetMicrophoneParam: asks the game where a microphone is
static void GetMicrophoneParam(void *microphone, MicroParam *param)
{
    FloatVector vector;

    GMicrophoneCallbacks.get_position(microphone, &vector);
    TO_REAL_VECTOR(param->pos, vector);
    GMicrophoneCallbacks.get_speed(microphone, &vector);
    TO_REAL_VECTOR(param->vit, vector);
    GMicrophoneCallbacks.get_normal(microphone, &vector);
    TO_REAL_VECTOR(param->dirnor, vector);
    GMicrophoneCallbacks.get_tangent(microphone, &vector);
    TO_REAL_VECTOR(param->dirtan, vector);
    if (param->dirnor.x == 0 && param->dirnor.y == 0 && param->dirnor.z == 0) {
        param->dirnor.x = 0x10000;
    }
    if (param->dirtan.x == 0 && param->dirtan.y == 0 && param->dirtan.z == 0) {
        param->dirtan.y = 0x10000;
    }
}

// CheckRollOff: whether the distances of a roll-off fit together; gives the text of the fault
static int CheckRollOff(const FloatRollOff *roll_off, const char **error)
{
    *error = 0;
    if (roll_off->inaudible != -1.0f && roll_off->transition != -1.0f
        && roll_off->inaudible < roll_off->transition) {
        *error = GRollOffErrors[0];
        return 0;
    }
    if (roll_off->saturation == -1.0f) {
        *error = GRollOffErrors[1];
        return 0;
    }
    if (roll_off->saturation <= 0.0f) {
        *error = GRollOffErrors[5];
        return 0;
    }
    if (roll_off->background != -1.0f && roll_off->background < roll_off->saturation) {
        *error = GRollOffErrors[4];
        return 0;
    }
    if (roll_off->transition != -1.0f && roll_off->inaudible != -1.0f) {
        if (roll_off->inaudible <= roll_off->transition
            || roll_off->saturation > roll_off->transition) {
            *error = GRollOffErrors[3];
            return 0;
        }
        return 1;
    }
    if (roll_off->transition == -1.0f && roll_off->inaudible == -1.0f) {
        return 1;
    }
    *error = GRollOffErrors[2];
    return 0;
}

// GetObjectRollOff: the roll-off of an object's sounds, where the game gives none the library's
static void GetObjectRollOff(VoiceParam *param, void *object, long object_type)
{
    RollOffParam standard;

    param->iFlags &= ~4;
    param->xExtra.stRollOff.rDistBackGround = ROLLOFF_DEFAULT;
    param->xExtra.stRollOff.rDistInaudible = ROLLOFF_DEFAULT;
    param->xExtra.stRollOff.rDistSatur = ROLLOFF_DEFAULT;
    param->xExtra.stRollOff.rDistTransitLinear = ROLLOFF_DEFAULT;
    GetRollOffCallback get_roll_off = GObjectTypeTable[object_type].get_roll_off;

    if (get_roll_off) {
        FloatRollOff roll_off;

        if (get_roll_off(object, &roll_off)) {
            const char *error;

            if (!CheckRollOff(&roll_off, &error)) {
                SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, error, 3);
            }
            if (roll_off.saturation == -1.0f) {
                param->xExtra.stRollOff.rDistSatur = 0;
            } else {
                param->xExtra.stRollOff.rDistSatur = FLOAT_TO_REAL(roll_off.saturation);
            }
            if (roll_off.background == -1.0f) {
                param->xExtra.stRollOff.rDistBackGround = ROLLOFF_NONE;
            } else {
                param->xExtra.stRollOff.rDistBackGround = FLOAT_TO_REAL(roll_off.background);
            }
            if (roll_off.transition != -1.0f && roll_off.inaudible != -1.0f
                && roll_off.inaudible > roll_off.transition
                    && roll_off.transition > roll_off.saturation) {
                param->xExtra.stRollOff.rDistInaudible = FLOAT_TO_REAL(roll_off.inaudible);
                param->xExtra.stRollOff.rDistTransitLinear = FLOAT_TO_REAL(roll_off.transition);
            } else {
                param->xExtra.stRollOff.rDistInaudible = ROLLOFF_NONE;
                param->xExtra.stRollOff.rDistTransitLinear = ROLLOFF_NONE;
            }
            param->iFlags |= 4;
        }
    }
    SND_fn_vGetDefaultRollOff(&standard);
    if (param->xExtra.stRollOff.rDistSatur == ROLLOFF_DEFAULT) {
        param->xExtra.stRollOff.rDistSatur = standard.rDistSatur;
    }
    if (param->xExtra.stRollOff.rDistBackGround == ROLLOFF_DEFAULT) {
        param->xExtra.stRollOff.rDistBackGround = standard.rDistBackGround;
    }
    if (param->xExtra.stRollOff.rDistTransitLinear == ROLLOFF_DEFAULT) {
        param->xExtra.stRollOff.rDistTransitLinear = standard.rDistTransitLinear;
    }
    if (param->xExtra.stRollOff.rDistInaudible == ROLLOFF_DEFAULT) {
        param->xExtra.stRollOff.rDistInaudible = standard.rDistInaudible;
    }
}

// GetObjectParam: the parameters that the place of an object gives its sounds
static void GetObjectParam(long sub_object, VoiceParam *param, void *object, long object_type)
{
    FloatVector speed;
    FloatVector position;
    FloatVector vector;
    Microphone *microphone;
    long i;

    param->iFlags = 0;
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    if (sub_object == NO_SUB_OBJECT) {
        if (object != NO_OBJECT) {
            GObjectTypeTable[object_type].callbacks.get_position(object, &vector);
            position.x = vector.x;
            position.y = vector.y;
            position.z = vector.z;
            GObjectTypeTable[object_type].callbacks.get_speed(object, &vector);
            speed.x = vector.x;
            speed.y = vector.y;
            speed.z = vector.z;
            param->ucPan = 64;
            if (!GDopplerForAll) {
                param->iFlags |= 2;
            }
        } else {
            param->iFlags = 3;
            param->ucPan = 64;
        }
    } else {
        if (GObjectTypeTable[object_type].sub_callbacks.in_world) {
            GObjectTypeTable[object_type].sub_callbacks.get_position(object, sub_object, &vector);
            position.x = vector.x;
            position.y = vector.y;
            position.z = vector.z;
            GObjectTypeTable[object_type].sub_callbacks.get_speed(object, sub_object, &vector);
            speed.x = vector.x;
            speed.y = vector.y;
            speed.z = vector.z;
            param->ucPan = 64;
        } else {
            FloatVector axis_x;
            FloatVector axis_y;
            FloatVector axis_z;
            FloatVector origin;
            FloatVector object_speed;
            FloatVector sub_position;
            FloatVector sub_speed;

            GObjectTypeTable[object_type].callbacks.get_axis_x(object, &axis_x);
            GObjectTypeTable[object_type].callbacks.get_axis_y(object, &axis_y);
            GObjectTypeTable[object_type].callbacks.get_axis_z(object, &axis_z);
            GObjectTypeTable[object_type].sub_callbacks.get_position(object, sub_object,
                                                            &sub_position);
            GObjectTypeTable[object_type].callbacks.get_position(object, &origin);
            TransformVector(&origin, &sub_position, &axis_x, &axis_y, &axis_z, &position);
            GObjectTypeTable[object_type].sub_callbacks.get_speed(object, sub_object, &sub_speed);
            GObjectTypeTable[object_type].callbacks.get_speed(object, &object_speed);
            TransformVector(&object_speed, &sub_speed, &axis_x, &axis_y, &axis_z, &speed);
            param->ucPan = 64;
        }
    }
    ToRealVector(&param->Pos, &position);
    ToRealVector(&param->Vit, &speed);
    if (object != NO_OBJECT) {
        GetObjectRollOff(param, object, object_type);
    }
    param->has_switches = 0;
    i = 0;
    for (microphone = GMicrophones.first; microphone; microphone = microphone->next) {
        if (object != NO_OBJECT) {
            param->astMicro[i].bLinked = GObjectTypeTable[object_type].callbacks.is_heard(object,
                                                            microphone);
        } else {
            param->astMicro[i].bLinked = 1;
        }
        param->astMicro[i].lId = (long)microphone->id;
        i++;
    }
    param->rVol_dB = 0;
}

// FindEvent
static PlayingEvent *FindEvent(long id)
{
    PlayingEvent *playing = GPlayingEvents.first;

    while (playing) {
        if (playing->id == id) {
            return playing;
        }
        playing = playing->next;
    }
    return 0;
}

// IsEventActive: whether the sound at the end of a chain of switches is active
static int IsEventActive(const PlayingEvent *playing)
{
    switch (playing->kind) {
    case PLAYING_RESOURCE:
        if (playing->active && playing->event->is_loop) {
            return 1;
        }
        return 0;
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            return IsEventActive(playing->selection.playing);
        }
        return playing->active;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            return IsEventActive(playing->stop_and_go.playing);
        }
        return playing->active;
    default:
        break;
    }
    return playing->active;
}

// ResumeSynth
static void ResumeSynth(PlayingEvent *playing)
{
    switch (playing->sound.synth_kind) {
    case SYNTH_IMPACT:
        GetSynthPlayer()->ResumeImpact((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_ROLLING:
        GetSynthPlayer()->ResumeRolling((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_SCRAPING:
        GetSynthPlayer()->ResumeScraping((SynthVoice *)playing->sound.voice);
        break;
    }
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

// ResumeEvent
static void ResumeEvent(PlayingEvent *playing)
{
    switch (playing->kind) {
    case PLAYING_RESOURCE:
        if (playing->sound.synth_kind) {
            ResumeSynth(playing);
        } else {
            ResumeResourceVoice(playing->sound.voice);
        }
        break;
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            ResumeEvent(playing->selection.playing);
        }
        break;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            ResumeEvent(playing->stop_and_go.playing);
        }
        break;
    }
}

// UpdateFadeOut: false when the event has ended
static int UpdateFadeOut(PlayingEvent **playing, VoiceParam *param)
{
    SndReal time;
    SndReal duration;
    SND_tdeFadeType fade_type;

    if ((*playing)->kind != PLAYING_RESOURCE) {
        return 0;
    }
    duration = (*playing)->sound.fade_out.duration;
    if (duration == DEFAULT_TIME) {
        duration = GetDefaultCrossFade();
        fade_type = GetDefaultCrossFadeType();
    } else {
        fade_type = (*playing)->sound.fade_out.type;
    }
    if ((*playing)->sound.fade_out.timer != SND_TIMER_NONE) {
        time = SND_fn_rGetCurrentTime((*playing)->sound.fade_out.timer);
        if (time >= duration) {
            SND_fn_vDestroyTimer((*playing)->sound.fade_out.timer);
            (*playing)->sound.fade_out.timer = SND_TIMER_NONE;
            (*playing)->sound.fade_out.elapsed = 0;
            StopEvent(playing);
            return 0;
        }
        SndReal ratio = SND_fn_rDivRealRealQuickSnd(duration - time, duration);

        ADD_VOLUME(param->rVol_dB, fn_rGetVolFadeAttenuation(ratio, fade_type));
    }
    return 1;
}

// UpdateResumeFade
static void UpdateResumeFade(PlayingEvent *playing, VoiceParam *param)
{
    if (playing->pause.state != PAUSE_NONE && playing->pause.state != PAUSE_PAUSING) {
        SndReal duration = playing->pause.duration;
        SndReal time = SND_fn_rGetCurrentTime(playing->pause.timer) + playing->pause.elapsed;

        if (time >= duration) {
            DESTROY_FADE_TIMER(playing->pause);
            CLEAR_FADE(playing->pause);
        } else {
            SndReal ratio = SND_fn_rDivRealRealQuickSnd(time, duration);

            ADD_VOLUME(param->rVol_dB, fn_rGetVolFadeAttenuation(ratio, playing->pause.type));
        }
    }
}

// UpdatePauseFade
static void UpdatePauseFade(PlayingEvent *playing, VoiceParam *param)
{
    if (playing->pause.state != PAUSE_NONE && playing->pause.state != PAUSE_RESUMING) {
        SndReal duration = playing->pause.duration;
        SndReal time = SND_fn_rGetCurrentTime(playing->pause.timer) + playing->pause.elapsed;

        if (time >= duration) {
            DESTROY_FADE_TIMER(playing->pause);
            CLEAR_FADE(playing->pause);
            PauseEvent(playing);
        } else {
            SndReal ratio = SND_fn_rDivRealRealQuickSnd(duration - time, duration);

            ADD_VOLUME(param->rVol_dB, fn_rGetVolFadeAttenuation(ratio, playing->pause.type));
        }
    }
}

// UpdateSound: gives the sound of an event its parameters; false when it has ended
static int UpdateSound(PlayingEvent **playing, const VoiceParam *object_param)
{
    VoiceParam param;
    int active;

    SND_fn_vMemCopySnd(&param, object_param, sizeof(param));
    CompleteParam(&param, *playing);
    if (!UpdateFadeOut(playing, &param)) {
        return 0;
    }
    UpdateFadeIn(*playing, &param);
    UpdatePauseFade(*playing, &param);
    UpdateResumeFade(*playing, &param);
    if ((*playing)->pause_count < 1 || (*playing)->pause.timer != SND_TIMER_NONE) {
        if ((*playing)->sound.synth_kind) {
            active = UpdateSynth(*playing, &param);
        } else {
            active = UpdateResourceVoice((*playing)->sound.voice, &param, &GLayerParam);
        }
        if (!active) {
            (*playing)->sound.voice = NO_VOICE;
            StopEvent(playing);
            return 0;
        }
        if ((*playing)->resume_requested) {
            ResumeEvent(*playing);
            (*playing)->resume_requested = 0;
        }
    }
    return 1;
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

// UpdateSwitch: plays another event when the value of the switch has changed
int UpdateSwitch(PlayingEvent **playing, const VoiceParam *param)
{
    if ((*playing)->event->selection.follow_switch) {
        long value = GObjectTypeTable[(*playing)->object_type].callbacks.get_switch(
            (*playing)->object, (*playing)->event->selection.switch_id);

        if ((*playing)->selection.value != value) {
            SoundEvent *chosen;

            if ((*playing)->selection.playing) {
                (*playing)->selection.playing->pause_count = 0;
                (*playing)->selection.playing->pause.paused = 0;
                (*playing)->selection.playing->pause.type = SND_E_FADE_LINEAR;
                (*playing)->selection.playing->pause.timer = SND_TIMER_NONE;
                (*playing)->selection.playing->pause.duration = 0;
                (*playing)->selection.playing->pause.state = PAUSE_NONE;
                StopEvent(&(*playing)->selection.playing);
            }
            UpdatePauseFade(*playing, (VoiceParam *)param);
            UpdateResumeFade(*playing, (VoiceParam *)param);
            if ((*playing)->pause_count >= 1 && !(*playing)->pause.state) {
                return 1;
            }
            chosen = ChooseEvent((*playing)->event, value);
            if (chosen
                && StartEvent((*playing)->sub_object, (*playing)->object, (*playing)->object_type,
                              chosen, 0, 0.0f,
                              SND_E_FADE_LINEAR, 0, 0, param, &(*playing)->selection.playing)) {
                (*playing)->selection.value = value;
                return 1;
            }
            StopEvent(playing);
            return 0;
        }
    }
    if ((*playing)->selection.playing) {
        UpdatePauseFade(*playing, (VoiceParam *)param);
        UpdateResumeFade(*playing, (VoiceParam *)param);
        if (!UpdateEvent(&(*playing)->selection.playing, param)) {
            (*playing)->selection.playing = 0;
            StopEvent(playing);
            return 0;
        }
        if ((*playing)->resume_requested) {
            ResumeEvent((*playing)->selection.playing);
            (*playing)->resume_requested = 0;
        }
    }
    return 1;
}

// UpdateStopAndGo: starts the following event once those before it have ended
int UpdateStopAndGo(PlayingEvent **playing, const VoiceParam *param)
{
    if ((*playing)->stop_and_go.playing) {
        UpdatePauseFade(*playing, (VoiceParam *)param);
        UpdateResumeFade(*playing, (VoiceParam *)param);
        if (!UpdateEvent(&(*playing)->stop_and_go.playing, param)) {
            (*playing)->stop_and_go.playing = 0;
            StopEvent(playing);
            return 0;
        }
        if ((*playing)->resume_requested) {
            ResumeEvent((*playing)->stop_and_go.playing);
            (*playing)->resume_requested = 0;
        }
    } else {
        EventId *item;
        EventId *next;

        for (item = (*playing)->stop_and_go.stopped.first; item; item = item->next) {
            if (FindEvent(item->id) || (*playing)->pause_count) {
                continue;
            }
            item = (*playing)->stop_and_go.stopped.first;
            if (item) {
                for (next = item->next; item; item = next, next = item ? item->next : 0) {
                    REMOVE_FROM_LIST(item);
                    SND_fn_vFreeSnd(item);
                }
            }
            UpdatePauseFade(*playing, (VoiceParam *)param);
            UpdateResumeFade(*playing, (VoiceParam *)param);
            if (!StartEvent((*playing)->sub_object, (*playing)->object, (*playing)->object_type,
                            (*playing)->event->stop_and_go.started, 0, 0.0f, SND_E_FADE_LINEAR, 0,
                                0, param,
                            &(*playing)->stop_and_go.playing)) {
                StopEvent(playing);
                return 0;
            }
            break;
        }
    }
    return 1;
}

// UpdateEvent
static int UpdateEvent(PlayingEvent **playing, const VoiceParam *param)
{
    switch ((*playing)->kind) {
    case PLAYING_RESOURCE:
        return UpdateSound(playing, param);
    case PLAYING_SWITCH:
        return UpdateSwitch(playing, param);
    case PLAYING_STOP_AND_GO:
        return UpdateStopAndGo(playing, param);
    default:
        return 0;
    }
}

// DoesSubObjectExist: asks the game whether the part of an object is still there
static __forceinline int DoesSubObjectExist(long sub_object, void *object, long object_type)
{
    int exists;

    if (!GObjectTypeTable[object_type].sub_callbacks.exists) {
        return 1;
    }
    exists = GObjectTypeTable[object_type].sub_callbacks.exists(object, sub_object);
    if (!exists) {
        DeactivateEvent(sub_object, object, object_type);
    }
    return exists;
}

// SynchronizeSound: brings the renderer up to date with the objects, the microphones and the events
void SynchronizeSound()
{
    long last_sub_object = NO_SUB_OBJECT;
    void *last_object = NO_OBJECT;
    long last_object_type = -1;
    int first = 1;
    VoiceParam param;
    Microphone *microphone;
    PlayingEvent *playing;
    PlayingEvent *next;

    ENTER_SOUND(6142);
    SND_fn_vSynchroTimer();
    if (GSynchronizing) {
        SND_fn_vDisplayError(E_uwSndThreadReentranceDetectedError, "in SynchroSound");
    }
    GSynchronizing = 1;
    for (microphone = GMicrophones.first; microphone; microphone = microphone->next) {
        MicroParam microphone_param;

        GetMicrophoneParam(microphone, &microphone_param);
        UpdateRendererMicrophone(microphone->id, &microphone_param);
    }
    param.iNbLinks = GMicrophoneCount;
    playing = GPlayingEvents.first;
    if (playing) {
        for (next = playing->next; playing; playing = next, next = playing ? playing->next : 0) {
            if (playing->active && playing->object != NO_OBJECT) {
                playing->active = DoesSubObjectExist(playing->sub_object, playing->object,
                                                     playing->object_type);
            }
            if (IsEventActive(playing)) {
                if (first || playing->sub_object != last_sub_object
                    || playing->object != last_object
                    || playing->object_type != last_object_type) {
                    param.iNbLinks = GMicrophoneCount;
                    last_sub_object = playing->sub_object;
                    last_object = playing->object;
                    last_object_type = playing->object_type;
                    GetObjectParam(playing->sub_object, &param, playing->object,
                                   playing->object_type);
                    first = 0;
                }
                UpdateEvent(&playing, &param);
            } else {
                IsStillPlaying(&playing);
            }
        }
    }
    SynchronizeRenderer();
    GSynchronizing = 0;
    QUIT_SOUND();
}
