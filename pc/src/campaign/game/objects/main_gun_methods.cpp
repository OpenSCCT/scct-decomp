// main_gun_methods.cpp -- AEMainGun: the rifle and its attachments
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "main_gun.h"
#include "weapon_attachment.h"
#include "scope_attachment.h"
#include "foregrip_attach.h"

// AEMainGun::execSwitchPart: script native. Changes a part of the weapon.
void AEMainGun::execSwitchPart(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Part);
    P_FINISH;

    *(UBOOL *)Result = SwitchPart((eSwitchAttachPart)Part);
}

// AEMainGun::execSwitchAttachment: script native. Exchanges the attachment in use for the second
// one.
void AEMainGun::execSwitchAttachment(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (ActiveAttach && SecondaryAttach) {
        AEWeaponAttachment *Attach = ActiveAttach;
        ActiveAttach = SecondaryAttach;
        SecondaryAttach = Attach;
        SwitchAttachment();
    }
}
