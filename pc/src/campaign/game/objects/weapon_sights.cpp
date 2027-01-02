// weapon_sights.cpp -- the attachments of a weapon: how they aim and how they change its accuracy
// The names are those of the virtual functions of the script classes.

#include "foregrip_attach.h"
#include "reflex_sight_attach.h"
#include "scope_attachment.h"
#include "weapon.h"
#include "weapon_attachment.h"

// AEScopeAttachment::ToggleScope (0x2fb610) -- turns the view through the scope on or off.
void AEScopeAttachment::ToggleScope(UBOOL b)
{
    bScopeMode = b;
}

// AEReflexSightAttach::GetViewDir (0x2fb630) -- gives the direction of the sight while the player looks through it.
eUseViewDir AEReflexSightAttach::GetViewDir(FRotator &viewRot)
{
    if (bScopeMode)
        viewRot = ScopeNoisedRotation;
    if (bScopeMode)
        return eUseViewDir_AddAccuracy;
    return eUseViewDir_None;
}

// AEReflexSightAttach::AdjustAccuracy (0x2fb670) -- the accuracy of a weapon with this sight.
UBOOL AEReflexSightAttach::AdjustAccuracy(FLOAT &base, FLOAT &movementMod, FLOAT &returnMod)
{
    base = 0.1f;
    movementMod = 8.0f;
    returnMod = 20.0f;
    return 1;
}

// AEForegripAttach::AdjustAccuracy (0x2fb720) -- the grip steadies the weapon.
UBOOL AEForegripAttach::AdjustAccuracy(FLOAT &base, FLOAT &movementMod, FLOAT &returnMod)
{
    base *= 0.6f;
    movementMod *= 0.625f;
    returnMod *= 1.6f;
    return 1;
}

// AEWeaponAttachment::AltFire (0x2fba60) -- plays the effect of a shot and gives the recoil to the weapon.
void AEWeaponAttachment::AltFire()
{
    eventFireEffect();
    if (Weapon)
        Weapon->AltFireRecoil();
}

// AEScopeAttachment::GetFireEnd (0x2fbaa0) -- the end of a shot through the scope. Tells whether the scope is used.
UBOOL AEScopeAttachment::GetFireEnd(FVector &fireEnd)
{
    if (bScopeMode) {
        FLOAT Range = Weapon->ShootingRange;
        fireEnd = Weapon->GetFireStart() + ScopeNoisedRotation.Vector() * Range;
    }
    return bScopeMode;
}
