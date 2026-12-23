// pawn_unk_1d67a0.cpp -- the pawn counter hand-over at RVA 0x1d67a0

#include "../../build.h"
#include "../../../unreal_types.h"

// The object the pawn points to at +0x1a0; only the value at +0x3b0 is read here.
struct UnkType_1a0 {
    BYTE unk_0[0x3b0];
    INT  unk_3b0;
};

class AController {
public:
    BYTE unk_0[0x2dd];
    BYTE unk_2dd;
};

class ASBasePawn {
public:
    BYTE         unk_0[0x1a0];
    UnkType_1a0 *unk_1a0;
    BYTE         unk_1a4[0x1e8];
    AController *Controller;
    BYTE         unk_390[0x3ac];
    INT          unk_73c;
    INT          unk_740;
    INT          unk_744;
    INT          unk_748;
    BYTE         unk_74c[0x4];
    INT          unk_750;

    void sub_1d67a0();
};

// ASBasePawn::sub_1d67a0
void ASBasePawn::sub_1d67a0()
{
    if (unk_73c > 0) {
        unk_750 = unk_1a0->unk_3b0;
        if (Controller && Controller->unk_2dd != 3) {
            unk_744 = unk_740;
        } else {
            unk_744 = unk_73c;
        }
    }
    unk_748 = unk_740;
    unk_73c = 0;
}

// Scaffolding for LTCG links, not part of the unit.
#pragma inline_depth(0)
void Driver_1d67a0(ASBasePawn *Pawn, INT Mode)
{
    if (Mode == 4) {
        Pawn->sub_1d67a0();
    }
}
#pragma inline_depth()
