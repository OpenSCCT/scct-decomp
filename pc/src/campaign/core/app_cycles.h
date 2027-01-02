// app_cycles.h -- the processor clock, expanded inside its callers
//
// An assembly helper of the original: the same seven bytes (xor eax, eax; rdtsc; xor edx, edx) stand alone as a function
// at 0xb55e0 and expanded at many unrelated places (0x178460, 0x39cb10, 0x39def0, 0x39fb70). The compiler has no
// intrinsic for rdtsc and would not clear EDX behind it. Versus has the same helper (versus/core/app_cycles.h).
#ifndef CAMPAIGN_CORE_APP_CYCLES_H
#define CAMPAIGN_CORE_APP_CYCLES_H

#include "../../unreal_types.h"

#pragma warning(disable : 4035)    // no return value: the assembly leaves it in EAX

// appCycles: the low word of the clock. The name is from Versus.
inline DWORD appCycles()
{
    __asm {
        xor eax, eax
        rdtsc
        xor edx, edx
    }
}

#endif // CAMPAIGN_CORE_APP_CYCLES_H
