// Work item 0002: FArchive helpers (Unreal Engine 2 Core).
// Layout and vtable order follow UE2's FArchive: vtable[1] Serialize,
// vtable[10] Tell, vtable[11] TotalSize, ArIsLoading at +0x10.

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_archive.h"

enum { INDEX_NONE = -1 };

// RVA 0x4310: FArchive::SerializeBits
void FArchive::SerializeBits(void* V, INT LengthBits)
{
    Serialize(V, (LengthBits + 7) / 8);
    if (ArIsLoading)
        ((BYTE*)V)[LengthBits / 8] &= ((1 << (LengthBits & 7)) - 1);
}

// RVA 0x4390: FArchive::AtEnd
UBOOL FArchive::AtEnd()
{
    INT Pos = Tell();
    return Pos != INDEX_NONE && Pos >= TotalSize();
}

// RVA 0x43c0: FArchive::AtLimit, slot 13
UBOOL FArchive::AtLimit()
{
    INT Pos = Tell();
    return Pos != INDEX_NONE && Limit != INDEX_NONE && Pos >= Limit;
}
