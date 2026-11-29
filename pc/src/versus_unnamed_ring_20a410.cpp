// versus_unnamed_ring_20a410.cpp -- filling a 0x780-byte ring buffer from its source
#include "versus_build.h"
#include "versus_unnamed_ring_20a410.h"

// FUnnamedRing_20a410::Fill
// Asks the source for as many bytes as fit before the read position or the end of the storage,
// then advances the write position, wrapping at the end.
void FUnnamedRing_20a410::Fill()
{
    BYTE *End = unk_4 + sizeof(unk_4);
    DWORD Count;

    if (unk_78c == sizeof(unk_4))
        return;
    if (unk_788 >= unk_784)
        Count = End - unk_788;
    else
        Count = unk_784 - unk_788;
    if (unk_8d4->unk_20a180(unk_788, &Count)) {
        UnnamedDebugHook_2087a0(0);
        return;
    }
    if (Count == 0)
        return;
    unk_788 += Count;
    unk_78c += Count;
    if (unk_788 == End)
        unk_788 = unk_4;
}
