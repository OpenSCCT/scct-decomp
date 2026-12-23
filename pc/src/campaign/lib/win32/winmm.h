// winmm.h -- imports by DLL, with the handle types they take.
#ifndef CAMPAIGN_LIB_WIN32_WINMM_H
#define CAMPAIGN_LIB_WIN32_WINMM_H

// A function imported from WINMM.dll. The retail import table names it timeBeginPeriod.

extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int Period);

// A function imported from WINMM.dll. The retail import table names it timeGetDevCaps.

struct timecaps_tag
{
    unsigned int wPeriodMin;
    unsigned int wPeriodMax;
};

typedef struct timecaps_tag TIMECAPS;

extern "C" __declspec(dllimport)
unsigned int __stdcall timeGetDevCaps(TIMECAPS* Caps, unsigned int Size);

// A function imported from WINMM.dll. The retail import table names it timeGetTime.

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#endif
