// sound3d_player.cpp -- starts, stops and updates the sound events of the game's objects (sound3d.c)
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

// The types of objects that the game has told the sound engine of.
struct ObjectTypeTable {
    long count;
    ObjectType *types;
};

static ObjectTypeTable GObjectTypes;
static long GNextEventId = 1;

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

// GetEventClass: the number the game knows a type of event by
long GetEventClass(long type)
{
    switch (type) {
    case 0:
        return 0;
    case EVENT_PLAY:
        return 2;
    case EVENT_STOP:
        return 3;
    case EVENT_STOP_ALL:
        return 4;
    case EVENT_STOP_AND_GO:
        return 5;
    case EVENT_PLAY_PITCHED:
        return 6;
    case EVENT_PLAY_VOLUME:
        return 7;
    case EVENT_PLAY_PANNED:
        return 8;
    case EVENT_CHANGE_THEME:
        return 9;
    case EVENT_PLAY_ALL_EXTRAS:
        return 10;
    case EVENT_CHANGE_VOLUME:
        return 11;
    case EVENT_SWITCH:
        return 12;
    default:
        return 1;
    }
}

int IsSwitchLoaded(SoundEvent *event);

// IsEventLoaded: whether the resources of an event are in memory
int IsEventLoaded(SoundEvent *event)
{
    switch (event->type) {
    case 0:
    case EVENT_STOP:
    case EVENT_STOP_ALL:
    case EVENT_CHANGE_THEME:
    case EVENT_CHANGE_VOLUME:
        return 0;
    case EVENT_PLAY:
        return GetResourceState(event->play.resource);
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        return GetResourceState(event->extra.resource);
    case EVENT_PLAY_ALL_EXTRAS:
        return GetResourceState(event->extras.resource);
    case EVENT_STOP_AND_GO:
        return IsEventLoaded(event->stop_and_go.started);
    case EVENT_SWITCH:
        return IsSwitchLoaded(event);
    default:
        return 0;
    }
}

void AddSwitchEventErrors(SoundEvent *event, long *errors);

// AddEventErrors: collects what is wrong with the resources of an event
void AddEventErrors(SoundEvent *event, long *errors)
{
    switch (event->type) {
    case 0:
    case EVENT_STOP:
    case EVENT_STOP_ALL:
    case EVENT_CHANGE_THEME:
    case EVENT_CHANGE_VOLUME:
        break;
    case EVENT_PLAY:
        AddResourceErrors(event->play.resource, errors);
        break;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        AddResourceErrors(event->extra.resource, errors);
        break;
    case EVENT_PLAY_ALL_EXTRAS:
        AddResourceErrors(event->extras.resource, errors);
        break;
    case EVENT_STOP_AND_GO:
        AddEventErrors(event->stop_and_go.started, errors);
        break;
    case EVENT_SWITCH:
        AddSwitchEventErrors(event, errors);
        break;
    default:
        *errors |= ERRORS_NOT_LOADED;
        break;
    }
}

// SetLastEvent
static void SetLastEvent(long object_type, const SoundEvent *event)
{
    if (object_type < GObjectTypes.count && object_type >= 0) {
        GObjectTypes.types[object_type].last_event = event;
    }
}

// RemoveObjectVolume: forgets the volume the game gave an object
static void RemoveObjectVolume(void *object, long object_type)
{
    ObjectVolume *volume = GObjectTypes.types[object_type].object_volumes.first;

    while (volume) {
        if (volume->object == object) {
            if (volume->volume.fade.timer != SND_TIMER_NONE) {
                DESTROY_FADE_TIMER(volume->volume.fade);
            }
            LinkedList<ObjectVolume>::Unlink(volume);
            SND_fn_vFreeSnd(volume);
            return;
        }
        volume = volume->next;
    }
}

// SetTypeVolume: gives all objects of a type a volume at once
static void SetTypeVolume(long object_type, SndReal volume)
{
    if (GObjectTypes.types[object_type].fade.fade.state) {
        DESTROY_FADE_TIMER(GObjectTypes.types[object_type].fade.fade);
        CLEAR_FADE(GObjectTypes.types[object_type].fade.fade);
        GObjectTypes.types[object_type].fade.from = volume;
    }
    GObjectTypes.types[object_type].fade.volume = volume;
}

// SetObjectVolume: gives an object a volume at once
static void SetObjectVolume(void *object, long object_type, SndReal volume)
{
    ObjectVolume *item;
    ObjectType *type;

    if (volume == 0) {
        RemoveObjectVolume(object, object_type);
        return;
    }
    for (item = GObjectTypes.types[object_type].object_volumes.first; item; item = item->next) {
        if (item->object == object) {
            break;
        }
    }
    if (!item) {
        item = (ObjectVolume *)SND_fn_pvMallocSnd(sizeof(ObjectVolume));
        if (!item) {
            SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError,
                                   "Cannot change volume for object, out of memory.", 3);
            return;
        }
        item->next = 0;
        item->previous = 0;
        item->list = 0;
        type = &GObjectTypes.types[object_type];
        APPEND_TO_LIST(type->object_volumes, item);
        item->object = object;
        item->volume.fade.timer = SND_TIMER_NONE;
    } else {
        if (item->volume.fade.timer != SND_TIMER_NONE) {
            DESTROY_FADE_TIMER(item->volume.fade);
        }
    }
    item->volume.fade.paused = 0;
    item->volume.fade.state = FADE_NONE;
    item->volume.fade.type = SND_E_FADE_LINEAR;
    item->volume.fade.duration = 0;
    item->volume.fade.elapsed = 0;
    item->volume.volume = volume;
    item->volume.from = volume;
}

// GetTypeVolume: the volume of a type of objects, on the way of its fade when that is wanted
static SndReal GetTypeVolume(long object_type, int during_fade)
{
    if (GObjectTypes.types[object_type].fade.fade.state && during_fade) {
        SndReal duration = GObjectTypes.types[object_type].fade.fade.duration;
        ObjectType *type = &GObjectTypes.types[object_type];
        SndReal time = SND_fn_rGetCurrentTime(type->fade.fade.timer) + type->fade.fade.elapsed;

        if (time >= duration) {
            DESTROY_FADE_TIMER(type->fade.fade);
            CLEAR_FADE(GObjectTypes.types[object_type].fade.fade);
            return GObjectTypes.types[object_type].fade.from =
                GObjectTypes.types[object_type].fade.volume;
        }
        SndReal ratio = SND_fn_rDivRealRealQuickSnd(time, duration);

        return InterpolateVolume(ratio, GObjectTypes.types[object_type].fade.fade.type,
                                 GObjectTypes.types[object_type].fade.from,
                                 GObjectTypes.types[object_type].fade.volume);
    }
    return GObjectTypes.types[object_type].fade.volume;
}

// GetObjectVolume: the volume of one object, on the way of its fade when that is wanted
static SndReal GetObjectVolume(void *object, long object_type, int during_fade)
{
    ObjectVolume *item;

    for (item = GObjectTypes.types[object_type].object_volumes.first; item; item = item->next) {
        if (item->object == object) {
            break;
        }
    }
    if (!item) {
        return 0;
    }
    if (item->volume.fade.state && during_fade) {
        SndReal duration = item->volume.fade.duration;
        SndReal time = SND_fn_rGetCurrentTime(item->volume.fade.timer) + item->volume.fade.elapsed;

        if (time >= duration) {
            DESTROY_FADE_TIMER(item->volume.fade);
            CLEAR_FADE(item->volume.fade);
            item->volume.from = item->volume.volume;
            if (item->volume.volume == 0) {
                RemoveObjectVolume(object, object_type);
                return 0;
            }
            return item->volume.volume;
        }
        SndReal ratio = SND_fn_rDivRealRealQuickSnd(time, duration);

        return InterpolateVolume(ratio, item->volume.fade.type,
                                 item->volume.from, item->volume.volume);
    }
    return item->volume.volume;
}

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
    GetRollOffCallback get_roll_off = GObjectTypes.types[object_type].get_roll_off;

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
        param->xExtra.stRollOff.rDistInaudible = standard.rDistBackGround;
    }
}

// GetSelectors: asks the game for the switches a resource depends on
static void GetSelectors(PlayingEvent *playing, VoiceParam *param)
{
    const unsigned long *selectors = &playing->event->selectors;
    unsigned long mask;
    long id = 0;
    long i;

    if (!playing->selectors_read) {
        selectors = &playing->event->first_selectors;
        playing->selectors_read = 1;
    }
    for (i = SELECTOR_COUNT, mask = 1; i; i--) {
        if (*selectors & mask) {
            param->switches[id] =
                GObjectTypes.types[playing->object_type].callbacks.get_switch(playing->object, id);
            param->has_switches = 1;
        }
        id++;
        mask <<= 1;
    }
}

// IsLayerUsed
static int IsLayerUsed(long index, unsigned long layers)
{
    return layers & (1 << index);
}

// SetLayerSwitch
static void SetLayerSwitch(long index, unsigned long *switches, int on)
{
    unsigned long mask = 1 << index;

    if (on) {
        *switches |= mask;
    } else {
        *switches &= ~mask;
    }
}

