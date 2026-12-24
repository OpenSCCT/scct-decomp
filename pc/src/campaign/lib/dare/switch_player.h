// switch_player.h -- a sound that plays the resource a switch of the game selects
#ifndef CAMPAIGN_LIB_DARE_SWITCH_PLAYER_H
#define CAMPAIGN_LIB_DARE_SWITCH_PLAYER_H

#include "resource_voice.h"

// All names are invented.
#define NO_SWITCH_VALUE (-1)

struct SwitchElement {
    tdstBlockResourceMem *resource;
    long value;
};

struct SwitchResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    unsigned long unk_0c;
    SwitchElement *elements;
    long element_count;
    unsigned long unk_18;
    long switch_index;
    long default_value;
    int follow_switch;              // change the resource when the switch changes
};

struct SwitchResourceDisk {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    unsigned long element_offset;
    unsigned long unk_10;
    long volume;
    long element_count;
    long switch_index;
    long default_value;
    int follow_switch;
};

struct SwitchPlayer {
    ResourceVoice *voice;
    tdstBlockResourceMem *selected;
    SwitchResource *resource;
    void *owner;
    long priority;
    long volume;
    int silent;
};

#endif
