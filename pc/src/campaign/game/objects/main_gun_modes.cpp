// main_gun_modes.cpp -- AEMainGun: changes between its two attachments
// The names come from the script natives and from the list of methods.

#include "../../level/level.h"
#include "../../object/class.h"
#include "main_gun.h"
#include "foregrip_attach.h"
#include "launcher_attach.h"
#include "scope_attachment.h"
#include "shotgun_attach.h"
#include "sniper_attach.h"

// AEMainGun::SetAccuracy (0x2f6e40) -- starts from the accuracy of the class and lets the scope and the attachment
// change it.
void AEMainGun::SetAccuracy()
{
    AEMainGun *Default = (AEMainGun *)GetClass()->Defaults.Data;
    AccuracyBase = Default->AccuracyBase;
    AccuracyMovementModifier = Default->AccuracyMovementModifier;
    AccuracyReturnModifier = Default->AccuracyReturnModifier;

    AEScopeAttachment *ScopeAttach = eventGetScope();
    if (ScopeAttach) {
        ScopeAttach->eventResetNoise();
        if (ScopeAttach->bScopeMode)
            ScopeAttach->AdjustAccuracy(AccuracyBase, AccuracyMovementModifier, AccuracyReturnModifier);
    }
    if (ActiveAttach) {
        ActiveAttach->AdjustAccuracy(AccuracyBase, AccuracyMovementModifier, AccuracyReturnModifier);
        ActiveAttach->eventAdjustScope(ScopeAttach);
    }
}

// AEMainGun::ApplyAttach (0x2f7260) -- gives the gun the look and the accuracy of its two attachments.
void AEMainGun::ApplyAttach()
{
    SetAccuracy();
    if (ActiveAttach) {
        if (ActiveAttach == ForeGrip)
            ActiveMode = MODE_Standard;
        else if (ActiveAttach == Launcher)
            ActiveMode = MODE_Launcher;
        else if (ActiveAttach == Sniper)
            ActiveMode = MODE_Sniper;
        else if (ActiveAttach == ShotGun)
            ActiveMode = MODE_Shotgun;
        Scope->SetStaticMesh(ModeInfos(ActiveMode).ScopeMesh);
        Grip->SetStaticMesh(ModeInfos(ActiveMode).GripMesh);
        Stock->SetRelativeLocation(Stock->AttachOffset);
    }
    if (SecondaryAttach) {
        if (SecondaryAttach == ForeGrip)
            SecondaryMode = MODE_Standard;
        else if (SecondaryAttach == Launcher)
            SecondaryMode = MODE_Launcher;
        else if (SecondaryAttach == Sniper)
            SecondaryMode = MODE_Sniper;
        else if (SecondaryAttach == ShotGun)
            SecondaryMode = MODE_Shotgun;
    }
}

// AEMainGun::SwitchAttachment (0x2f7430) -- makes the other attachment the active one.
void AEMainGun::SwitchAttachment()
{
    if (ActiveAttach && SecondaryAttach) {
        AEWeaponAttachment *Attach = ActiveAttach;
        ActiveAttach = SecondaryAttach;
        SecondaryAttach = Attach;
        ApplyAttach();
    }
}
