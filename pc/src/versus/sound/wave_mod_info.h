// wave_mod_info.h -- the places in a .wav file that halving its rate or its bits changes
#ifndef VERSUS_SOUND_WAVE_MOD_INFO_H
#define VERSUS_SOUND_WAVE_MOD_INFO_H

#include "../../unreal_types.h"

template <class T> class TArray;
struct FSampleLoop;

class FWaveModInfo {
public:
    FWaveModInfo()
    {
        NoiseGate = 0;
        SampleLoopsNum = 0;
    }

    UBOOL ReadWaveInfo(TArray<BYTE> &WavData);
    UBOOL UpdateWave(TArray<BYTE> &WavData);
    void Reduce16to8();
    void HalveRate();
    void HalveReduce16to8();

    DWORD Pad16Bit(DWORD InDW) { return ((InDW + 1) & ~1); }

    _WORD *pFormatTag;
    DWORD *pSamplesPerSec;
    DWORD *pAvgBytesPerSec;
    _WORD *pBlockAlign;
    _WORD *pBitsPerSample;
    _WORD *pChannels;
    DWORD OldBitsPerSample;
    DWORD *pWaveDataSize;
    DWORD *pMasterSize;
    BYTE *SampleDataStart;
    BYTE *SampleDataEnd;
    DWORD SampleDataSize;
    BYTE *WaveDataEnd;
    INT SampleLoopsNum;
    FSampleLoop *pSampleLoop;
    DWORD NewDataSize;
    UBOOL NoiseGate;
};

#endif
