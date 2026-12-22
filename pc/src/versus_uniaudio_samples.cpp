// versus_uniaudio_samples.cpp -- loading and unloading the samples of the sound device
#include "versus_uniaudio_subsystem.h"
#include "versus_app_memzero.h"

// The parts of a wave file. ReadWaveInfo, RVA 0xe5230, is in versus_vd5_item_0200.cpp.
class FWaveModInfo {
public:
    _WORD *pFormatTag;
    DWORD *pSamplesPerSec;              // +0x4
    DWORD *pAvgBytesPerSec;
    _WORD *pBlockAlign;                 // +0xc
    _WORD *pBitsPerSample;
    _WORD *pChannels;                   // +0x14
    DWORD  OldBitsPerSample;
    DWORD *pWaveDataSize;
    DWORD *pMasterSize;
    BYTE  *SampleDataStart;             // +0x24
    BYTE  *SampleDataEnd;
    DWORD  SampleDataSize;              // +0x2c
    BYTE  *WaveDataEnd;
    INT    SampleLoopsNum;              // +0x34
    void  *pSampleLoop;
    DWORD  NewDataSize;
    UBOOL  NoiseGate;                   // +0x40

    FWaveModInfo()
    {
        NoiseGate = 0;
        SampleLoopsNum = 0;
    }
    UBOOL ReadWaveInfo(TArray<BYTE> &WavData);
};

// FSArray::Add and FSArray::AddZeroed, which the link inlined into LoadSound.
__forceinline INT FSArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    if (!Data)
        Data = ArrayNum * ElementSize > 0 ? GMalloc->Malloc(ArrayNum * ElementSize, FSArrayAddTag)
                                          : 0;
    else
        Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, FSArray_Tag);
    return Index;
}

__forceinline INT FSArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FSoundDevice::LoadSound
UBOOL FSoundDevice::LoadSound(USound *Sound)
{
    if (Sound->Flags & SOURCE_Stream) {
        if (!Sound->Handle) {
            Sound->Handle = AllocateStream() + 1;
            if (Sound->Handle)
                Streams(Sound->Handle - 1).bReserved = 1;
        }
    } else {
        Sound->Data.Load();
        FWaveModInfo WaveInfo;
        WaveInfo.ReadWaveInfo(*(TArray<BYTE> *)&Sound->Data);
        INT i;
        for (i = 0; i < Samples.Num(); i++) {
            if (!Samples(i).Sound)
                break;
        }
        if (i >= Samples.Num())
            i = Samples.AddZeroed();
        Samples(i).FormatTag = 1;
        Samples(i).ChannelCount = *WaveInfo.pChannels;
        Samples(i).SamplesPerSec = *WaveInfo.pSamplesPerSec;
        Samples(i).AvgBytesPerSec = *WaveInfo.pAvgBytesPerSec;
        Samples(i).BlockAlign = *WaveInfo.pBlockAlign;
        Samples(i).BitsPerSample = *WaveInfo.pBitsPerSample;
        Samples(i).ExtraBytes = 0;
        Samples(i).Frequency = *WaveInfo.pSamplesPerSec;
        Samples(i).Sound = Sound;
        Samples(i).Flags = WaveInfo.SampleLoopsNum ? SOURCE_Loop : 0;
        Samples(i).DataBytes = WaveInfo.SampleDataSize;
        Samples(i).Data = WaveInfo.SampleDataStart;
        Sound->Handle = i + 1;
    }
    return 1;
}

// FSoundDevice::UnloadSound
void FSoundDevice::UnloadSound(USound *Sound)
{
    INT Index = Sound->Handle - 1;
    if (Sound->Flags & SOURCE_Stream) {
        CloseUnusedStreams();
    } else if (Sound->Data.ArrayNum > 0) {
        Sound->Data.Unload();
        appMemzero(&Samples(Index), sizeof(FSoundSample));
    }
    Sound->Handle = 0;
}

// FSoundDevice::AllocateStream
INT FSoundDevice::AllocateStream()
{
    for (INT i = 0; i < Streams.Num(); i++) {
        if (!Streams(i).bReserved) {
            appMemzero(&Streams(i), sizeof(FSoundStream));
            return i;
        }
    }
    return -1;
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);

// CloseUnusedStreams is the function at RVA 0x20cfa0. Only the clearing of the stream records is
// here, which decides that the link passes the device on the stack.
void FSoundDevice::CloseUnusedStreams()
{
    for (INT i = 0; i < Streams.Num(); i++) {
        if (Streams(i).Buffer && !Streams(i).bPlaying) {
            Streams(i).Buffer->Release();
            GMalloc->Free(Streams(i).unk_20);
            appMemzero(&Streams(i), sizeof(FSoundStream));
        }
    }
}

INT Driver_Samples(FSoundDevice *Device, USound *Sound, USound *Other)
{
    Escape(&GMalloc);
    Device->UnloadSound(Sound);
    Device->UnloadSound(Other);
    return Device->LoadSound(Sound) + Device->LoadSound(Other);
}
