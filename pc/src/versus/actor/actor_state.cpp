// w4_item_0035.cpp -- AActor::ProcessState (Versus RVA 0x129470)

#include "../build.h"
#include "../core/containers.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/field.h"
#include "net_role.h"
#include "../core/qword.h"
#include "actor.h"
#include "../script/frame.h"
#include "../object/state.h"

#define NULL 0

#pragma pack(push, 4)

enum EStateFlags {
    STATE_Simulated = 0x00000004
};

struct FGuid;
class UFunction;

#pragma pack(pop)

// AActor::ProcessState
void AActor::ProcessState(FLOAT DeltaSeconds)
{
    if (GetStateFrame()
        && GetStateFrame()->Code
        && (Role >= ROLE_Authority || (GetStateFrame()->StateNode->StateFlags & STATE_Simulated))
        && !IsPendingKill()) {
        UState *OldStateNode = GetStateFrame()->StateNode;
        if (GetStateFrame()->LatentAction != 0) {
            (this->*GNatives[GetStateFrame()->LatentAction])(
                *GetStateFrame(), (BYTE *)&DeltaSeconds);
        }

        BYTE Buffer[32];
        INT NumStates = 0;
        while (!bDeleteMe && GetStateFrame()->Code && GetStateFrame()->LatentAction == 0) {
            GetStateFrame()->Step(this, Buffer);
            if (GetStateFrame()->StateNode != OldStateNode) {
                OldStateNode = GetStateFrame()->StateNode;
                if (++NumStates > 4) {
                    break;
                }
            }
        }
    }
}
