// versus_unnamed_pool_20a7e0.cpp -- construction of a pool of twenty linked records
#include "versus_build.h"
#include "versus_unnamed_pool_20a7e0.h"

// FUnnamedPool_20a7e0::FUnnamedPool_20a7e0
// Numbers the records, links them into a ring and clears the pool's counters.
FUnnamedPool_20a7e0::FUnnamedPool_20a7e0()
{
    for (INT i = 0; i < 20; i++) {
        unk_18[i].unk_148 = i;
        unk_18[i].unk_0 = 0;
        unk_18[i].unk_4 = &unk_18[i + 1];
        memset(unk_18[i].unk_8, 0, sizeof(unk_18[i].unk_8));
    }
    unk_18[i - 1].unk_4 = &unk_18[0];
    unk_1a08 = &unk_18[0];
    unk_1a0c = &unk_18[0];
    unk_10 = 0;
    unk_4 = 0;
    unk_c = 0;
    unk_1a10 = 0;
    unk_14 = 0;
    unk_1a14 = 0;
    unk_1a18 = 0;
    unk_1a1c = 0;
    unk_1a20 = 0;
    unk_1a24 = 0;
    unk_1a28 = 0;
}
