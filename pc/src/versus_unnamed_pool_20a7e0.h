// versus_unnamed_pool_20a7e0.h -- a pool of twenty linked records in the Versus audio code
#ifndef VERSUS_UNNAMED_POOL_20A7E0_H
#define VERSUS_UNNAMED_POOL_20A7E0_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" void *memset(void *Dest, int Value, unsigned int Count);

// One record of the pool: 0x14c bytes. The names are placeholders; what it holds is not
// recovered.
struct FUnnamedRecord_20a7e0 {
    INT                    unk_0;
    FUnnamedRecord_20a7e0 *unk_4;       // the next record of the ring the constructor builds
    INT                    unk_8[0x28];
    BYTE                   unk_a8[0xa0];
    _WORD                  unk_148;     // the record's own index
};

// The pool: 0x1a2c bytes or more. The names are placeholders.
class FUnnamedPool_20a7e0 {
public:
    FUnnamedPool_20a7e0();

    BYTE                   unk_0[0x4];
    INT                    unk_4;
    BYTE                   unk_8[0x4];
    INT                    unk_c;
    INT                    unk_10;
    INT                    unk_14;
    FUnnamedRecord_20a7e0  unk_18[20];
    FUnnamedRecord_20a7e0 *unk_1a08;
    FUnnamedRecord_20a7e0 *unk_1a0c;
    INT                    unk_1a10;
    INT                    unk_1a14;
    INT                    unk_1a18;
    INT                    unk_1a1c;
    INT                    unk_1a20;
    INT                    unk_1a24;
    INT                    unk_1a28;
};

#endif
