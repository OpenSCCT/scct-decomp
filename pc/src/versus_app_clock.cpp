// versus_app_clock.cpp -- the processor clock, as cycles and as seconds
#include "versus_build.h"
#include "unreal_types.h"

struct LARGE_INTEGER {
    DWORD LowPart;
    INT HighPart;
};

extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);

extern UBOOL GTimestamp;        // non-zero when the performance counter stands in for rdtsc
extern DOUBLE GSecondsPerCycle;

#pragma warning(disable : 4035)

// appCycles: the low word of the clock.
DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

// appSeconds: the clock in seconds. The rdtsc branch adds a constant so that a caller which keeps
// the result in a FLOAT shows its lack of precision at once.
DOUBLE appSeconds()
{
    if (GTimestamp) {
        __int64 Cycles;
        QueryPerformanceCounter((LARGE_INTEGER *)&Cycles);
        return Cycles * GSecondsPerCycle;
    }
    DWORD LowWord, HighWord;
    __asm {
        rdtsc
        mov LowWord, eax
        mov HighWord, edx
    }
    return ((DOUBLE)LowWord + (DOUBLE)HighWord * 4294967296.0) * GSecondsPerCycle + 16777216.0;
}