// GetLayerParameters: asks the game for the values the layers of a sound depend on
static void GetLayerParameters(void *object, long object_type, const SoundEvent *event)
{
    long i;

    for (i = 0; i < 32; i++) {
        if (IsLayerUsed(i, event->layers)) {
            GLayerParam.values[i] = GObjectTypes.types[object_type].callbacks.get_layer(object, i,
                                                            0);
            if (GLayerParam.values[i] == -1) {
                SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                                       "The parameter returned for this MultiLayer resource is invalid "
                                       "(default value was returned).", 3);
                GLayerParam.values[i] = 0;
            }
        } else {
            GLayerParam.values[i] = 0;
        }
    }
    GLayerParam.switches = 0;
    for (i = 0; i < 32; i++) {
        if (IsLayerUsed(i, event->layer_switches)) {
            long on = GObjectTypes.types[object_type].callbacks.get_layer(object, i, 1);

            if (on == -1) {
                SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                                       "The parameter returned for this MultiLayer resource is invalid "
                                       "(default value was returned).", 3);
                on = 0;
            }
            SetLayerSwitch(i, &GLayerParam.switches, on);
        }
    }
}

// TransformVector: brings a vector from an object's axes into the world
static void TransformVector(const FloatVector *origin, const FloatVector *vector,
                            const FloatVector *axis_x,
                            const FloatVector *axis_y, const FloatVector *axis_z,
                                FloatVector *result)
{
    result->x = axis_x->x * vector->x + axis_y->x * vector->y + axis_z->x * vector->z + origin->x;
    result->y = axis_x->y * vector->x + axis_y->y * vector->y + axis_z->y * vector->z + origin->y;
    result->z = axis_x->z * vector->x + axis_y->z * vector->y + axis_z->z * vector->z + origin->z;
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
            GObjectTypes.types[object_type].callbacks.get_position(object, &vector);
            position.x = vector.x;
            position.y = vector.y;
            position.z = vector.z;
            GObjectTypes.types[object_type].callbacks.get_speed(object, &vector);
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
        if (GObjectTypes.types[object_type].sub_callbacks.in_world) {
            GObjectTypes.types[object_type].sub_callbacks.get_position(object, sub_object, &vector);
            position.x = vector.x;
            position.y = vector.y;
            position.z = vector.z;
            GObjectTypes.types[object_type].sub_callbacks.get_speed(object, sub_object, &vector);
            speed.x = vector.x;
            speed.y = vector.y;
            speed.z = vector.z;
        } else {
            FloatVector axis_x;
            FloatVector axis_y;
            FloatVector axis_z;
            FloatVector origin;
            FloatVector object_speed;
            FloatVector sub_position;
            FloatVector sub_speed;

            GObjectTypes.types[object_type].callbacks.get_axis_x(object, &axis_x);
            GObjectTypes.types[object_type].callbacks.get_axis_y(object, &axis_y);
            GObjectTypes.types[object_type].callbacks.get_axis_z(object, &axis_z);
            GObjectTypes.types[object_type].sub_callbacks.get_position(object, sub_object,
                                                            &sub_position);
            GObjectTypes.types[object_type].callbacks.get_position(object, &origin);
            TransformVector(&origin, &sub_position, &axis_x, &axis_y, &axis_z, &position);
            GObjectTypes.types[object_type].sub_callbacks.get_speed(object, sub_object, &sub_speed);
            GObjectTypes.types[object_type].callbacks.get_speed(object, &object_speed);
            TransformVector(&object_speed, &sub_speed, &axis_x, &axis_y, &axis_z, &speed);
        }
        param->ucPan = 64;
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
            param->astMicro[i].bLinked = GObjectTypes.types[object_type].callbacks.is_heard(object,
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
    default:
        return;
    }
    if (roll_off.rDistBackGround != ROLLOFF_DEFAULT || roll_off.rDistInaudible != ROLLOFF_DEFAULT
        || roll_off.rDistSatur != ROLLOFF_DEFAULT
            || roll_off.rDistTransitLinear != ROLLOFF_DEFAULT) {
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
    if (GObjectTypes.types[playing->object_type].volume) {
        ADD_VOLUME(param->rVol_dB, *GObjectTypes.types[playing->object_type].volume);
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
        GObjectTypes.types[playing->object_type].callbacks.get_extras(playing->object,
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
    if (!GObjectTypes.types[playing->object_type].callbacks.get_occlusion(playing->object,
                                                            &param->occlusion)) {
        param->occlusion.path_count = 0;
        param->occlusion.obstruction = 0.0f;
    }
}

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

// GetEventFade: how long an event fades in
static SndReal GetEventFade(const SoundEvent *event)
{
    switch (event->type) {
    case EVENT_PLAY:
        return event->play.fade_in;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        return event->extra.fade_in;
    case EVENT_PLAY_ALL_EXTRAS:
        return event->extras.fade_in;
    case EVENT_STOP_AND_GO:
        return event->stop_and_go.fade;
    default:
        return 0;
    }
}

// GetEventFadeType
static SND_tdeFadeType GetEventFadeType(const SoundEvent *event)
{
    switch (event->type) {
    case EVENT_PLAY:
        if (event->play.fade_in) {
            return event->play.fade_type;
        }
        break;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        if (event->extra.fade_in) {
            return event->extra.fade_type;
        }
        break;
    case EVENT_PLAY_ALL_EXTRAS:
        if (event->extras.fade_in) {
            return event->extras.fade_type;
        }
        break;
    case EVENT_STOP_AND_GO:
        if (event->stop_and_go.fade) {
            return event->stop_and_go.fade_type;
        }
        break;
    }
    return SND_E_FADE_LINEAR;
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
        break;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            return IsEventActive(playing->stop_and_go.playing);
        }
        break;
    }
    return playing->active;
}

// CanFadeOut: whether an event may be faded out instead of being cut
static int CanFadeOut(const PlayingEvent *playing)
{
    switch (playing->kind) {
    case PLAYING_RESOURCE:
        return playing->event->can_fade_out;
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            return CanFadeOut(playing->selection.playing);
        }
        return 1;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            return CanFadeOut(playing->stop_and_go.playing);
        }
        return 1;
    }
    return 0;
}

#define MAX_PLAYING_EVENTS 64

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
        playing->object_type = object_type;
        playing->next = 0;
        playing->previous = 0;
        playing->list = 0;
        playing->forget_volume = 0;
        playing->active = 1;
        playing->stopping = 0;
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
    SynthCallback callback = GObjectTypes.types[playing->object_type].synth.impact;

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
    SynthCallback callback = GObjectTypes.types[playing->object_type].synth.rolling;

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
    SynthCallback callback = GObjectTypes.types[playing->object_type].synth.scraping;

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

// UpdateSynth: gives a synthesized sound its parameters; false when it has ended
static int UpdateSynth(PlayingEvent *playing, const VoiceParam *param)
{
    SynthParam synth_param;
    int active = 0;

    switch (playing->sound.synth_kind) {
    case SYNTH_IMPACT:
        active = GetSynthPlayer()->IsImpactActive((SynthVoice *)playing->sound.voice);
        if (active) {
            active = GetSynthPlayer()->UpdateParam((SynthVoice *)playing->sound.voice, param);
        }
        break;
    case SYNTH_ROLLING:
        if (!GetRollingParam(playing, &synth_param)) {
            return 0;
        }
        active = GetSynthPlayer()->UpdateParam((SynthVoice *)playing->sound.voice, param);
        if (active) {
            return GetSynthPlayer()->UpdateRolling((SynthVoice *)playing->sound.voice, &synth_param);
        }
        break;
    case SYNTH_SCRAPING:
        if (!GetScrapingParam(playing, &synth_param)) {
            return 0;
        }
        active = GetSynthPlayer()->UpdateParam((SynthVoice *)playing->sound.voice, param);
        if (active) {
            return GetSynthPlayer()->UpdateScraping((SynthVoice *)playing->sound.voice, &synth_param);
        }
        break;
    }
    return active;
}

// PauseSynth
static void PauseSynth(PlayingEvent *playing)
{
    switch (playing->sound.synth_kind) {
    case SYNTH_IMPACT:
        GetSynthPlayer()->PauseImpact((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_ROLLING:
        GetSynthPlayer()->PauseRolling((SynthVoice *)playing->sound.voice);
        break;
    case SYNTH_SCRAPING:
        GetSynthPlayer()->PauseScraping((SynthVoice *)playing->sound.voice);
        break;
    }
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

// StopSynth
static void StopSynth(PlayingEvent *playing)
{
    if (playing->sound.synth_kind > SYNTH_NONE && playing->sound.synth_kind <= SYNTH_SCRAPING) {
        GetSynthPlayer()->Stop((SynthVoice *)playing->sound.voice);
    }
}

// KeepObjectVolume
void KeepObjectVolume(void *object, long object_type)
{
    PlayingEvent *playing;

    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object == object && playing->object_type == object_type) {
            playing->forget_volume = 0;
        }
    }
}

// ForgetObjectVolume
void ForgetObjectVolume(void *object, long object_type)
{
    PlayingEvent *playing;

    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object == object && playing->object_type == object_type) {
            playing->forget_volume = 1;
        }
    }
}

// ForgetTypeVolumes
void ForgetTypeVolumes(long object_type)
{
    PlayingEvent *playing;

    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object_type == object_type) {
            playing->forget_volume = 1;
        }
    }
}

// RemoveUnusedVolume: forgets the volume of an object with its last event
void RemoveUnusedVolume(PlayingEvent *playing)
{
    ObjectVolume *volume;
    PlayingEvent *other;
    int used;

    if (!playing->forget_volume) {
        return;
    }
    for (volume = GObjectTypes.types[playing->object_type].object_volumes.first; volume; volume = volume->next) {
        if (volume->object == playing->object) {
            used = 0;
            for (other = GPlayingEvents.first; other; other = other->next) {
                if (other != playing && other->object == playing->object
                    && other->object_type == playing->object_type) {
                    used = 1;
                }
            }
            if (!used) {
                if (volume->volume.fade.timer != SND_TIMER_NONE) {
                    DESTROY_FADE_TIMER(volume->volume.fade);
                }
                REMOVE_FROM_LIST(volume);
                SND_fn_vFreeSnd(volume);
            }
            return;
        }
    }
}

