// multi_layer.h -- a sound made of several layers that game values blend
#ifndef CAMPAIGN_LIB_DARE_MULTI_LAYER_H
#define CAMPAIGN_LIB_DARE_MULTI_LAYER_H

#include "resource_voice.h"

// The error messages call this sound a multilayer; the names below are invented.
#define MAX_LAYERS 16UL

// The value a layer gets at one value of a game parameter.
struct LayerPoint {
    long value;
    long result;
};

struct LayerCurve {
    enum Target { TARGET_VOLUME, TARGET_PITCH, TARGET_PAN };

    long target;
    unsigned long parameter;
    unsigned long point_count;
    unsigned long point_offset;
    LayerPoint *points;
    long loaded_points;
};

// The switch of the game that turns a layer on.
struct LayerSwitch {
    long index;
    int inverted;
};

struct SoundLayer {
    tdstBlockResourceMem *resource;
    long curve_count;
    unsigned long curve_offset;
    LayerSwitch on_switch;
    LayerCurve *curves;
    long loaded_curves;
};

struct MultiLayerResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    unsigned long unk_0c;
    SoundLayer *layers;
    long layer_count;
    long voice_count;
};

struct MultiLayerResourceDisk {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    unsigned long layer_offset;
    unsigned long unk_10;
    long volume;
    long layer_count;
};

// What the curves of a layer changed.
struct LayerChange {
    int volume_set;
    int pitch_set;
    int pan_set;
    long volume;
    long pitch;
    unsigned char pan;
};

struct MultiLayerPlayer {
    ResourceVoice **voices;
    MultiLayerResource *resource;
    void *owner;
};

#endif
