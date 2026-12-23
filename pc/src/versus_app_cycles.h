// versus_app_cycles.h -- the processor clock, expanded inside its callers
//
// One rdtsc instruction leaves the low word of the clock in EAX, where the function returns it. No
// compiler of the period has an intrinsic for it. appCycles is also a function of its own
// (versus_app_clock.cpp).
#ifndef VERSUS_APP_CYCLES_H
#define VERSUS_APP_CYCLES_H

#include "versus_timing.h"
#include "versus_windows_system_types.h"

extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);

#pragma warning(disable : 4035)    // no return value: the assembly leaves it in EAX

// appCycles: the low word of the clock.
inline DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

#endif
