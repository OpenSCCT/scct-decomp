// versus_state_record_60660.cpp -- constructor of an unidentified Direct3D driver state record
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"
#include "versus_state_record_60660.h"

// UnnamedStateRecord_60660::UnnamedStateRecord_60660 (retail RVA 0x60660)
// Sets every member in the body. The four byte blocks are cleared through the inline
// appMemzero, whose assembly keeps `this` in memory for the whole function.
UnnamedStateRecord_60660::UnnamedStateRecord_60660()
{
    unk_8 = 0;
    unk_c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = 8;
    unk_20 = 1;
    unk_24 = 1;
    unk_28 = 1;
    unk_2c = 0;
    unk_30 = -1;
    unk_34 = -1;
    unk_38 = GIdentityMatrix;
    unk_78 = GIdentityMatrix;
    unk_b8 = GIdentityMatrix;
    unk_f8 = 0;
    appMemzero(unk_fc, sizeof(unk_fc));
    appMemzero(unk_13c, sizeof(unk_13c));
    unk_17c = 0;
    unk_180 = 0;
    unk_184 = 0;
    unk_188 = 1;
    unk_18c = 1;
    unk_190 = 0;
    unk_194 = 1;
    unk_198 = 0;
    unk_19c = 0;
    unk_1a0 = 0;
    unk_1b4 = FColor(0, 0, 0, 0);
    appMemzero(unk_1b8, sizeof(unk_1b8));
    appMemzero(unk_4f8, sizeof(unk_4f8));
    unk_518 = 0;
    unk_51c = 0;
    unk_520 = 0;
    unk_524 = FColor(0, 0, 0, 0);
    unk_530 = 1.0f;
    appMemzero(unk_534, sizeof(unk_534));
    unk_554 = 0;
    unk_558 = 0;
}
