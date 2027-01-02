// voice_param.h -- the parameters of a playing sound as the renderer keeps them
#ifndef CAMPAIGN_LIB_DARE_VOICE_PARAM_H
#define CAMPAIGN_LIB_DARE_VOICE_PARAM_H

#include "ds_buffer_ex.h"
#include "sound_library.h"

// The C files see the first part of this block as SoundParam (sound_parameters.h), without the occlusion. The renderer
// copies 0xdc bytes. The names that SoundParam does not have are invented.
struct VoiceParam {
    operator const SoundParam *() const { return (const SoundParam *)this; }

    SndReal Freq;
    SndReal rVol_dB;
    unsigned char ucPan;
    SndVector Pos;
    SndVector Vit;
    int iFlags;
    int iNbLinks;
    OcclusionParam occlusion;
    MicroLink astMicro[1];
    ExtraSoundParam xExtra;
    int has_switches;
    long switches[10];
    long start;
};

#endif
