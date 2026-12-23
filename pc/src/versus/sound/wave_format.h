// wave_format.h -- the format of uncompressed sound
#ifndef VERSUS_SOUND_WAVE_FORMAT_H
#define VERSUS_SOUND_WAVE_FORMAT_H

#include "../../unreal_types.h"

// mmreg.h declares WAVEFORMATEX with one-byte packing: it is 18 bytes.
#pragma pack(push, 1)
struct WAVEFORMATEX {
    _WORD wFormatTag;
    _WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    _WORD nBlockAlign;
    _WORD wBitsPerSample;
    _WORD cbSize;
};
#pragma pack(pop)

#endif
