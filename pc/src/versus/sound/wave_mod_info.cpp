// FWaveModInfo (UnAudio.cpp, Unreal Engine 2): WAV header parsing and
// 16->8 bit reduction. Retail compiled these four bodies without optimisation
// (#pragma optimize off) in an /O2 /GL unit, so the small helpers they call
// (TArray::operator(), Pad16Bit) got LTCG register conventions. Local names
// were chosen so /Od stack-slot order matches retail.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "wave_mod_info.h"
#include "../core/containers.h"

extern "C" void *appMemcpy(void *Dest, const void *Src, INT Count);

#define mmioFOURCC(a, b, c, d) ((DWORD)(BYTE)(a) | ((DWORD)(BYTE)(b) << 8) | ((DWORD)(BYTE)(c) << 16) | ((DWORD)(BYTE)(d) << 24))

struct FRiffWaveHeader
{
    DWORD rID;
    DWORD ChunkLen;
    DWORD wID;
};

struct FRiffChunkOld
{
    DWORD ChunkID;
    DWORD ChunkLen;
};

struct FFormatChunk
{
    _WORD wFormatTag;
    _WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    _WORD nBlockAlign;
    _WORD wBitsPerSample;
    _WORD cbSize;
};

struct FSampleChunk
{
    DWORD dwManufacturer;
    DWORD dwProduct;
    DWORD dwSamplePeriod;
    DWORD dwMIDIUnityNote;
    DWORD dwMIDIPitchFraction;
    DWORD dwSMPTEFormat;
    DWORD dwSMPTEOffset;
    DWORD cSampleLoops;
    DWORD cbSamplerData;
};

struct FSampleLoop
{
    DWORD dwIdentifier;
    DWORD dwType;
    DWORD dwStart;
    DWORD dwEnd;
    DWORD dwFraction;
    DWORD dwPlayCount;
};

#pragma optimize("", off)

UBOOL FWaveModInfo::ReadWaveInfo(TArray<BYTE> &WavData)
{
    FFormatChunk *FmtChunk;
    FRiffWaveHeader *RiffHdr = (FRiffWaveHeader *)&WavData(0);
    WaveDataEnd = &WavData(0) + WavData.Num();

    if (RiffHdr->wID != mmioFOURCC('W', 'A', 'V', 'E'))
        return 0;

    // Effective file size.
    pMasterSize = &RiffHdr->ChunkLen;

    // Locate the 'fmt ' chunk.
    FRiffChunkOld *RiffChunk = (FRiffChunkOld *)&WavData(3 * 4);
    while ((BYTE *)(RiffChunk + 1) < WaveDataEnd && RiffChunk->ChunkID != mmioFOURCC('f', 'm', 't', ' '))
        RiffChunk = (FRiffChunkOld *)((BYTE *)(RiffChunk + 1) + Pad16Bit(RiffChunk->ChunkLen));

    if (RiffChunk->ChunkID != mmioFOURCC('f', 'm', 't', ' '))
        return 0;

    FmtChunk = (FFormatChunk *)(RiffChunk + 1);
    pFormatTag = &FmtChunk->wFormatTag;
    pBitsPerSample = &FmtChunk->wBitsPerSample;
    pSamplesPerSec = &FmtChunk->nSamplesPerSec;
    pAvgBytesPerSec = &FmtChunk->nAvgBytesPerSec;
    pBlockAlign = &FmtChunk->nBlockAlign;
    pChannels = &FmtChunk->nChannels;

    // Look for the 'data' chunk.
    RiffChunk = (FRiffChunkOld *)&WavData(3 * 4);
    while ((BYTE *)(RiffChunk + 1) < WaveDataEnd && RiffChunk->ChunkID != mmioFOURCC('d', 'a', 't', 'a'))
        RiffChunk = (FRiffChunkOld *)((BYTE *)(RiffChunk + 1) + Pad16Bit(RiffChunk->ChunkLen));

    if (RiffChunk->ChunkID != mmioFOURCC('d', 'a', 't', 'a'))
        return 0;

    SampleDataStart = (BYTE *)(RiffChunk + 1);
    pWaveDataSize = &RiffChunk->ChunkLen;
    SampleDataSize = RiffChunk->ChunkLen;
    OldBitsPerSample = FmtChunk->wBitsPerSample;
    SampleDataEnd = SampleDataStart + SampleDataSize;
    NewDataSize = SampleDataSize;

    // Look for an optional 'smpl' chunk.
    RiffChunk = (FRiffChunkOld *)&WavData(3 * 4);
    while ((BYTE *)(RiffChunk + 1) < WaveDataEnd && RiffChunk->ChunkID != mmioFOURCC('s', 'm', 'p', 'l'))
        RiffChunk = (FRiffChunkOld *)((BYTE *)(RiffChunk + 1) + Pad16Bit(RiffChunk->ChunkLen));

    if ((INT)RiffChunk + 4 < (INT)WaveDataEnd && RiffChunk->ChunkID == mmioFOURCC('s', 'm', 'p', 'l'))
    {
        FSampleChunk pSampleChunk;
        appMemcpy(&pSampleChunk, (BYTE *)(RiffChunk + 1), sizeof(FSampleChunk));
        SampleLoopsNum = pSampleChunk.cSampleLoops;
        pSampleLoop = (FSampleLoop *)((BYTE *)(RiffChunk + 1) + sizeof(FSampleChunk));
    }
    return 1;
}

