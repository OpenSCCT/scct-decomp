// sniper_attach_shot.cpp -- AESniperAttach::AltFire
// The name is that of the virtual function of AEWeaponAttachment.

#include "../../actor/controllers.h"
#include "sniper_attach.h"
#include "weapon.h"

// AESniperAttach::AltFire (0x2fbc30) -- one shot of the sniper rifle under the gun. Only through the scope does it go
// where the player aims.
void AESniperAttach::AltFire()
{
    if (!AmmoPool.ClipAmmo || !bScopeMode)
        return;
    AmmoPool.ClipAmmo--;
    AmmoPool.TotalAmmo--;
    FVector Start = Weapon->GetFireStart();
    FVector Way = Weapon->GetFireEnd() - Start;
    Way.Normalize();
    if (!bScopeMode)
        Way = GetVectorFrom(Way.Rotation(), 45);
    FVector End = Start + 2.0f * Weapon->ShootingRange * Weapon->GetFireDirection(Way);
    Weapon->TraceOneShot(Weapon->Controller->Pawn, End, Start, Weapon->BulletInfos(AmmoPool.BulletType), 0);
    eventFireEffect();
    if (Weapon)
        Weapon->AltFireRecoil();
}