static void StopEvent(PlayingEvent **playing);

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

// PauseEvent
static void PauseEvent(PlayingEvent *playing)
{
    switch (playing->kind) {
    case PLAYING_RESOURCE:
        if (playing->sound.synth_kind) {
            PauseSynth(playing);
        } else {
            PauseResourceVoice(playing->sound.voice);
        }
        break;
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            PauseEvent(playing->selection.playing);
        }
        break;
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            PauseEvent(playing->stop_and_go.playing);
        }
        break;
    }
}

// PauseAtOnce
static void PauseAtOnce(PlayingEvent *playing)
{
    if (!playing->stopping) {
        if (++playing->pause_count <= 1 || playing->pause.timer != SND_TIMER_NONE) {
            if (playing->pause.timer != SND_TIMER_NONE) {
                DESTROY_FADE_TIMER(playing->pause);
            }
            CLEAR_FADE(playing->pause);
            playing->resume_requested = 0;
            PauseEvent(playing);
        }
    }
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

// ResumeAtOnce
static void ResumeAtOnce(PlayingEvent *playing)
{
    if (!playing->stopping) {
        if (playing->pause_count && --playing->pause_count <= 0) {
            playing->resume_requested = 1;
            if (playing->pause.timer != SND_TIMER_NONE) {
                SND_fn_vDestroyTimer(playing->pause.timer);
                playing->pause.timer = SND_TIMER_NONE;
                playing->resume_requested = 0;
            }
            CLEAR_FADE(playing->pause);
        }
    }
}

// PauseWithFade
static void PauseWithFade(PlayingEvent *playing, float time, SND_tdeFadeType fade_type)
{
    if (playing->stopping) {
        return;
    }
    if (time == 0.0f) {
        PauseAtOnce(playing);
        return;
    }
    if (++playing->pause_count > 1) {
        return;
    }
    playing->pause.state = PAUSE_PAUSING;
    if (playing->pause.timer != SND_TIMER_NONE) {
        SndReal elapsed = SND_fn_rGetCurrentTime(playing->pause.timer) + playing->pause.elapsed;

        playing->pause.elapsed = playing->pause.duration - elapsed;
        SND_fn_vDestroyTimer(playing->pause.timer);
        playing->pause.timer = SND_TIMER_NONE;
    } else {
        playing->pause.type = fade_type;
        playing->pause.duration = FLOAT_TO_REAL(time);
        playing->pause.elapsed = 0;
    }
    playing->pause.state = PAUSE_PAUSING;
    playing->pause.paused = 0;
    playing->pause.timer = SND_fn_lCreateTimer();
    playing->resume_requested = 0;
}

// ResumeWithFade
static void ResumeWithFade(PlayingEvent *playing, float time, SND_tdeFadeType fade_type)
{
    if (playing->stopping) {
        return;
    }
    if (time == 0.0f) {
        ResumeAtOnce(playing);
        return;
    }
    if (!playing->pause_count || --playing->pause_count > 0) {
        return;
    }
    if (playing->pause.timer != SND_TIMER_NONE) {
        SndReal elapsed = SND_fn_rGetCurrentTime(playing->pause.timer) + playing->pause.elapsed;

        playing->pause.elapsed = playing->pause.duration - elapsed;
        SND_fn_vDestroyTimer(playing->pause.timer);
        playing->pause.timer = SND_TIMER_NONE;
        playing->resume_requested = 0;
    } else {
        playing->pause.type = fade_type;
        playing->pause.elapsed = 0;
        playing->pause.duration = FLOAT_TO_REAL(time);
        playing->resume_requested = 1;
    }
    playing->pause.state = PAUSE_RESUMING;
    playing->pause.paused = 0;
    playing->pause.timer = SND_fn_lCreateTimer();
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
    case PLAYING_STOP_AND_GO:
        if (playing->stop_and_go.playing) {
            return GetEventTime(playing->stop_and_go.playing);
        }
        return 0.0f;
    case PLAYING_SWITCH:
        if (playing->selection.playing) {
            return GetEventTime(playing->selection.playing);
        }
        return -1.0f;
    case PLAYING_RESOURCE:
        time = GetSoundTime(playing);
        if (time == UNKNOWN_TIME) {
            return -2.0f;
        }
        if (time == DEFAULT_TIME) {
            return -1.0f;
        }
        return REAL_TO_FLOAT(time);
    default:
        return -1.0f;
    }
}

// GetEventLength
static float GetEventLength(PlayingEvent *playing)
{
    float length;

    switch (playing->kind) {
    case PLAYING_RESOURCE:
        length = REAL_TO_FLOAT(GetResourceLength(playing->sound.resource));
        break;
    case PLAYING_SWITCH:
    case PLAYING_STOP_AND_GO:
    default:
        length = -1.0f;
        break;
    }
    return length;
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
                (*playing)->sound.fade_out.type = fade_type;
            }
        } else {
            (*playing)->sound.fade_out.timer = SND_fn_lCreateTimer();
            (*playing)->sound.fade_out.duration = time;
            (*playing)->sound.fade_out.elapsed = 0;
            (*playing)->sound.fade_out.type = fade_type;
        }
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

// EndEvent: ends an event in the way that suits its state
static void EndEvent(PlayingEvent **playing, SndReal time, SND_tdeFadeType fade_type)
{
    if ((*playing)->pause_count >= 1) {
        StopEvent(playing);
    } else if (CanFadeOut(*playing)) {
        FadeEventOut(playing, time, fade_type);
    } else {
        (*playing)->stopping = 1;
        (*playing)->active = 0;
    }
}