UBOOL FWaveModInfo::UpdateWave(TArray<BYTE> &WavData)
{
    if (NewDataSize < SampleDataSize)
    {
        INT SizeDiff = Pad16Bit(SampleDataSize) - Pad16Bit(NewDataSize);
        *pWaveDataSize = NewDataSize;
        *pMasterSize -= SizeDiff;
        *pBlockAlign = *pChannels * (*pBitsPerSample >> 3);
        *pAvgBytesPerSec = *pBlockAlign * *pSamplesPerSec;
        if (SampleLoopsNum)
        {
            FSampleLoop *pTempSampleLoop = pSampleLoop;
            DWORD SampleDivisor = (SampleDataSize * *pBitsPerSample) / NewDataSize;
            for (INT SL = 0; SL < SampleLoopsNum; SL++)
            {
                pTempSampleLoop->dwStart = pTempSampleLoop->dwStart * OldBitsPerSample / SampleDivisor;
                pTempSampleLoop->dwEnd = pTempSampleLoop->dwEnd * OldBitsPerSample / SampleDivisor;
                pTempSampleLoop++;
            }
        }
        BYTE *NewTail = SampleDataEnd - SizeDiff;
        for (INT i = 0; i < WaveDataEnd - SampleDataEnd; i++)
            NewTail[i] = SampleDataEnd[i];
        // Remove the excess. The shipped editor's copy keeps the slot of the second local as well.
        {
            INT OldSize = WavData.Num();
            INT NewSize;    // NOTE: original declares this and never uses it
            WavData.Remove(OldSize - SizeDiff, SizeDiff);
        }
    }
    return 1;
}

void FWaveModInfo::HalveReduce16to8()
{
    DWORD SampleWords = SampleDataSize >> 1;
    INT OrigValue, NewValue;
    INT ErrorDiff = 0;
    DWORD SampleBytes = SampleWords >> 1;
    INT NextSample0 = (INT)((SWORD *)SampleDataStart)[0];
    INT NextSample1, NextSample2;
    BYTE *SampleData = SampleDataStart;
    for (DWORD T = 0; T < SampleBytes; T++)
    {
        NextSample1 = (INT)((SWORD *)SampleData)[T * 2];
        NextSample2 = (INT)((SWORD *)SampleData)[T * 2 + 1];
        INT Combined = NextSample0 + 2 * 65536 + NextSample1 + NextSample1 + NextSample2;
        NextSample0 = NextSample2;
        OrigValue = ErrorDiff + Combined;
        NewValue = (OrigValue + 512) & 0xfffffc00;
        if (NewValue > 0x3fc00)
            NewValue = 0x3fc00;
        INT NewByte = NewValue >> 10;
        SampleData[T] = (BYTE)NewByte;
        ErrorDiff = OrigValue - NewValue;
    }
    NewDataSize = SampleBytes;
    *pBitsPerSample = 8;
    *pSamplesPerSec = *pSamplesPerSec >> 1;
    NoiseGate = 1;
}

