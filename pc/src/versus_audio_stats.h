// versus_audio_stats.h -- the audio statistics the Versus executable registers with GStats
#ifndef VERSUS_AUDIO_STATS_H
#define VERSUS_AUDIO_STATS_H

#include "versus_engine_stats.h"

// The indices of the "Audio" statistics in GStats. The class name is invented, after
// FEngineStats; each member is named by its offset and described by the text it registers.
class FAudioStats {
public:
    void Init();

    BYTE unk_0[0x4];
    INT  unk_4;     // "PlaySound", in milliseconds
    INT  unk_8;     // "Update", in milliseconds
    INT  unk_c;     // "Occlusion", in milliseconds
    INT  unk_10;    // "PlaySound", a count beside its time
    INT  unk_14;    // "Occlusion", a count beside its time
    INT  unk_18;    // "Streaming"
    INT  unk_1c;    // "Streaming HD"
    INT  unk_20;    // "Regular"
    INT  unk_24;    // "StoppedSounds"
    INT  unk_28;    // "CurrentMusicId"
    INT  unk_2c;    // "KB Data"
    INT  unk_30;    // "KB Static Buffers"
};

#endif