// EndObjectEvents: ends all events of an object
static void EndObjectEvents(void *object, long object_type, SndReal time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing = GPlayingEvents.first;
    PlayingEvent *previous = 0;

    while (playing) {
        if (playing->object == object && playing->object_type == object_type) {
            EndEvent(&playing, time, fade_type);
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

// EndObjectEvent: ends one event of an object
static void EndObjectEvent(void *object, long object_type, SoundEvent *event, SndReal time,
                           SND_tdeFadeType fade_type)
{
    PlayingEvent *playing = GPlayingEvents.first;
    PlayingEvent *previous = 0;

    while (playing) {
        if (playing->object == object && playing->object_type == object_type
            && playing->event == event) {
            EndEvent(&playing, time, fade_type);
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

// CollectStoppedEvents: lists the events that have to end before a stop-and-go event starts its own
static int CollectStoppedEvents(PlayingEvent *playing)
{
    PlayingEvent *other;
    int found = 0;

    for (other = GPlayingEvents.first; other; other = other->next) {
        if (other->object == playing->object && other->object_type == playing->object_type
            && (playing->event->stop_and_go.stop_all
                || other->event == playing->event->stop_and_go.stopped)) {
            EventId *item = (EventId *)SND_fn_pvMallocSnd(sizeof(EventId));

            if (!item) {
                EventId *next;

                item = playing->stop_and_go.stopped.first;
                if (item) {
                    for (next = item->next; item; item = next, next = item ? item->next : 0) {
                        REMOVE_FROM_LIST(item);
                        SND_fn_vFreeSnd(item);
                    }
                }
                SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError,
                                       "Cannot launch StopNGo event correctly, out of memory.", 3);
                return 0;
            }
            item->id = other->id;
            item->next = 0;
            item->previous = 0;
            item->list = 0;
            APPEND_TO_LIST(playing->stop_and_go.stopped, item);
            found = 1;
        }
    }
    return found;
}

// EndStoppedEvents: ends the events that make room for a stop-and-go event
static void EndStoppedEvents(PlayingEvent *playing, float time, SND_tdeFadeType fade_type)
{
    SndReal duration;
    SND_tdeFadeType type;

    if (time > 0.0f) {
        duration = FLOAT_TO_REAL(time);
        type = fade_type;
    } else {
        duration = GetEventFade(playing->event);
        type = GetEventFadeType(playing->event);
    }
    if (playing->event->stop_and_go.stop_all) {
        EndObjectEvents(playing->object, playing->object_type, duration, type);
    } else {
        EndObjectEvent(playing->object, playing->object_type, playing->event->stop_and_go.stopped,
                       duration, type);
    }
}

static int StartEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                      long unused,
                      float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind,
                      const VoiceParam *param, PlayingEvent **result);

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

// StartThemeChange
static int StartThemeChange(SoundEvent *event)
{
    ChangeTheme(event->theme.theme);
    return 1;
}

// StartStop
static int StartStop(void *object, long object_type, SoundEvent *event)
{
    EndObjectEvent(object, object_type, event->stop.stopped, event->stop.fade_out,
                   event->stop.fade_type);
    return 1;
}

// StartStopAll
static int StartStopAll(void *object, long object_type, SoundEvent *event)
{
    EndObjectEvents(object, object_type, event->stop_all.fade_out, event->stop_all.fade_type);
    return 1;
}

// ChooseEvent: the event a switch plays for a value
SoundEvent *ChooseEvent(SoundEvent *event, long value)
{
    char message[0x400];
    const EventChoice *choice = event->selection.choices;
    long i;

    for (i = 0; i < event->selection.choice_count; i++, choice++) {
        if (choice->value == value) {
            SoundEvent *chosen =
                (SoundEvent *)SND_fn_hGetSoundEventHandleFromEditorId(choice->event_id);

            if (!chosen) {
                sprintf(message, "SwitchEvent 0x%x trying to play an unloaded sound event 0x%x.",
                        event->id,
                        choice->event_id);
                SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, message, 3);
            }
            return chosen;
        }
    }
    return event->selection.default_event;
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
    value = GObjectTypes.types[object_type].callbacks.get_switch(object,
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

// UpdateFadeIn
static void UpdateFadeIn(PlayingEvent *playing, VoiceParam *param)
{
    SndReal time;
    SndReal duration;
    SND_tdeFadeType fade_type;

    if (playing->sound.fade_in.timer == SND_TIMER_NONE) {
        return;
    }
    if (playing->sound.fade_in.paused) {
        time = GetSoundTime(playing);
        if (time == DEFAULT_TIME || time > 0) {
            SND_fn_vResumeTimer(playing->sound.fade_in.timer);
            playing->sound.fade_in.paused = 0;
        }
    }
    time = SND_fn_rGetCurrentTime(playing->sound.fade_in.timer) + playing->sound.fade_in.elapsed;
    duration = playing->sound.fade_in.duration;
    if (duration == DEFAULT_TIME) {
        duration = GetDefaultFadeIn();
        fade_type = GetDefaultFadeInType();
    } else {
        fade_type = playing->sound.fade_in.type;
    }
    if (time >= duration) {
        SND_fn_vDestroyTimer(playing->sound.fade_in.timer);
        playing->sound.fade_in.timer = SND_TIMER_NONE;
        playing->sound.fade_in.elapsed = 0;
    } else {
        SndReal ratio = SND_fn_rDivRealRealSnd(time, duration);

        ADD_VOLUME(param->rVol_dB, fn_rGetVolFadeAttenuation(ratio, fade_type));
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

// ParseVersion: splits the version text of the sound engine into its numbers
void ParseVersion(int *major, int *minor, int *build, const char *version)
{
    char text[16];
    char *part;
    char *end;

    *major = 0;
    *minor = 0;
    *build = 0;
    if (*version == 'M') {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning,
                               "Sound engine version cannot begin with the character 'M'.", 3);
    }
    SND_fn_vStrncpy(text, version, sizeof(text));
    text[sizeof(text) - 1] = 0;
    end = strchr(text, '.');
    if (end) {
        *end = 0;
        *major = ReadDecimal(text);
        part = end + 1;
        end = strchr(part, '.');
        if (end) {
            *end = 0;
            *minor = ReadDecimal(part);
            part = end + 1;
            *build = ReadDecimal(part);
        }
    }
}

// GetNoVector: stands in for the position or speed of an object
void __stdcall GetNoVector(void *object, FloatVector *vector)
{
    if (vector) {
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
    }
}

// GetNoExtras
void __stdcall GetNoExtras(void *object, SoundEvent *event, float *pitch, float *pan, float *volume)
{
    if (pitch) {
        *pitch = 1.0f;
    }
    if (pan) {
        *pan = 1.0f;
    }
    if (volume) {
        *volume = 1.0f;
    }
}

// GetNoSwitch
long __stdcall GetNoSwitch(void *object, long id)
{
    return 0;
}

// GetNoLayer
long __stdcall GetNoLayer(void *object, long index, int is_switch)
{
    return 0;
}

// GetNoImpact
void __stdcall GetNoImpact(void *object, SynthParam *param)
{
}

// GetNoRolling
void __stdcall GetNoRolling(void *object, SynthParam *param)
{
}

// GetNoScraping
void __stdcall GetNoScraping(void *object, SynthParam *param)
{
}

// GetNoOcclusion
int __stdcall GetNoOcclusion(void *object, OcclusionParam *occlusion)
{
    return 0;
}

// IsAlwaysHeard
int __stdcall IsAlwaysHeard(void *object, void *microphone)
{
    return 1;
}

// GetStandardAxisX
void __stdcall GetStandardAxisX(void *object, FloatVector *vector)
{
    if (vector) {
        vector->x = 1.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
    }
}

// GetStandardAxisY
void __stdcall GetStandardAxisY(void *object, FloatVector *vector)
{
    if (vector) {
        vector->x = 0.0f;
        vector->y = 1.0f;
        vector->z = 0.0f;
    }
}

// GetStandardAxisZ
void __stdcall GetStandardAxisZ(void *object, FloatVector *vector)
{
    if (vector) {
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 1.0f;
    }
}

// GetMicrophoneOrigin: stands in for the position or speed of a microphone
void __stdcall GetMicrophoneOrigin(void *microphone, FloatVector *vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

// GetMicrophoneNormal
void __stdcall GetMicrophoneNormal(void *microphone, FloatVector *vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 1.0f;
}

// GetMicrophoneTangent
void __stdcall GetMicrophoneTangent(void *microphone, FloatVector *vector)
{
    vector->x = 1.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

// InitMicrophones
void InitMicrophones()
{
    GMicrophones.first = 0;
    GMicrophones.last = 0;
    GMicrophones.count = 0;
    GMicrophoneCount = 0;
    GMicrophoneCallbacks.get_position = GetMicrophoneOrigin;
    GMicrophoneCallbacks.get_speed = GetMicrophoneOrigin;
    GMicrophoneCallbacks.get_normal = GetMicrophoneNormal;
    GMicrophoneCallbacks.get_tangent = GetMicrophoneTangent;
}

// GetNoSubVector: stands in for the position or speed of a part of an object
void __stdcall GetNoSubVector(void *object, long sub_object, FloatVector *vector)
{
    if (vector) {
        vector->x = 0.0f;
        vector->y = 0.0f;
        vector->z = 0.0f;
    }
}

// FreeObjectTypes
void FreeObjectTypes()
{
    long i;

    for (i = 0; i < GObjectTypes.count; i++) {
        if (GObjectTypes.types[i].fade.fade.timer != SND_TIMER_NONE) {
            DESTROY_FADE_TIMER(GObjectTypes.types[i].fade.fade);
        }
    }
    SND_fn_vFreeSnd(GObjectTypes.types);
    GObjectTypes.count = 0;
    GObjectTypes.types = 0;
}

// FreeSpareItems
void FreeSpareItems()
{
    SpareItem *item = GSpareItems.first;
    SpareItem *next;

    if (item) {
        for (next = item->next; item; item = next, next = item ? item->next : 0) {
            SND_fn_vFreeSnd(item);
        }
    }
    GSpareItemCount = 0;
}

// InitPlayingEvents
void InitPlayingEvents()
{
    GPlayingEvents.first = 0;
    GPlayingEvents.last = 0;
    GPlayingEvents.count = 0;
}

// SetCallbacks: gives a type of objects its callbacks, the standard ones where the game has none
static void SetCallbacks(ObjectType *type, const ObjectCallbacks *callbacks)
{
    SND_fn_vMemCopySnd(&type->callbacks, callbacks, sizeof(type->callbacks));
    if (!type->callbacks.get_position) {
        type->callbacks.get_position = GDefaultObjectCallbacks.get_position;
    }
    if (!type->callbacks.get_speed) {
        type->callbacks.get_speed = GDefaultObjectCallbacks.get_speed;
    }
    if (!type->callbacks.get_extras) {
        type->callbacks.get_extras = GDefaultObjectCallbacks.get_extras;
    }
    if (!type->callbacks.get_switch) {
        type->callbacks.get_switch = GDefaultObjectCallbacks.get_switch;
    }
    if (!type->callbacks.get_layer) {
        type->callbacks.get_layer = GDefaultObjectCallbacks.get_layer;
    }
    if (!type->callbacks.get_occlusion) {
        type->callbacks.get_occlusion = GDefaultObjectCallbacks.get_occlusion;
    }
    if (!type->callbacks.is_heard) {
        type->callbacks.is_heard = GDefaultObjectCallbacks.is_heard;
    }
    if (!type->callbacks.get_axis_x) {
        type->callbacks.get_axis_x = GDefaultObjectCallbacks.get_axis_x;
    }
    if (!type->callbacks.get_axis_y) {
        type->callbacks.get_axis_y = GDefaultObjectCallbacks.get_axis_y;
    }
    if (!type->callbacks.get_axis_z) {
        type->callbacks.get_axis_z = GDefaultObjectCallbacks.get_axis_z;
    }
}

// SetStandardSubCallbacks
static void SetStandardSubCallbacks(long object_type)
{
    SND_fn_vMemCopySnd(&GObjectTypes.types[object_type].sub_callbacks, &GDefaultSubObjectCallbacks,
                       sizeof(GDefaultSubObjectCallbacks));
}

// StopEventById: ends one event when it may be faded out
static void StopEventById(long id, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    ENTER_SOUND(5604);
    playing = FindEvent(id);
    if (playing && CanFadeOut(playing)) {
        FadeEventOut(&playing, FLOAT_TO_REAL(time), fade_type);
    }
    QUIT_SOUND();
}

// QueryEvent: tells the game what it asks for about an event
void QueryEvent(SoundEvent *event, EventInfo *info)
{
    if (info) {
        info->event_class = 1;
        info->loaded = 0;
        ENTER_SOUND(5749);
        if (info->wanted & 1) {
            info->event_class = GetEventClass(event->type);
        }
        if (info->wanted & 2) {
            info->loaded = IsEventLoaded(event);
        }
        if (info->wanted & 8) {
            info->errors = 0;
            AddEventErrors(event, &info->errors);
        }
        QUIT_SOUND();
    }
}

// StopObjectWithFade: ends all events of an object
void StopObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type)
{
    ENTER_SOUND(5795);
    ForgetObjectVolume(object, object_type);
    EndObjectEvents(object, object_type, FLOAT_TO_REAL(time), fade_type);
    QUIT_SOUND();
}

// StopTypeWithFade: ends all events of a type of objects
void StopTypeWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    ENTER_SOUND(5820);
    ForgetTypeVolumes(object_type);
    EndTypeEvents(object_type, FLOAT_TO_REAL(time), fade_type);
    QUIT_SOUND();
}

// StopAllWithFade
void StopAllWithFade(float time, SND_tdeFadeType fade_type)
{
    long i;

    for (i = 0; i < GObjectTypes.count; i++) {
        StopTypeWithFade(i, time, fade_type);
    }
}

// SetDoppler: how strongly speed changes the pitch; zero turns the effect off
void SetDoppler(float factor)
{
    GDopplerForAll = 0;
    if (factor != 0.0f) {
        GDopplerForAll = 1;
    }
    SetRendererDoppler(FLOAT_TO_REAL(factor));
}

// SetStandardRollOff: sets how sounds without a roll-off of their own fade with the distance
void SetStandardRollOff(const FloatRollOff *roll_off)
{
    const char *error = 0;

    if (!roll_off) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "SND_fn_vSetDefaultSoundRollOff received NULL");
        return;
    }
    if (!CheckRollOff(roll_off, &error)) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, error);
        return;
    }
    RollOffParam real;

    real.rDistSatur = FLOAT_TO_REAL(roll_off->saturation);
    if (roll_off->background == -1.0f) {
        real.rDistBackGround = ROLLOFF_NONE;
    } else {
        real.rDistBackGround = FLOAT_TO_REAL(roll_off->background);
    }
    if (roll_off->transition == -1.0f) {
        real.rDistTransitLinear = ROLLOFF_NONE;
    } else {
        real.rDistTransitLinear = FLOAT_TO_REAL(roll_off->transition);
    }
    if (roll_off->inaudible == -1.0f) {
        real.rDistInaudible = ROLLOFF_NONE;
    } else {
        real.rDistInaudible = FLOAT_TO_REAL(roll_off->inaudible);
    }
    SetRendererRollOff(&real);
}

// GetEventInfo
void GetEventInfo(SoundEvent *event, EventInfo *info)
{
    QueryEvent(event, info);
}

// StopEventNow
void StopEventNow(long id)
{
    StopEventById(id, 0.0f, SND_E_FADE_LINEAR);
}

// StopEventWithFade
void StopEventWithFade(long id, float time, SND_tdeFadeType fade_type)
{
    StopEventById(id, time, fade_type);
}

// GetLastEvent: the last event that the objects of a type played
const SoundEvent *GetLastEvent(long object_type)
{
    if (object_type < GObjectTypes.count && object_type >= 0) {
        return GObjectTypes.types[object_type].last_event;
    }
    return 0;
}

// StartTheme
void StartTheme(void *theme)
{
    ChangeTheme(theme);
}

// GetEventId: the number of the newest playing event of a kind
long GetEventId(SoundEvent *event)
{
    PlayingEvent *playing;
    long id = -1;

    if (GEventsDisabled) {
        return GNextDisabledEvent - 1;
    }
    if (!event) {
        return -1;
    }
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->event == event) {
            id = playing->id;
            break;
        }
    }
    return id;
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
float GetLengthOfEvent(SoundEvent *event)
{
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
    case EVENT_STOP:
    case EVENT_STOP_ALL:
    case EVENT_STOP_AND_GO:
    case EVENT_CHANGE_THEME:
    case EVENT_CHANGE_VOLUME:
    case EVENT_SWITCH:
    default:
        SND_fn_vDisplayErrorEx(E_uwSndInvalidTypeOfEvent, "Invalid sound event type.", 3);
        length = -1.0f;
        break;
    }
    QUIT_SOUND();
    return length;
}

