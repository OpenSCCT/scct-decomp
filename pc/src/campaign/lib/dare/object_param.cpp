// object_param.cpp -- position, speed and roll-off of a sounding object (sound3d.c)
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

// Adds attenuation to a volume in decibels and keeps it above the lowest one.
#define ADD_VOLUME(volume, change)                                                                 \
    do {                                                                                           \
        (volume) += (change);                                                                      \
        if ((volume) < SND_VOLUME_MIN_DB) {                                                        \
            (volume) = SND_VOLUME_MIN_DB;                                                          \
        }                                                                                          \
    } while (0)

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
#define GDopplerForAll s_DopplerForAll
#pragma bss_seg(".bss$00")
static int GDopplerForAll;
#pragma bss_seg(".bss$01")
static ObjectType *GObjectTypeTable;
#pragma bss_seg()

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
SndReal GetTypeVolume(long object_type, int during_fade);
SndReal GetObjectVolume(void *object, long object_type, int during_fade);
void GetMicrophoneParam(void *microphone, MicroParam *param);
void GetSelectors(PlayingEvent *playing, VoiceParam *param);
void GetLayerParameters(void *object, long object_type, const SoundEvent *event);
int IsEventActive(const PlayingEvent *playing);
int UpdateSynth(PlayingEvent *playing, const VoiceParam *param);
void StopEvent(PlayingEvent **playing);
void ResumeEvent(PlayingEvent *playing);
void UpdateFadeIn(PlayingEvent *playing, VoiceParam *param);
int UpdateFadeOut(PlayingEvent **playing, VoiceParam *param);
void UpdateResumeFade(PlayingEvent *playing, VoiceParam *param);
void UpdatePauseFade(PlayingEvent *playing, VoiceParam *param);
int IsStillPlaying(PlayingEvent **playing);
int UpdateSwitch(PlayingEvent **playing, const VoiceParam *param);
int UpdateStopAndGo(PlayingEvent **playing, const VoiceParam *param);
int DoesSubObjectExist(long sub_object, void *object, long object_type);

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

// TransformVector: brings a vector from an object's axes into the world
static void TransformVector(const FloatVector *origin, const FloatVector *vector,
                            const FloatVector *axis_x,
                            const FloatVector *axis_y, const FloatVector *axis_z,
                                FloatVector *result)
{
    result->x = (float)(vector->x * axis_x->x) + (float)(vector->y * axis_y->x) + (float)(vector->z * axis_z->x) + origin->x;
    result->y = (float)(vector->x * axis_x->y) + (float)(vector->y * axis_y->y) + (float)(vector->z * axis_z->y) + origin->y;
    result->z = (float)(vector->x * axis_x->z) + (float)(vector->y * axis_y->z) + (float)(vector->z * axis_z->z) + origin->z;
}

