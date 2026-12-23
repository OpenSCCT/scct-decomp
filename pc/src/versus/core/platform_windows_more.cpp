// platform_windows_more.cpp -- CeilLog2_12050
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/fast_math_tables.h"

// Number of bits needed to hold values below N (ceil(log2 N)), via a 256-entry log table.

BYTE __fastcall CeilLog2_12050(DWORD Unused, DWORD N)
{
    N--;
    if (N == (DWORD)-1)
        return 0;
    if (N <= 0x10000)
    {
        BYTE Shift = (N > 0x100) ? 8 : 0;
        return GCeilLogTable[N >> Shift] + Shift;
    }
    BYTE Shift = (N > 0x1000000) ? 24 : 16;
    return GCeilLogTable[N >> Shift] + Shift;
}