// DeactivateEvent: marks the event of a part of an object that no longer exists
void DeactivateEvent(long sub_object, void *object, long object_type)
{
    PlayingEvent *playing;

    ENTER_SOUND(6701);
    if (sub_object != NO_SUB_OBJECT) {
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->sub_object == sub_object && playing->object == object
                && playing->object_type == object_type) {
                playing->active = 0;
                break;
            }
        }
    }
    QUIT_SOUND();
}

// SetSubObjectCallbacks
void SetSubObjectCallbacks(long object_type, const SubObjectCallbacks *callbacks)
{
    ENTER_SOUND(6739);
    SND_fn_vMemCopySnd(&GObjectTypes.types[object_type].sub_callbacks, callbacks,
                       sizeof(*callbacks));
    QUIT_SOUND();
}

// StopObject
void StopObject(void *object, long object_type, float time, SND_tdeFadeType fade_type)
{
    StopObjectWithFade(object, object_type, time, fade_type);
}

// StopObjectNow
void StopObjectNow(void *object, long object_type)
{
    StopObjectWithFade(object, object_type, 0.0f, SND_E_FADE_LINEAR);
}

// StopType
void StopType(long object_type, float time, SND_tdeFadeType fade_type)
{
    StopTypeWithFade(object_type, time, fade_type);
}

// StopAll
void StopAll(float time, SND_tdeFadeType fade_type)
{
    ENTER_SOUND(6867);
    StopAllWithFade(time, fade_type);
    QUIT_SOUND();
}

// NewMicrophone: adds a microphone that the game moves; null when there is one already
Microphone *NewMicrophone()
{
    Microphone *microphone;

    ENTER_SOUND(6892);
    if (GMicrophoneCount == MAX_MICROPHONES) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Too many microphone");
        GMicrophoneCount--;
        QUIT_SOUND();
        return NO_MICROPHONE;
    }
    GMicrophoneCount++;
    microphone = (Microphone *)SND_fn_pvMallocSnd(sizeof(Microphone));
    microphone->next = 0;
    microphone->previous = 0;
    microphone->list = 0;
    APPEND_TO_LIST(GMicrophones, microphone);
    microphone->id = AddRendererMicrophone(0);
    QUIT_SOUND();
    return microphone;
}

// DeleteMicrophone
void DeleteMicrophone(Microphone *microphone)
{
    ENTER_SOUND(6937);
    GMicrophoneCount--;
    REMOVE_FROM_LIST(microphone);
    RemoveRendererMicrophone(microphone->id);
    SND_fn_vFreeSnd(microphone);
    QUIT_SOUND();
}

// DeleteMicrophones
void DeleteMicrophones()
{
    Microphone *microphone;
    Microphone *next;

    ENTER_SOUND(6972);
    GMicrophoneCount = 0;
    microphone = GMicrophones.first;
    if (microphone) {
        for (next = microphone->next; microphone; microphone = next, next = microphone
             ? microphone->next : 0) {
            RemoveRendererMicrophone(microphone->id);
            REMOVE_FROM_LIST(microphone);
            SND_fn_vFreeSnd(microphone);
        }
    }
    QUIT_SOUND();
}

// SetMicrophoneCallbacks
void SetMicrophoneCallbacks(const MicrophoneCallbacks *callbacks)
{
    ENTER_SOUND(7006);
    SND_fn_vMemCopySnd(&GMicrophoneCallbacks, callbacks, sizeof(GMicrophoneCallbacks));
    QUIT_SOUND();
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

// SetSynthCallbacks: gives a type of objects the callbacks of its synthesized sounds
void SetSynthCallbacks(long object_type, const SynthCallbacks *callbacks)
{
    ENTER_SOUND(7074);
    if (object_type >= 0 && object_type < GObjectTypes.count) {
        SND_fn_vMemCopySnd(&GObjectTypes.types[object_type].synth, callbacks, sizeof(*callbacks));
        QUIT_SOUND();
    } else {
        SND_fn_vDisplayError(E_uwSndGenericWarning,
                             "SND_fn_vSetSynthSoundObjectCB has been called with invalid type id.");
        QUIT_SOUND();
    }
}

// AddObjectType: makes room for a new type of objects and gives its number
long AddObjectType(const ObjectCallbacks *callbacks, const SndReal *volume)
{
    long object_type;
    ObjectVolume *item;
    long i;

    ENTER_SOUND(7114);
    object_type = GObjectTypes.count;
    if (!object_type) {
        object_type = 0;
        GObjectTypes.types = (ObjectType *)SND_fn_pvMallocSnd(sizeof(ObjectType));
    } else {
        GObjectTypes.types = (ObjectType *)SND_fn_pvReAllocSnd(GObjectTypes.types,
                                                            (object_type + 1) * sizeof(ObjectType));
        for (i = 0; i < GObjectTypes.count; i++) {
            for (item = GObjectTypes.types[i].object_volumes.first; item; item = item->next) {
                item->list = &GObjectTypes.types[i].object_volumes;
            }
        }
    }
    SND_fn_vMemsetSnd(&GObjectTypes.types[object_type], 0, sizeof(ObjectType));
    GObjectTypes.types[object_type].object_volumes.first = 0;
    GObjectTypes.types[object_type].object_volumes.last = 0;
    GObjectTypes.types[object_type].object_volumes.count = 0;
    GObjectTypes.types[object_type].last_event = 0;
    GObjectTypes.types[object_type].fade.volume = 0;
    GObjectTypes.types[object_type].fade.from = 0;
    CLEAR_FADE(GObjectTypes.types[object_type].fade.fade);
    GObjectTypes.types[object_type].volume = volume;
    GObjectTypes.count++;
    SetCallbacks(&GObjectTypes.types[object_type], callbacks);
    SetStandardSubCallbacks(object_type);
    QUIT_SOUND();
    return object_type;
}

// SetObjectCallbacks
void SetObjectCallbacks(long object_type, const ObjectCallbacks *callbacks)
{
    ENTER_SOUND(7201);
    if (object_type >= 0 && object_type < GObjectTypes.count) {
        if (object_type) {
            SetCallbacks(&GObjectTypes.types[object_type], callbacks);
        }
    } else {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound object type");
    }
    QUIT_SOUND();
}

// SetObjectTypeData: guess: a word of the type that no recovered code reads
void SetObjectTypeData(long object_type, void *data)
{
    if (object_type >= 0 && object_type < GObjectTypes.count && object_type) {
        GObjectTypes.types[object_type].unk_3c = data;
    }
}

// IgnoreObjectType
void IgnoreObjectType()
{
}

// SetRollOffCallback
void SetRollOffCallback(long object_type, int(__stdcall *get_roll_off)(void *object,
                                                            FloatRollOff *roll_off))
{
    if (object_type >= 0 && object_type < GObjectTypes.count && object_type) {
        GObjectTypes.types[object_type].get_roll_off = get_roll_off;
        return;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning,
                         "SND_fn_vSetRetRollOffSoundObjectType has been called with invalid type id.");
}

// ReadVolume: a volume of the game's own, as a float
float ReadVolume(const SndReal *volume)
{
    if (volume) {
        return REAL_TO_FLOAT(*volume);
    }
    return 0.0f;
}

// WriteVolume: sets a volume that the game shares with a type of objects
void WriteVolume(SndReal *volume, float value)
{
    ENTER_SOUND(7346);
    if (volume) {
        *volume = FLOAT_TO_REAL(value);
    }
    QUIT_SOUND();
}

// PauseAll
void PauseAll()
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7386);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            PauseAtOnce(playing);
        }
        QUIT_SOUND();
    }
}

