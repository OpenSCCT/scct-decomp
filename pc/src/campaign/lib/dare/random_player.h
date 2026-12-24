// random_player.h -- a sound that plays one of several resources, chosen at random
#ifndef CAMPAIGN_LIB_DARE_RANDOM_PLAYER_H
#define CAMPAIGN_LIB_DARE_RANDOM_PLAYER_H

#include "resource_voice.h"

// All names are invented.
#define NO_ELEMENT (-2)
#define CHOSE_SILENCE (-1)

struct RandomElement {
    tdstBlockResourceMem *resource;
    long probability;
    int can_repeat;
    int used;
};

// The choices of a random sound and what it chose before.
struct RandomChoice {
    unsigned long unk_00;
    long silence_probability;
    int silence_can_repeat;
    int play_all;                   // choose no element twice until all were played
    int start_again;
    long last_choice;
    long last_element;
    unsigned long remaining;
    RandomElement *elements;
    long element_count;
};

struct RandomResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    unsigned long unk_0c;
    RandomChoice choice;
};

struct RandomResourceDisk {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    unsigned long element_offset;
    unsigned long unk_10;
    long volume;
    long element_count;
    long silence_probability;
    int silence_can_repeat;
    int play_all;
};

struct RandomPlayer {
    ResourceVoice *voice;
    RandomResource *resource;
    int silent;
};

#endif
