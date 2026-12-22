// versus_light_map_page_archive_link.cpp -- appCeilLogTwo, linked in as context
#include "versus_build.h"
#include "unreal_types.h"

// FAKEMATCH: the original is appCeilLogTwo, 0x12050, which reads a table. This loop finds the same
// number and takes its argument in the same register.
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    INT Bits = 0;
    while (Bits < 32 && (DWORD)(1 << Bits) < Arg)
        Bits++;
    return Bits;
}
