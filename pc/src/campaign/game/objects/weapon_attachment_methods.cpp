// weapon_attachment_methods.cpp -- AEWeaponAttachment and AEScopeAttachment: parts that fit on a weapon
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "scope_attachment.h"
#include "weapon_attachment.h"

// AEWeaponAttachment::execStepReload: script native. Goes one step on in the reloading of the
// attachment.
void AEWeaponAttachment::execStepReload(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(eStep);
    P_FINISH;

    StepReload((eReloadStep)eStep);
}

// AEScopeAttachment::execGetViewDir: script native. The direction of the view through the scope
// and how to use it.
void AEScopeAttachment::execGetViewDir(FFrame &Stack, void *const Result)
{
    P_GET_ROTATOR_REF(ViewRot);
    P_FINISH;

    *(BYTE *)Result = GetViewDir(*ViewRot);
}
