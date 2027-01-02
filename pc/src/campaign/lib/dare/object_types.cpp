// object_types.cpp -- the types of objects the game has told the sound engine of (sound3d.c)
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

// VIEW: globals of sound3d.c, which are static there, to be joined with sound3d_player.h
#pragma bss_seg(".bss$00")
static long GObjectTypeCount;
#pragma bss_seg(".bss$01")
static ObjectType *GObjectTypeTable;
#pragma bss_seg()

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
    SND_fn_vMemCopySnd(&GObjectTypeTable[object_type].sub_callbacks, &GDefaultSubObjectCallbacks,
                       sizeof(GDefaultSubObjectCallbacks));
}

// AddObjectType: makes room for a new type of objects and gives its number
long AddObjectType(const ObjectCallbacks *callbacks, const SndReal *volume)
{
    long object_type;
    ObjectVolume *item;
    long i;

    ENTER_SOUND(7114);
    if (!GObjectTypeCount) {
        object_type = 0;
        GObjectTypeTable = (ObjectType *)SND_fn_pvMallocSnd(sizeof(ObjectType));
    } else {
        object_type = GObjectTypeCount;
        GObjectTypeTable = (ObjectType *)SND_fn_pvReAllocSnd(GObjectTypeTable,
                                                            (object_type + 1) * sizeof(ObjectType));
        for (i = 0; i < GObjectTypeCount; i++) {
            for (item = GObjectTypeTable[i].object_volumes.first; item; item = item->next) {
                item->list = &GObjectTypeTable[i].object_volumes;
            }
        }
    }
    SND_fn_vMemsetSnd(&GObjectTypeTable[object_type], 0, sizeof(ObjectType));
    GObjectTypeTable[object_type].object_volumes.first = 0;
    GObjectTypeTable[object_type].object_volumes.last = 0;
    GObjectTypeTable[object_type].object_volumes.count = 0;
    GObjectTypeTable[object_type].last_event = 0;
    GObjectTypeTable[object_type].fade.volume = 0;
    GObjectTypeTable[object_type].fade.from = 0;
    CLEAR_FADE(GObjectTypeTable[object_type].fade.fade);
    GObjectTypeTable[object_type].fade.fade.timer = SND_TIMER_NONE;
    GObjectTypeTable[object_type].volume = volume;
    GObjectTypeCount++;
    SetCallbacks(&GObjectTypeTable[object_type], callbacks);
    SetStandardSubCallbacks(object_type);
    QUIT_SOUND();
    return object_type;
}
