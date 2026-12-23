// state_record_60660.h -- an unidentified 0x55c-byte state record of the Direct3D driver
#ifndef VERSUS_D3D_STATE_RECORD_60660_H
#define VERSUS_D3D_STATE_RECORD_60660_H

#include "../../unreal_math.h"
#include "../math/matrix_types.h"

// The class is not identified: no registration, string or export names it. Its constructor
// sits between UD3DRenderDevice's deleting destructor and the driver's state machine. The
// members are named by offset; only their widths and initial values are known.
struct UnnamedStateRecord_60660 {
    INT unk_0;                  // not set by the constructor
    INT unk_4;                  // not set by the constructor
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
    INT unk_20;
    INT unk_24;
    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT unk_34;
    FMatrix unk_38;
    FMatrix unk_78;
    FMatrix unk_b8;
    INT unk_f8;
    BYTE unk_fc[0x40];
    BYTE unk_13c[0x40];
    INT unk_17c;
    INT unk_180;
    INT unk_184;
    INT unk_188;
    INT unk_18c;
    INT unk_190;
    INT unk_194;
    INT unk_198;
    INT unk_19c;
    INT unk_1a0;
    BYTE unk_1a4[0x10];         // not set by the constructor
    FColor unk_1b4;
    BYTE unk_1b8[0x340];
    BYTE unk_4f8[0x20];
    INT unk_518;
    INT unk_51c;
    INT unk_520;
    FColor unk_524;
    BYTE unk_528[8];            // not set by the constructor
    FLOAT unk_530;
    BYTE unk_534[0x20];
    INT unk_554;
    INT unk_558;

    UnnamedStateRecord_60660();
};

#endif // VERSUS_STATE_RECORD_60660_H
