// versus_light_map_samples_link.cpp -- what the samples of a light call, for their link
#include "versus_light_map_samples.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// 0x121770 (versus_vd6_item_0395.cpp)
__declspec(noinline) BYTE *NewOned(FMemStack &Mem, INT Count, INT Alignment)
{
    BYTE *Result = Mem.PushBytes(Count, Alignment);
    memset(Result, 0xff, Count);
    return Result;
}

extern const BYTE GCeilLogTable[256];       // name invented

// 0x12050 (versus_vd2_item_0072.cpp)
__declspec(noinline) BYTE CeilLog2(DWORD N)
{
    if (--N == (DWORD)-1)
        return 0;
    BYTE Shift = N <= 0x10000 ? (N > 0x100 ? 8 : 0) : (N > 0x1000000 ? 24 : 16);
    return GCeilLogTable[N >> Shift] + Shift;
}
