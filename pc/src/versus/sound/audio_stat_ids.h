// audio_stat_ids.h -- the indices of the audio statistics in GStats (Versus)
#ifndef VERSUS_SOUND_AUDIO_STAT_IDS_H
#define VERSUS_SOUND_AUDIO_STAT_IDS_H

#include "../../unreal_types.h"

extern "C" void *__cdecl memset(void *Dest, int Value, size_t Count);

// The indices of the "Audio" statistics in GStats. The class name is invented, after
// FEngineStats; each member is named by its offset and described by the text it registers.
class FAudioStats {
public:
    FAudioStats() { memset(this, -1, sizeof(*this)); }
    void Init();                            // RVA 0x207730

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
