/* waveformatex.h -- the format of wave data as Windows describes it */
#ifndef CAMPAIGN_LIB_DARE_WAVEFORMATEX_H
#define CAMPAIGN_LIB_DARE_WAVEFORMATEX_H

/* The Windows headers pack the wave format without holes. */
#pragma pack(push, 1)
typedef struct tWAVEFORMATEX {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
} WAVEFORMATEX;
#pragma pack(pop)

#endif
