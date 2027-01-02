// sound_fades.cpp -- fades of the sound volumes of a type and of an object (sound3d.c)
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

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
static ObjectType *GObjectTypeTable;

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void RemoveObjectVolume(void *object, long object_type);
SndReal GetObjectVolume(void *object, long object_type, int during_fade);
void KeepObjectVolume(void *object, long object_type);

// SetTypeVolume: gives all objects of a type a volume at once
static void SetTypeVolume(long object_type, SndReal volume)
{
    if (GObjectTypeTable[object_type].fade.fade.state) {
        DESTROY_FADE_TIMER(GObjectTypeTable[object_type].fade.fade);
        CLEAR_FADE(GObjectTypeTable[object_type].fade.fade);
        GObjectTypeTable[object_type].fade.from = volume;
    }
    GObjectTypeTable[object_type].fade.volume = volume;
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
    for (item = GObjectTypeTable[object_type].object_volumes.first; item; item = item->next) {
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
        type = &GObjectTypeTable[object_type];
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
    if (GObjectTypeTable[object_type].fade.fade.state && during_fade) {
        SndReal duration = GObjectTypeTable[object_type].fade.fade.duration;
        SndReal time;

        time = SND_fn_rGetCurrentTime(GObjectTypeTable[object_type].fade.fade.timer) + GObjectTypeTable[object_type].fade.fade.elapsed;

        if (time >= duration) {
            SND_fn_vDestroyTimer(GObjectTypeTable[object_type].fade.fade.timer);
            CLEAR_FADE(GObjectTypeTable[object_type].fade.fade);
            GObjectTypeTable[object_type].fade.fade.timer = SND_TIMER_NONE;
            return GObjectTypeTable[object_type].fade.from =
                GObjectTypeTable[object_type].fade.volume;
        }
        SndReal ratio = SND_fn_rDivRealRealQuickSnd(time, duration);

        return InterpolateVolume(ratio, GObjectTypeTable[object_type].fade.fade.type,
                                 GObjectTypeTable[object_type].fade.from,
                                 GObjectTypeTable[object_type].fade.volume);
    }
    return GObjectTypeTable[object_type].fade.volume;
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

// FadeTypeVolume
static void FadeTypeVolume(long object_type, SndReal volume, float time, SND_tdeFadeType fade_type)
{
    SndReal current;

    if (time == 0.0f) {
        SetTypeVolume(object_type, volume);
        return;
    }
    current = GetTypeVolume(object_type, 1);
    if (GObjectTypeTable[object_type].fade.fade.state) {
        DESTROY_FADE_TIMER(GObjectTypeTable[object_type].fade.fade);
        GObjectTypeTable[object_type].fade.from = current;
    } else {
        GObjectTypeTable[object_type].fade.from = GObjectTypeTable[object_type].fade.volume;
    }
    GObjectTypeTable[object_type].fade.volume = volume;
    GObjectTypeTable[object_type].fade.fade.paused = 0;
    GObjectTypeTable[object_type].fade.fade.duration = FLOAT_TO_REAL(time);
    GObjectTypeTable[object_type].fade.fade.state =
        GObjectTypeTable[object_type].fade.from >= volume ? FADE_DOWN : FADE_UP;
    GObjectTypeTable[object_type].fade.fade.type = fade_type;
    GObjectTypeTable[object_type].fade.fade.elapsed = 0;
    GObjectTypeTable[object_type].fade.fade.timer = SND_fn_lCreateTimer();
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
    for (item = GObjectTypeTable[object_type].object_volumes.first; item; item = item->next) {
        if (item->object == object) {
            break;
        }
    }
    if (item) {
        if (volume == item->volume.volume) {
            SetObjectVolume(object, object_type, volume);
            return;
        }
        if (item->volume.fade.timer != SND_TIMER_NONE) {
            DESTROY_FADE_TIMER(item->volume.fade);
        }
    } else {
        item = (ObjectVolume *)SND_fn_pvMallocSnd(sizeof(ObjectVolume));
        if (!item) {
            SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError,
                                   "ChangeVolumeForObjectWithFade> Cannot change volume for object, out of memory.",
                                   3);
            return;
        }
            item->next = 0;
            item->previous = 0;
            item->list = 0;
            type = &GObjectTypeTable[object_type];
            APPEND_TO_LIST(type->object_volumes, item);
            item->object = object;
            item->volume.fade.timer = SND_TIMER_NONE;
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
