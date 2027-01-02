// main_gun_step_switch.cpp -- AEMainGun: the steps in which the player's hands change the scope or the grip
// The name is that of the script native.

#include "../../actor/pawns.h"
#include "../../script/script_params.h"
#include "main_gun.h"
#include "weapon_attachment.h"

// AEMainGun::execStepSwitch (0x2f74c0) -- script native 1062. Step 1 puts the part into the hand, 2 hides it and gives
// it the look of the other attachment, 3 shows it again, 4 puts it back on the gun.
void AEMainGun::execStepSwitch(FFrame &Stack, void *const Result)
{
    P_GET_INT(Step);
    P_FINISH;

    AEWeaponAttachment *Part = SwitchingPart == WPART_Scope ? Scope : SwitchingPart == WPART_Grip ? Grip : 0;
    static FName ScopeTag(L"tagF2000Scope", FNAME_Intrinsic);
    static FName GripTag(L"tagF2000Grip", FNAME_Intrinsic);
    switch (Step) {
    case 1: {
        FName Tag = SwitchingPart == WPART_Scope ? ScopeTag : SwitchingPart == WPART_Grip ? GripTag : NAME_None;
        Controller->Pawn->AttachToBone(Part, Tag, -1, 0, NAME_None, NAME_None, NAME_None, GDefaultVector,
            FRotator(0, 0, 0));
        Part->SetRelativeLocation(GDefaultVector);
        Part->SetRelativeRotation(FRotator(0, 0, 0));
        break;
    }
    case 2: {
        Part->bHidden = 1;
        FsModeInfo &Info = ModeInfos(SecondaryMode);
        Part->SetStaticMesh(SwitchingPart == WPART_Scope ? Info.ScopeMesh
                            : SwitchingPart == WPART_Grip ? Info.GripMesh : 0);
        break;
    }
    case 3:
        Part->bHidden = 0;
        break;
    case 4:
        Controller->Pawn->DetachFromBone(Part);
        eventResetAttachment(Part, Part->AttachOffset);
        break;
    }
}