// ResumeAll
void ResumeAll()
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7422);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            ResumeAtOnce(playing);
        }
        QUIT_SOUND();
    }
}

// PauseObject
void PauseObject(void *object, long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7457);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object == object && playing->object_type == object_type) {
                PauseAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeObject
void ResumeObject(void *object, long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7494);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object == object && playing->object_type == object_type) {
                ResumeAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// PauseType
void PauseType(long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7530);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type == object_type) {
                PauseAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeType
void ResumeType(long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7566);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type == object_type) {
                ResumeAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// PauseOtherTypes
void PauseOtherTypes(long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7602);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type != object_type) {
                PauseAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeOtherTypes
void ResumeOtherTypes(long object_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7639);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type != object_type) {
                ResumeAtOnce(playing);
            }
        }
        QUIT_SOUND();
    }
}

// PauseObjectWithFade
void PauseObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7688);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object == object && playing->object_type == object_type) {
                PauseWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeObjectWithFade
void ResumeObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7738);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object == object && playing->object_type == object_type) {
                ResumeWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// PauseTypeWithFade
void PauseTypeWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7785);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type == object_type) {
                PauseWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeTypeWithFade
void ResumeTypeWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7832);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type == object_type) {
                ResumeWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// PauseAllWithFade
void PauseAllWithFade(float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7879);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            PauseWithFade(playing, time, fade_type);
        }
        QUIT_SOUND();
    }
}

// ResumeAllWithFade
void ResumeAllWithFade(float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7921);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            ResumeWithFade(playing, time, fade_type);
        }
        QUIT_SOUND();
    }
}

// PauseOtherTypesWithFade
void PauseOtherTypesWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(7964);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type != object_type) {
                PauseWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// ResumeOtherTypesWithFade
void ResumeOtherTypesWithFade(long object_type, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    if (GSoundInitialized) {
        ENTER_SOUND(8012);
        for (playing = GPlayingEvents.first; playing; playing = playing->next) {
            if (playing->object_type != object_type) {
                ResumeWithFade(playing, time, fade_type);
            }
        }
        QUIT_SOUND();
    }
}

// OpenStream: opens a stream that the game feeds with samples
long OpenStream(long format, long size, const SoundParameters *parameters, long *buffer_size)
{
    VoiceParam param;
    long stream;
    long opened_size;

    memset(&param, 0, sizeof(param));
    param.iFlags = 1;
    ENTER_SOUND(8054);
    if (parameters) {
        param.Freq = FLOAT_TO_REAL(parameters->pitch);
        param.rVol_dB = FLOAT_TO_REAL(parameters->volume);
        param.ucPan = parameters->pan;
    } else {
        param.Freq = 0x10000;
        param.rVol_dB = 0;
        param.ucPan = 64;
    }
    stream = OpenRendererStream(format, size, &param, &opened_size);
    if (buffer_size) {
        *buffer_size = stream != -1 ? opened_size : 0;
    }
    QUIT_SOUND();
    return stream;
}

// CloseStream
void CloseStream(long stream)
{
    ENTER_SOUND(8110);
    CloseRendererStream(stream);
    QUIT_SOUND();
}

// PauseStream
void PauseStream(long stream)
{
    ENTER_SOUND(8135);
    PauseRendererStream(stream);
    QUIT_SOUND();
}

// ResumeStream
void ResumeStream(long stream)
{
    ENTER_SOUND(8160);
    ResumeRendererStream(stream);
    QUIT_SOUND();
}

// GetStreamTime: how long a stream has played, in seconds
float GetStreamTime(long stream)
{
    SndReal time;

    ENTER_SOUND(8188);
    time = GetRendererStreamTime(stream);
    QUIT_SOUND();
    if (time == DEFAULT_TIME) {
        return -1.0f;
    }
    return REAL_TO_FLOAT(time);
}

// WriteStream
long WriteStream(long stream, void *data, unsigned long size, long flags)
{
    long result;

    ENTER_SOUND(8227);
    result = WriteRendererStream(stream, data, size, flags);
    QUIT_SOUND();
    return result;
}

// GetStreamFreeSize
long GetStreamFreeSize(long stream)
{
    long result;

    ENTER_SOUND(8262);
    result = GetRendererStreamFreeSize(stream);
    QUIT_SOUND();
    return result;
}

// FlushStream: drops the samples that wait and tells how many fit then
long FlushStream(long stream)
{
    long size;

    ENTER_SOUND(8295);
    FlushRendererStream(stream);
    size = GetStreamFreeSize(stream);
    QUIT_SOUND();
    return size;
}

// UpdateStream
void UpdateStream(long stream, const SoundParameters *parameters)
{
    VoiceParam param;

    memset(&param, 0, sizeof(param));
    ENTER_SOUND(8338);
    param.Freq = FLOAT_TO_REAL(parameters->pitch);
    param.rVol_dB = FLOAT_TO_REAL(parameters->volume);
    param.ucPan = parameters->pan;
    param.iFlags = 1;
    UpdateRendererStream(stream, &param);
    QUIT_SOUND();
}

// GetVoiceLimit
long GetVoiceLimit()
{
    long result;

    ENTER_SOUND(8367);
    result = GetVoiceCount();
    QUIT_SOUND();
    return result;
}

// ChangeObjectVolume
void ChangeObjectVolume(void *object, long object_type, float volume)
{
    ENTER_SOUND(8420);
    KeepObjectVolume(object, object_type);
    SetObjectVolume(object, object_type, FLOAT_TO_REAL(volume));
    QUIT_SOUND();
}

// ReadObjectVolume
float ReadObjectVolume(void *object, long object_type)
{
    SndReal volume;

    ENTER_SOUND(8739);
    volume = GetObjectVolume(object, object_type, 0);
    QUIT_SOUND();
    return REAL_TO_FLOAT(volume);
}

// ChangeOtherObjectVolumes
void ChangeOtherObjectVolumes(void *object, long object_type, float volume)
{
    PlayingEvent *playing;

    ENTER_SOUND(8776);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object != object && playing->object_type == object_type) {
            SetObjectVolume(playing->object, playing->object_type, FLOAT_TO_REAL(volume));
        }
    }
    QUIT_SOUND();
}

// ChangeTypeVolume
void ChangeTypeVolume(long object_type, float volume)
{
    ENTER_SOUND(8811);
    SetTypeVolume(object_type, FLOAT_TO_REAL(volume));
    QUIT_SOUND();
}

// ReadTypeVolume
float ReadTypeVolume(long object_type)
{
    SndReal volume;

    ENTER_SOUND(8842);
    volume = GetTypeVolume(object_type, 0);
    QUIT_SOUND();
    return REAL_TO_FLOAT(volume);
}

// ChangeOtherTypeVolumes
void ChangeOtherTypeVolumes(long object_type, float volume)
{
    long i;

    ENTER_SOUND(8875);
    for (i = 0; i < GObjectTypes.count; i++) {
        if (i != object_type) {
            SetTypeVolume(i, FLOAT_TO_REAL(volume));
        }
    }
    QUIT_SOUND();
}

// ChangeObjectVolumesOfType
void ChangeObjectVolumesOfType(long object_type, float volume)
{
    PlayingEvent *playing;

    ENTER_SOUND(8909);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object_type == object_type) {
            SetObjectVolume(playing->object, playing->object_type, FLOAT_TO_REAL(volume));
        }
    }
    QUIT_SOUND();
}

// ChangeAllTypeVolumes
void ChangeAllTypeVolumes(float volume)
{
    long i;

    ENTER_SOUND(8944);
    for (i = 0; i < GObjectTypes.count; i++) {
        SetTypeVolume(i, FLOAT_TO_REAL(volume));
    }
    QUIT_SOUND();
}

// InitPlayEvent: fills in an event that plays a resource of the game's own
void InitPlayEvent(SoundEvent *event)
{
    if (event) {
        SND_fn_vMemsetSnd(event, 0, sizeof(SoundEvent));
        event->type = EVENT_PLAY;
        event->can_fade_out = 1;
        event->is_loop = 1;
        event->loaded = 1;
        event->play.fade_type = SND_E_FADE_LINEAR;
        event->play.pitch = 0x10000;
        event->play.fade_in = 0;
        event->play.period = 0;
        event->play.roll_off.rDistBackGround = ROLLOFF_DEFAULT;
        event->play.roll_off.rDistInaudible = ROLLOFF_DEFAULT;
        event->play.roll_off.rDistSatur = ROLLOFF_DEFAULT;
        event->play.roll_off.rDistTransitLinear = ROLLOFF_DEFAULT;
    }
}

