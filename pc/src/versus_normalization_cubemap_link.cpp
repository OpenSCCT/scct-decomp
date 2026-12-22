// versus_normalization_cubemap_link.cpp -- the logarithm that the cube map's faces call, linked in
// as context
//
// Never a unit of its own. The body follows the retail function at 0x12050. The name is invented.

#include "versus_build.h"
#include "unreal_types.h"

extern const BYTE LogTwoTable[];

__declspec(noinline) BYTE CeilLogTwo(DWORD Value)
{
    if (--Value == 0xffffffff) {
        return 0;
    }

    BYTE Shift;
    if (Value <= 0x10000) {
        Shift = Value > 0x100 ? 8 : 0;
    } else {
        Shift = Value > 0x1000000 ? 24 : 16;
    }
    return LogTwoTable[Value >> Shift] + Shift;
}
