// main_gun_attachments.cpp -- AEMainGun: what is attached to the gun
// The names come from the script natives and from the list of methods. HasOtherAttach is invented.

#include "../../level/level.h"
#include "../../object/checked_cast.h"
#include "main_gun.h"
#include "foregrip_attach.h"
#include "launcher_attach.h"
#include "reflex_sight_attach.h"
#include "shotgun_attach.h"
#include "sniper_attach.h"

// VIEW: part of AEMainGun, to be joined with main_gun.h
class AAttachingGun : public AEMainGun {
public:
    UBOOL HasOtherAttach();         // 0x2f6730
};

// AEMainGun::DestroyAttachment (0x2f6480) -- takes the chosen attachments off the gun and destroys them.
void AEMainGun::DestroyAttachment(UBOOL bForegrip, UBOOL bLauncher, UBOOL bSniper, UBOOL bShotgun)
{
    if (bForegrip && ForeGrip)
        XLevel->DestroyActor(ForeGrip);
    ForeGrip = 0;
    if (bLauncher && Launcher)
        XLevel->DestroyActor(Launcher);
    Launcher = 0;
    if (bSniper && Sniper)
        XLevel->DestroyActor(Sniper);
    Sniper = 0;
    if (bShotgun && ShotGun)
        XLevel->DestroyActor(ShotGun);
    ShotGun = 0;
    ActiveAttach = 0;
    SecondaryAttach = 0;
}

// AAttachingGun::HasOtherAttach (0x2f6730) -- whether two different attachments are on the gun.
UBOOL AAttachingGun::HasOtherAttach()
{
    if (ActiveAttach && SecondaryAttach && ActiveAttach != SecondaryAttach)
        return 1;
    return 0;
}

// AEMainGun::PostScriptDestroyed (0x2f6bb0) -- destroys all parts together with the gun.
void AEMainGun::PostScriptDestroyed()
{
    AEWeapon::PostScriptDestroyed();
    if (Scope)
        XLevel->DestroyActor(Scope);
    if (Grip)
        XLevel->DestroyActor(Grip);
    if (Stock)
        XLevel->DestroyActor(Stock);
    if (DefaultScope)
        XLevel->DestroyActor(DefaultScope);
    if (ForeGrip)
        XLevel->DestroyActor(ForeGrip);
    ForeGrip = 0;
    if (Launcher)
        XLevel->DestroyActor(Launcher);
    Launcher = 0;
    if (Sniper)
        XLevel->DestroyActor(Sniper);
    Sniper = 0;
    if (ShotGun)
        XLevel->DestroyActor(ShotGun);
    ShotGun = 0;
    ActiveAttach = 0;
    SecondaryAttach = 0;
}

// AEMainGun::SwitchPart (0x2f6f40) -- notes the part that has to be changed for the other attachment. Tells whether it
// looks different.
UBOOL AEMainGun::SwitchPart(eSwitchAttachPart part)
{
    UBOOL bSwitch = 0;
    FsModeInfo &Active = ModeInfos(ActiveMode);
    FsModeInfo &Secondary = ModeInfos(SecondaryMode);
    switch (part) {
    case WPART_Scope:
        bSwitch = Secondary.ScopeMesh != Active.ScopeMesh;
        break;
    case WPART_Grip:
        bSwitch = Secondary.GripMesh != Active.GripMesh;
        break;
    }
    if (bSwitch)
        SwitchingPart = part;
    return bSwitch;
}

// AEMainGun::GiveAttach (0x2f7360) -- creates an attachment of a class and puts it into the free place.
AEWeaponAttachment *AEMainGun::GiveAttach(UClass *c)
{
    if (ActiveAttach && SecondaryAttach)
        return 0;

    AEWeaponAttachment *Attach = Cast<AEWeaponAttachment>(
        XLevel->SpawnActor(c, NAME_None, Location, Rotation, 0, 0, 0, this));
    Attach->bCheckSum = 0;
    Attach->SetStaticMesh(0);
    if (!ActiveAttach)
        ActiveAttach = Attach;
    else if (!SecondaryAttach)
        SecondaryAttach = Attach;
    return Attach;
}