// NewMemoryEvent: an event for samples that the game has in memory
SoundEvent *NewMemoryEvent(void *data, const void *format, int looped)
{
    SoundEvent *event;

    if (GSoundInitialized) {
        event = (SoundEvent *)SND_fn_pvMallocSnd(sizeof(SoundEvent));
        if (!event) {
            return event;
        }
        InitPlayEvent(event);
        event->play.resource = NewMemoryResource(data, format, looped, 0);
        return event;
    }
    return 0;
}

// NewFileEvent: an event for samples that the game has in a file
SoundEvent *NewFileEvent(const char *file, unsigned long offset, void *data, const void *format,
                         int looped)
{
    SoundEvent *event;

    if (GSoundInitialized) {
        event = (SoundEvent *)SND_fn_pvMallocSnd(sizeof(SoundEvent));
        if (!event) {
            return event;
        }
        InitPlayEvent(event);
        event->play.resource = NewFileResource(file, offset, data, format, looped);
        return event;
    }
    return 0;
}

// NewStopEvent: an event that ends another
SoundEvent *NewStopEvent(SoundEvent *stopped)
{
    SoundEvent *event;

    if (GSoundInitialized) {
        event = (SoundEvent *)SND_fn_pvMallocSnd(sizeof(SoundEvent));
        SND_fn_vMemsetSnd(event, 0, sizeof(SoundEvent));
        event->stop.stopped = stopped;
        event->can_fade_out = 1;
        event->is_loop = 1;
        event->type = EVENT_STOP;
        return event;
    }
    return 0;
}

// DeleteEvent: releases an event that the game made
void DeleteEvent(SoundEvent *event)
{
    if (event) {
        switch (event->type) {
        case EVENT_PLAY:
            if (!GEventsDisabled) {
                DeleteResource(event->play.resource);
            }
            break;
        case EVENT_STOP:
            break;
        default:
            SND_fn_vDisplayError(E_uwSndInvalidTypeOfEvent, "");
            return;
        }
        SND_fn_vFreeSnd(event);
    }
}

// SetMainVolume
int SetMainVolume(float volume)
{
    int result;

    ENTER_SOUND(9177);
    result = SetOutputVolume(FLOAT_TO_REAL(volume));
    QUIT_SOUND();
    return result;
}

// FadeGroupVolume
void FadeGroupVolume(float volume, float time, SND_tdeFadeType fade_type, long group, long value)
{
    ChangeGroupVolume(FLOAT_TO_REAL(volume), FLOAT_TO_REAL(time), fade_type, group, value);
}

// ReadGroupVolume
float ReadGroupVolume(long group, long value)
{
    SndReal volume = GetGroupVolume(group, value);

    if (!volume) {
        return 0.0f;
    }
    return REAL_TO_FLOAT(volume);
}

// IsEventPlaying
int IsEventPlaying(long id)
{
    int found = 0;
    PlayingEvent *playing;

    if (GEventsDisabled) {
        return 0;
    }
    if (id == -1) {
        return 0;
    }
    ENTER_SOUND(9272);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->id == id) {
            found = 1;
            break;
        }
    }
    QUIT_SOUND();
    return found;
}

// IsObjectPlaying: whether an object plays any event
int IsObjectPlaying(void *object, long object_type)
{
    int found = 0;
    PlayingEvent *playing;

    ENTER_SOUND(9306);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object == object && playing->object_type == object_type) {
            found = 1;
            break;
        }
    }
    QUIT_SOUND();
    return found;
}

// IsAnythingPlaying
int IsAnythingPlaying()
{
    int result;

    ENTER_SOUND(9339);
    result = GPlayingEvents.count > 0;
    QUIT_SOUND();
    return result;
}

// GetEngineVersion
void GetEngineVersion(int *major, int *minor, int *build)
{
    ParseVersion(major, minor, build, "18.18.0");
}

// StopUnloadedEvent: ends all that plays an event whose bank or map goes
void StopUnloadedEvent(const SoundEvent *event)
{
    PlayingEvent *playing;
    PlayingEvent *next;
    long i;

    if (!GEventsDisabled) {
        playing = GPlayingEvents.first;
        if (playing) {
            for (next = playing->next; playing; playing = next, next = playing
                 ? playing->next : 0) {
                if (playing->event == event) {
                    char message[256] = "";

                    sprintf(message,
                            "WARNING: Event 0x%x needed to be stopped because it is beign unloaded. "
                                     "The gamedata should be modified so that never happens again.",
                            playing->event->id);
                    SND_fn_vDisplayError(E_uwSndGenericWarning, message);
                    StopEvent(&playing);
                }
            }
        }
        for (i = 0; i < GObjectTypes.count; i++) {
            if (GObjectTypes.types[i].last_event == event) {
                GObjectTypes.types[i].last_event = 0;
            }
        }
    }
}

// FindChannel
long FindChannel(const char *name)
{
    return FindTrackChannel(name);
}

// CanPlayEvents
int CanPlayEvents()
{
    if (!GSoundInitialized) {
        return 1;
    }
    return !GEventsDisabled;
}

// SND_fn_bGetRollOffStaticParameter: the roll-off an event has of its own
extern "C" int __stdcall SND_fn_bGetRollOffStaticParameter(const SoundEvent *event,
                                                           FloatRollOff *roll_off)
{
    VoiceParam param;

    memset(&param, 0, sizeof(param));
    if (event && roll_off) {
        GetEventRollOff(event, &param);
        if (param.iFlags & 4) {
            if (param.xExtra.stRollOff.rDistBackGround == ROLLOFF_NONE) {
                roll_off->background = -1.0f;
            } else {
                roll_off->background = REAL_TO_FLOAT(param.xExtra.stRollOff.rDistBackGround);
            }
            if (param.xExtra.stRollOff.rDistInaudible == ROLLOFF_NONE) {
                roll_off->inaudible = -1.0f;
            } else {
                roll_off->inaudible = REAL_TO_FLOAT(param.xExtra.stRollOff.rDistInaudible);
            }
            roll_off->saturation = REAL_TO_FLOAT(param.xExtra.stRollOff.rDistSatur);
            if (param.xExtra.stRollOff.rDistTransitLinear == ROLLOFF_NONE) {
                roll_off->transition = -1.0f;
            } else {
                roll_off->transition = REAL_TO_FLOAT(param.xExtra.stRollOff.rDistTransitLinear);
            }
            return 1;
        }
    }
    return 0;
}

// SetOutputMode
int SetOutputMode(long mode)
{
    return SetVoiceOutputMode(mode);
}

// GetOutputMode
long GetOutputMode()
{
    return GetVoiceOutputMode();
}

// SupportsOutputMode
int SupportsOutputMode(long mode)
{
    return SupportsVoiceOutputMode(mode);
}

// FadeTypeVolume
static void FadeTypeVolume(long object_type, SndReal volume, float time, SND_tdeFadeType fade_type)
{
    SndReal current;

    if (time == 0.0f) {
        SetTypeVolume(object_type, volume);
        return;
    }
    current = GetTypeVolume(object_type, 1);
    if (GObjectTypes.types[object_type].fade.fade.state) {
        DESTROY_FADE_TIMER(GObjectTypes.types[object_type].fade.fade);
        GObjectTypes.types[object_type].fade.from = current;
    } else {
        GObjectTypes.types[object_type].fade.from = GObjectTypes.types[object_type].fade.volume;
    }
    GObjectTypes.types[object_type].fade.volume = volume;
    GObjectTypes.types[object_type].fade.fade.paused = 0;
    GObjectTypes.types[object_type].fade.fade.duration = FLOAT_TO_REAL(time);
    GObjectTypes.types[object_type].fade.fade.state =
        GObjectTypes.types[object_type].fade.from >= volume ? FADE_DOWN : FADE_UP;
    GObjectTypes.types[object_type].fade.fade.type = fade_type;
    GObjectTypes.types[object_type].fade.fade.elapsed = 0;
    GObjectTypes.types[object_type].fade.fade.timer = SND_fn_lCreateTimer();
}

// FadeObjectVolume
static void FadeObjectVolume(void *object, long object_type, SndReal volume, float time,
                             SND_tdeFadeType fade_type)
{
    ObjectVolume *item;
    ObjectType *type;
    SndReal current;

    if (time == 0.0f) {
        SetObjectVolume(object, object_type, volume);
        return;
    }
    current = GetObjectVolume(object, object_type, 1);
    for (item = GObjectTypes.types[object_type].object_volumes.first; item; item = item->next) {
        if (item->object == object) {
            break;
        }
    }
    if (!item) {
        item = (ObjectVolume *)SND_fn_pvMallocSnd(sizeof(ObjectVolume));
        if (!item) {
            SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError,
                                   "ChangeVolumeForObjectWithFade> Cannot change volume for object, out of memory.",
                                   3);
            return;
        } else {
            item->next = 0;
            item->previous = 0;
            item->list = 0;
            type = &GObjectTypes.types[object_type];
            APPEND_TO_LIST(type->object_volumes, item);
            item->object = object;
            item->volume.fade.timer = SND_TIMER_NONE;
        }
    } else {
        if (volume == item->volume.volume) {
            SetObjectVolume(object, object_type, volume);
            return;
        }
        if (item->volume.fade.timer != SND_TIMER_NONE) {
            DESTROY_FADE_TIMER(item->volume.fade);
        }
    }
    item->volume.volume = volume;
    item->volume.from = current;
    item->volume.fade.paused = 0;
    item->volume.fade.state = current >= volume ? FADE_DOWN : FADE_UP;
    item->volume.fade.type = fade_type;
    item->volume.fade.duration = FLOAT_TO_REAL(time);
    item->volume.fade.elapsed = 0;
    item->volume.fade.timer = SND_fn_lCreateTimer();
}

