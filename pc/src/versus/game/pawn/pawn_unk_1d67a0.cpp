// pawn_unk_1d67a0.cpp -- the pawn counter hand-over at RVA 0x1d67a0

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../actor/controller.h"
#include "spawns.h"
#include "../../actor/info.h"

// The object the pawn points to at +0x1a0; only the value at +0x3b0 is read here.
struct UnkType_1a0 {
    BYTE unk_0[0x3b0];
    INT  unk_3b0;
};

// ASBasePawn::sub_1d67a0
void ASBasePawn::ActionsWereSent()
{
    if (iNbAction > 0) {
        fRepTimeOfLastActionChange = Level->TimeSeconds;
        if (Controller && Controller->RemoteRole != 3) {
            iNbActionForDistantClient = iNbActionInTable;
        } else {
            iNbActionForDistantClient = iNbAction;
        }
    }
    iNbActionsSent = iNbActionInTable;
    iNbAction = 0;
}

// Scaffolding for LTCG links, not part of the unit.
#pragma inline_depth(0)
void Driver_1d67a0(ASBasePawn *Pawn, INT Mode)
{
    if (Mode == 4) {
        Pawn->ActionsWereSent();
    }
}
#pragma inline_depth()