void FWaveModInfo::Reduce16to8()
{
    DWORD NumSamples = SampleDataSize >> 1;
    INT OrigValue, NewValue;
    INT ErrorDiff = 0;
    SWORD *SampleData = (SWORD *)SampleDataStart;
    for (DWORD T = 0; T < NumSamples; T++)
    {
        OrigValue = ErrorDiff + SampleData[T] + 32768;
        NewValue = (OrigValue + 127) & 0xffffff00;
        if (NewValue > 0xff00)
            NewValue = 0xff00;
        INT NewByte = NewValue >> 8;
        ((BYTE *)SampleData)[T] = (BYTE)NewByte;
        ErrorDiff = OrigValue - NewValue;
    }
    NewDataSize = NumSamples;
    *pBitsPerSample = 8;
    NoiseGate = 1;
}

// FWaveModInfo::HalveRate: keeps every second sample, each blended with its neighbours. The
// rounding error of one sample goes into the next. The names of the locals decide their places
// in the frame.
void FWaveModInfo::HalveRate()
{
    if (*pBitsPerSample == 16) {
        INT Sum;
        DWORD k;
        INT Carry;
        INT Next;
        DWORD Pairs;
        DWORD NumWords;
        INT Value;
        INT Out;
        INT Last;
        SWORD *SrcPtr;
        INT Mid;
        NumWords = SampleDataSize >> 1;
        Carry = 0;
        Pairs = NumWords >> 1;
        Last = *(SWORD *)SampleDataStart;
        SrcPtr = (SWORD *)SampleDataStart;
        for (k = 0; k < Pairs; k++) {
            Mid = SrcPtr[k * 2];
            Next = SrcPtr[k * 2 + 1];
            Sum = Last + 0x20000 + Mid + Mid + Next;
            Last = Next;
            Value = Carry + Sum;
            Out = (Value + 2) & 0x3fffc;
            if (Out > 0x3fffc)
                Out = 0x3fffc;
            SrcPtr[k] = (SWORD)((Out >> 2) - 0x8000);
            Carry = Value - Out;
        }
        NewDataSize = Pairs * 2;
        *pSamplesPerSec = *pSamplesPerSec >> 1;
    } else if (*pBitsPerSample == 8) {
        INT Sum;
        DWORD k;
        INT Carry;
        INT Next;
        INT Value;
        INT Out;
        INT Last;
        DWORD NumOut;
        BYTE *SrcPtr;
        INT Mid;
        Carry = 0;
        NumOut = SampleDataSize >> 1;
        SrcPtr = (BYTE *)SampleDataStart;
        Last = *SrcPtr;
        for (k = 0; k < NumOut; k++) {
            Mid = SrcPtr[k * 2];
            Next = SrcPtr[k * 2 + 1];
            Sum = Last + Mid + Mid + Next;
            Last = Next;
            Value = Carry + Sum;
            Out = (Value + 2) & 0x3fc;
            if (Out > 0x3fc)
                Out = 0x3fc;
            SrcPtr[k] = (BYTE)(Out >> 2);
            Carry = Value - Out;
        }
        NewDataSize = NumOut;
        *pSamplesPerSec = *pSamplesPerSec >> 1;
    }
}

#pragma optimize("", on)

// Scaffolding for the link, not part of the unit.
void Driver_WaveInfo(FWaveModInfo *W, TArray<BYTE> *A)
{
    W->ReadWaveInfo(*A);
    W->UpdateWave(*A);
    W->HalveReduce16to8();
    W->Reduce16to8();
    W->HalveRate();
}