// StartSynth: starts or ends a synthesized sound; null when there is nothing left to play
static ResourceVoice *StartSynth(PlayingEvent **playing, const VoiceParam *param, long synth_kind)
{
    PlayingEvent *ended;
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
    case SYNTH_STOP_ROLLING:
        ended = FindSynth(started->object, started->object_type, SYNTH_ROLLING);
        if (ended && !GetSynthPlayer()->StopRolling((SynthVoice *)ended->sound.voice)) {
            ended->sound.voice = NO_VOICE;
            StopEvent(&ended);
        }
        StopEvent(&started);
        *playing = 0;
        return 0;
    case SYNTH_STOP_SCRAPING:
        ended = FindSynth(started->object, started->object_type, SYNTH_SCRAPING);
        if (ended && !GetSynthPlayer()->StopScraping((SynthVoice *)ended->sound.voice)) {
            ended->sound.voice = NO_VOICE;
            StopEvent(&ended);
        }
        StopEvent(&started);
        *playing = 0;
        return 0;
    }
    return NO_VOICE;
}

// IsStillPlaying: whether the sound at the end of a chain of switches plays; ends the events when not
static int IsStillPlaying(PlayingEvent **playing)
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

// StartSound: starts the sound of an event
static int StartSound(long sub_object, void *object, long object_type, SoundEvent *event,
                      float fade_in,
                      SND_tdeFadeType fade_type, long start, long synth_kind,
                          const VoiceParam *param,
                      PlayingEvent **result)
{
    PlayingEvent *playing;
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
        playing->sound.voice = StartSynth(&playing, &sound_param, synth_kind);
        if (!playing) {
            return 1;
        }
    } else {
        playing->sound.voice = PlayResource(playing->sound.resource, playing->sound.priority,
                                                &sound_param,
                                                playing->event->owner, playing->event->unk_54,
                                                    &GLayerParam);
    }
    if (playing->sound.voice == NO_VOICE) {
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

// StartVolumeChange
static int StartVolumeChange(void *object, long object_type, SoundEvent *event)
{
    SndReal fade = event->volume.fade;
    SND_tdeFadeType fade_type;

    if (fade == DEFAULT_TIME) {
        fade = GetDefaultVolumeFade();
        fade_type = GetDefaultVolumeFadeType();
    } else {
        fade_type = event->volume.fade_type;
    }
    if (event->volume.group != -1) {
        ChangeGroupVolume(event->volume.volume, fade, fade_type, event->volume.group,
                          event->volume.group_value);
        return 1;
    }
    if (event->volume.for_type) {
        FadeTypeVolume(object_type, event->volume.volume, REAL_TO_FLOAT(fade), fade_type);
    } else {
        FadeObjectVolume(object, object_type, event->volume.volume, REAL_TO_FLOAT(fade), fade_type);
    }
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

static int UpdateEvent(PlayingEvent **playing, const VoiceParam *param);

// UpdateSwitch: plays another event when the value of the switch has changed
static int UpdateSwitch(PlayingEvent **playing, const VoiceParam *param)
{
    if ((*playing)->event->selection.follow_switch) {
        long value = GObjectTypes.types[(*playing)->object_type].callbacks.get_switch(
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
static int UpdateStopAndGo(PlayingEvent **playing, const VoiceParam *param)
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

// InitObjectTypes
void InitObjectTypes()
{
    GObjectTypes.count = 0;
    AddObjectType(&GDefaultObjectCallbacks, 0);
}

// PlayObjectEvent: plays an event for an object and gives its number
static long PlayObjectEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                            long unused,
                            float fade_in, SND_tdeFadeType fade_type, long start, long synth_kind)
{
    PlayingEvent *playing;
    long id;

    if (!GSoundInitialized || !event) {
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

// DoesSubObjectExist: asks the game whether the part of an object is still there
static __forceinline int DoesSubObjectExist(long sub_object, void *object, long object_type)
{
    int exists;

    if (!GObjectTypes.types[object_type].sub_callbacks.exists) {
        return 1;
    }
    exists = GObjectTypes.types[object_type].sub_callbacks.exists(object, sub_object);
    if (!exists) {
        DeactivateEvent(sub_object, object, object_type);
    }
    return exists;
}

// InitSound: starts the sound engine for a project; false when the renderer did not start
int InitSound(const SoundSettings *settings)
{
    int started;

    SND_fn_vInitThreadSnd();
    QuitCriticalSectionTool();
    SND_fn_vSetSoftDirectory(settings->directory);
    SND_fn_vInitErrorSnd((unsigned long)settings);
    if (!SND_fn_bInitMallocSnd()) {
        SND_fn_vDesInitErrorSnd();
        SND_fn_vDesInitThreadSnd();
        return 0;
    }
    InitBanks(settings);
    InitObjectTypes();
    InitMicrophones();
    InitPlayingEvents();
    started = InitResources(settings);
    InitSynthPlayer();
    InitProjectInfo();
    InitFileTables();
    GSoundInitialized = 1;
    GRendererStarted = started == 1;
    QUIT_SOUND();
    if (started == 1) {
        return 1;
    }
    return 0;
}

// ShutDownSound
void ShutDownSound()
{
    if (GSoundInitialized) {
        GSoundInitialized = 0;
        DeleteMicrophones();
        ENTER_SOUND(5992);
        StopAllWithFade(0.0f, SND_E_FADE_LINEAR);
        FreeObjectTypes();
        FreeSpareItems();
        CloseProject();
        if (GRendererStarted) {
            StopStreams();
            CloseFiles();
            EndResources();
        }
        SND_fn_vDesInitThreadSnd();
        SND_fn_vDesInitMallocSnd();
        SND_fn_vDesInitErrorSnd();
        FreeBanks();
        GEventsDisabled = 0;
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

// PlayEventWithFade
long PlayEventWithFade(void *object, long object_type, SoundEvent *event, long unused,
                       float fade_in,
                       SND_tdeFadeType fade_type, long start)
{
    long id;

    ENTER_SOUND(6261);
    id = PlayObjectEvent(NO_SUB_OBJECT, object, object_type, event, unused, fade_in, fade_type,
                         start, 0);
    QUIT_SOUND();
    return id;
}

// PlayEvent
long PlayEvent(void *object, long object_type, SoundEvent *event, long unused, long start)
{
    long id;

    ENTER_SOUND(6295);
    id = PlayObjectEvent(NO_SUB_OBJECT, object, object_type, event, unused, 0.0f, SND_E_FADE_LINEAR,
                         start, 0);
    QUIT_SOUND();
    return id;
}

// PlaySubObjectEvent: plays an event at a part of an object
long PlaySubObjectEvent(long sub_object, void *object, long object_type, SoundEvent *event,
                        long unused,
                        float fade_in, SND_tdeFadeType fade_type, long start)
{
    long id;

    ENTER_SOUND(6330);
    id = PlayObjectEvent(sub_object, object, object_type, event, unused, fade_in, fade_type, start,
                         0);
    QUIT_SOUND();
    return id;
}

// SetVoiceLimit
void SetVoiceLimit(long count)
{
    ENTER_SOUND(8391);
    SynchronizeSound();
    SetVoiceCount(count);
    QUIT_SOUND();
}

// FadeVolumeOfObject
void FadeVolumeOfObject(void *object, long object_type, float volume, float time,
                        SND_tdeFadeType fade_type)
{
    ENTER_SOUND(8468);
    KeepObjectVolume(object, object_type);
    FadeObjectVolume(object, object_type, FLOAT_TO_REAL(volume), time, fade_type);
    QUIT_SOUND();
}

// FadeVolumeOfType
void FadeVolumeOfType(long object_type, float volume, float time, SND_tdeFadeType fade_type)
{
    ENTER_SOUND(8512);
    FadeTypeVolume(object_type, FLOAT_TO_REAL(volume), time, fade_type);
    QUIT_SOUND();
}

// FadeVolumesOfObjects
void FadeVolumesOfObjects(long object_type, float volume, float time, SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    ENTER_SOUND(8558);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object_type == object_type) {
            FadeObjectVolume(playing->object, playing->object_type, FLOAT_TO_REAL(volume), time,
                             fade_type);
        }
    }
    QUIT_SOUND();
}

// FadeVolumesOfOtherObjects
void FadeVolumesOfOtherObjects(void *object, long object_type, float volume, float time,
                               SND_tdeFadeType fade_type)
{
    PlayingEvent *playing;

    ENTER_SOUND(8614);
    for (playing = GPlayingEvents.first; playing; playing = playing->next) {
        if (playing->object != object && playing->object_type == object_type) {
            FadeObjectVolume(playing->object, playing->object_type, FLOAT_TO_REAL(volume), time,
                             fade_type);
        }
    }
    QUIT_SOUND();
}

// FadeVolumesOfTypes
void FadeVolumesOfTypes(float volume, float time, SND_tdeFadeType fade_type)
{
    long i;

    ENTER_SOUND(8661);
    for (i = 0; i < GObjectTypes.count; i++) {
        FadeTypeVolume(i, FLOAT_TO_REAL(volume), time, fade_type);
    }
    QUIT_SOUND();
}

// FadeVolumesOfOtherTypes
void FadeVolumesOfOtherTypes(long object_type, float volume, float time, SND_tdeFadeType fade_type)
{
    long i;

    ENTER_SOUND(8704);
    for (i = 0; i < GObjectTypes.count; i++) {
        if (i != object_type) {
            FadeTypeVolume(i, FLOAT_TO_REAL(volume), time, fade_type);
        }
    }
    QUIT_SOUND();
}
