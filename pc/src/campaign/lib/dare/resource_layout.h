// resource_layout.h -- the resources in memory as the sources of the mixer read them
#ifndef CAMPAIGN_LIB_DARE_RESOURCE_LAYOUT_H
#define CAMPAIGN_LIB_DARE_RESOURCE_LAYOUT_H

#include "sound_resource.h"

// tdstBlockResourceMem holds one of these. All names are invented.

// Where the bytes of a resource lie.
struct SourceData {
    int is_external;
    char *data;                     // the name of a file when is_external is set
    unsigned long start;
    unsigned long byte_rate;
    unsigned long size;
    unsigned long sample_count;
};

// TYPE_SAMPLE
struct SampleResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    int loaded;
    int bBalance;
    unsigned long data_size;
    unsigned long unk_18;
    unsigned long unk_1c;
    int owned;
    unsigned long loop_start_size;
    unsigned long loop_start_samples;
    unsigned long rate;
    unsigned long bits;
    unsigned long channels;
    SourceData source;
    long decoder_type;
};

// One track of a multitrack resource.
struct TrackLayout {
    unsigned long rate;
    unsigned long bits;
    unsigned long channels;
    long decoder_type;
    long volume;
    unsigned long unk_14;
};

// TYPE_MULTITRACK
struct MultiTrackResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    int loaded;
    long group;
    unsigned long track_count;
    int is_looped;
    unsigned long unk_1c;
    unsigned long unk_20;
    SourceData source;
    TrackLayout *tracks;
    long count;
};

// TYPE_SILENCE
struct SilenceResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    int loaded;
    long length;
};

// One tone in which a body rings.
struct Mode {
    float frequency;
    float volume;
    float decay;
};

struct ModeList {
    Mode *modes;
    long count;
};

struct FactorList {
    float *factors;
    long count;
};

// An object that something can hit. The body with the number -1 stands for those that are not listed.
struct SynthBody {
    long id;
    ModeList modes;
    FactorList noise_factors;
};

struct SynthBodyList {
    SynthBody *items;
    long count;
};

struct SynthData {
    int has_impact_noise;
    int has_rolling_filter;
    unsigned long unk_08;
    unsigned long unk_0c;
    float max_speed;
    float impact_volume;
    float contact_time;             // added to that of the surface
    float rolling_volume;
    float scraping_volume;
    float noise_level;              // decibels
    float noise_decay;
    float noise_volume;
    unsigned long lowest_frequency;
    unsigned long highest_frequency;
    unsigned long bits;
    unsigned long channels;
    unsigned long rate;
    SynthBodyList bodies;
};

// TYPE_SYNTH
struct SynthResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    int loaded;
    SynthData data;
};

#endif
