// sequence_player.h -- a sound that plays its resources one after the other
#ifndef CAMPAIGN_LIB_DARE_SEQUENCE_PLAYER_H
#define CAMPAIGN_LIB_DARE_SEQUENCE_PLAYER_H

#include "linked_list.h"
#include "resource_voice.h"

// All names are invented.
struct SequenceResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    unsigned long unk_0c;
    int looped;
    long loop_start;
    long loop_end;
    long loop_count;                // 0 repeats without end
    unsigned long element_limit;
    long length;
    long loop_time;
    tdstBlockResourceMem **elements;
    long element_count;
};

struct SequenceResourceDisk {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    unsigned long element_offset;
    unsigned long unk_10;
    long volume;
    int looped;
    long loop_start;
    long loop_end;
    long loop_count;
    unsigned long element_count;
    long length;
    long loop_time;
};

struct SequencePlayer {
    SequenceResource *resource;
    void *owner;
    long priority;
    ResourceVoice *voice;
    unsigned long index;
    long loops;
    int loops_done;
    int playing;
    long time;
    VoiceParam param;
    int has_control;
    MultiLayerControl control;
    SequencePlayer *next;
    SequencePlayer *previous;
    LinkedList<SequencePlayer> *list;
};

extern LinkedList<SequencePlayer> GSequencePlayers;

#endif
