// versus_unnamed_ring_20a410.h -- a 0x780-byte ring buffer in the Versus audio code
#ifndef VERSUS_UNNAMED_RING_20A410_H
#define VERSUS_UNNAMED_RING_20A410_H

#include "versus_build.h"
#include "unreal_types.h"

// The function at RVA 0x2087a0 has an empty body (unit versus-leaf-2087a0); this caller passes
// it one argument. The name is a placeholder.
void UnnamedDebugHook_2087a0(INT Unknown);

// The object the ring is filled from. The names are placeholders.
class FUnnamedSource_20a180 {
public:
    // Writes up to *Count bytes at Dest and stores the number written; returns 0 on success.
    INT unk_20a180(BYTE *Dest, DWORD *Count);
};

// The ring buffer and its owner's members around it. The class name is a placeholder, the
// members are named by offset and Fill is an invented name for what the function does.
class FUnnamedRing_20a410 {
public:
    void Fill();

    BYTE                   unk_0[0x4];
    BYTE                   unk_4[0x780];    // the ring's storage
    BYTE                  *unk_784;         // where reading continues
    BYTE                  *unk_788;         // where writing continues
    DWORD                  unk_78c;         // bytes held
    BYTE                   unk_790[0x8d4 - 0x790];
    FUnnamedSource_20a180 *unk_8d4;
};

#endif