// ToRealVector
static void ToRealVector(SndVector *target, const FloatVector *source)
{
    target->x = FLOAT_TO_REAL(source->x);
    target->y = FLOAT_TO_REAL(source->y);
    target->z = FLOAT_TO_REAL(source->z);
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

// GetEventRollOff: the roll-off that an event has of its own
static void GetEventRollOff(const SoundEvent *event, VoiceParam *param)
{
    RollOffParam roll_off;
    RollOffParam standard;

    roll_off.rDistBackGround = ROLLOFF_DEFAULT;
    roll_off.rDistInaudible = ROLLOFF_DEFAULT;
    roll_off.rDistSatur = ROLLOFF_DEFAULT;
    roll_off.rDistTransitLinear = ROLLOFF_DEFAULT;
    switch (event->type) {
    case EVENT_PLAY:
        SND_fn_vMemCopySnd(&roll_off, &event->play.roll_off, sizeof(roll_off));
        break;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        SND_fn_vMemCopySnd(&roll_off, &event->extra.roll_off, sizeof(roll_off));
        break;
    case EVENT_PLAY_ALL_EXTRAS:
        SND_fn_vMemCopySnd(&roll_off, &event->extras.roll_off, sizeof(roll_off));
        break;
    }
    if (roll_off.rDistBackGround != ROLLOFF_DEFAULT || roll_off.rDistInaudible != ROLLOFF_DEFAULT || roll_off.rDistSatur != ROLLOFF_DEFAULT || roll_off.rDistTransitLinear != ROLLOFF_DEFAULT) {
        SND_fn_vGetDefaultRollOff(&standard);
        if (roll_off.rDistSatur == ROLLOFF_DEFAULT) {
            roll_off.rDistSatur = standard.rDistSatur;
        }
        if (roll_off.rDistBackGround == ROLLOFF_DEFAULT) {
            roll_off.rDistBackGround = standard.rDistBackGround;
        }
        if (roll_off.rDistTransitLinear == ROLLOFF_DEFAULT) {
            roll_off.rDistTransitLinear = standard.rDistTransitLinear;
        }
        if (roll_off.rDistInaudible == ROLLOFF_DEFAULT) {
            roll_off.rDistInaudible = standard.rDistInaudible;
        }
        param->iFlags |= 4;
        param->xExtra.stRollOff = roll_off;
    }
}

// CompleteParam: adds what an event itself says to the parameters of its object
static void CompleteParam(VoiceParam *param, PlayingEvent *playing)
{
    float pitch = 0.0f;
    float pan = 0.0f;
    float volume = 0.0f;
    float *pitch_result = 0;
    float *pan_result = 0;
    float *volume_result = 0;
    SndReal type_volume;
    SndReal object_volume;
    SndReal coefficient;
    SndReal offset;

    GetEventRollOff(playing->event, param);
    if (!playing->event->has_doppler) {
        param->iFlags |= 2;
    }
    if (!playing->event->has_position) {
        param->iFlags |= 1;
    }
    if (GObjectTypeTable[playing->object_type].volume) {
        ADD_VOLUME(param->rVol_dB, *GObjectTypeTable[playing->object_type].volume);
    }
    type_volume = GetTypeVolume(playing->object_type, 1);
    object_volume = GetObjectVolume(playing->object, playing->object_type, 1);
    if (type_volume || object_volume) {
        ADD_VOLUME(param->rVol_dB, object_volume + type_volume);
    }
    param->Freq = playing->sound.pitch;
    if (playing->event->type == EVENT_PLAY && playing->event->play.pitch != 0x10000) {
        param->Freq = SND_fn_rMulRealRealSnd(playing->event->play.pitch, param->Freq);
    }
    if (playing->event->type == EVENT_PLAY_PITCHED
        || playing->event->type == EVENT_PLAY_ALL_EXTRAS && playing->event->extras.pitch) {
        pitch_result = &pitch;
    }
    if (playing->event->type == EVENT_PLAY_VOLUME
        || playing->event->type == EVENT_PLAY_ALL_EXTRAS && playing->event->extras.volume) {
        volume_result = &volume;
    }
    if (playing->event->type == EVENT_PLAY_PANNED
        || playing->event->type == EVENT_PLAY_ALL_EXTRAS && playing->event->extras.pan) {
        pan_result = &pan;
    }
    if (pitch_result || volume_result || pan_result) {
        GObjectTypeTable[playing->object_type].callbacks.get_extras(playing->object,
                                                            playing->event, pitch_result,
                                                                pan_result, volume_result);
        if (pitch_result) {
            SndReal factor;

            if (playing->event->type == EVENT_PLAY_PITCHED) {
                coefficient = playing->event->extra.coefficient;
                offset = playing->event->extra.offset;
            } else {
                SND_fn_vSndRealTwinToSndReal(playing->event->extras.pitch, &coefficient, &offset);
            }
            factor = SND_fn_rMulRealRealSnd(FLOAT_TO_REAL(pitch), coefficient) + offset;
            param->Freq = SND_fn_rMulRealRealSnd(factor, param->Freq);
            if (param->Freq <= 0) {
                SND_fn_vDisplayErrorEx(E_uwSndGenericWarning,
                                       "The resulting pitch of the Extra_Pitch event callback was below 0. "
                                       "Verify Coefficient A and B of the Extra Pitch (or Extra All) event", 3);
                param->Freq = 0x10000;
            }
        }
        if (volume_result) {
            SndReal extra;

            if (playing->event->type == EVENT_PLAY_VOLUME) {
                coefficient = playing->event->extra.coefficient;
                offset = playing->event->extra.offset;
            } else {
                SND_fn_vSndRealTwinToSndReal(playing->event->extras.volume, &coefficient, &offset);
            }
            extra = SND_fn_rMulRealRealSnd(FLOAT_TO_REAL(volume), coefficient) + offset;
            if (extra < SND_VOLUME_MIN_DB) {
                param->rVol_dB = SND_VOLUME_MIN_DB;
            } else if (extra <= 0) {
                ADD_VOLUME(param->rVol_dB, extra);
            }
        }
        if (pan_result) {
            long extra;

            if (playing->event->type == EVENT_PLAY_PANNED) {
                coefficient = playing->event->extra.coefficient;
                offset = playing->event->extra.offset;
            } else {
                SND_fn_vSndRealTwinToSndReal(playing->event->extras.pan, &coefficient, &offset);
            }
            extra = (SND_fn_rMulRealRealSnd(FLOAT_TO_REAL(pan), coefficient) + offset) >> 16;
            if (extra < 0) {
                param->ucPan = 0;
            } else if (extra > 128) {
                param->ucPan = 128;
            } else {
                param->ucPan = (unsigned char)extra;
            }
            param->iFlags |= 1;
        }
    }
    if (playing->event->has_selectors && !param->has_switches) {
        GetSelectors(playing, param);
    }
    if (playing->event->layers || playing->event->layer_switches) {
        GetLayerParameters(playing->object, playing->object_type, playing->event);
    }
    if (!GObjectTypeTable[playing->object_type].callbacks.get_occlusion(playing->object,
                                                            &param->occlusion)) {
        param->occlusion.path_count = 0;
        param->occlusion.obstruction = 0.0f;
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
