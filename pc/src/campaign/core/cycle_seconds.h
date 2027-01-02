// cycle_seconds.h -- the processor clock in seconds, expanded inside its callers
//
// An assembly helper of the original: the same instructions (xor eax, eax; xor edx, edx; rdtsc; two stores) stand
// alone as a function at 0x1340 and expanded at 0x175560. The compiler has no intrinsic for rdtsc. Versus has the same
// helper (appSeconds in versus/core/platform_windows.cpp) with a test of another clock in front of it.
#ifndef CAMPAIGN_CORE_CYCLE_SECONDS_H
#define CAMPAIGN_CORE_CYCLE_SECONDS_H

#include "machine_info.h"

// appCycleSeconds: the clock in seconds since the processor started. The name is invented.
inline DOUBLE appCycleSeconds()
{
    DWORD LowWord, HighWord;
    __asm {
        xor eax, eax
        xor edx, edx
        rdtsc
        mov LowWord, eax
        mov HighWord, edx
    }
    return ((DOUBLE)LowWord + (DOUBLE)HighWord * 4294967296.0) * GSecondsPerCycle;
}

#endif // CAMPAIGN_CORE_CYCLE_SECONDS_H
