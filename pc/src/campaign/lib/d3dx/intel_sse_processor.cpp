// intel_sse_processor.cpp -- D3DX 9: asks the processor for SSE and SSE2

#include "../../core/windows_types.h"

enum {
    CPUID_FEATURE_SSE = 0x2000000,
    CPUID_FEATURE_SSE2 = 0x4000000,
    PROCESSOR_HAS_SSE = 4,
    PROCESSOR_HAS_SSE2 = 8
};

/* FAKEMATCH: the original reached this code generation in a way that is not known. Its variables
   all live in memory and an unused array survives, so it was compiled without global
   optimization, unlike the functions around it. */
#pragma optimize("g", off)

/* IsIntelSSEProcessor: returns the SSE bits of the processor. The name is that of the same D3DX function in
   Versus. It reads the vendor string but never
   compares it with "GenuineIntel".
   Without global optimization the frame slots follow the names of the variables, so these names
   were chosen from a list until the slots agreed. They are invented. */
DWORD IsIntelSSEProcessor()
{
    DWORD cpu = 0;
    char intelId[] = "GenuineIntel";    // NOTE: original fills this and never compares it
    DWORD ident[3];
    DWORD dwEax;
    DWORD edxValue;

    try {
        __asm {
            xor eax, eax
            cpuid
            mov dwEax, eax
            mov ident, ebx
            mov ident + 4, edx
            mov ident + 8, ecx
        }
    } catch (...) {
        return cpu;
    }

    if (!dwEax)
        return cpu;

    __asm {
        mov eax, 1
        cpuid
        mov dwEax, eax
        mov edxValue, edx
    }

    if (edxValue & CPUID_FEATURE_SSE)
        cpu |= PROCESSOR_HAS_SSE;
    if (edxValue & CPUID_FEATURE_SSE2)
        cpu |= PROCESSOR_HAS_SSE2;
    return cpu;
}
#pragma optimize("g", on)
