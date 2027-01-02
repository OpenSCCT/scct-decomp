// main_gun_firing.cpp -- AEMainGun: where a shot goes, and the shot of the attachment
// The names are those of the virtual functions of AEWeapon that these methods replace.

#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "main_gun.h"
#include "echelon_volume.h"
#include "scope_attachment.h"

// AEMainGun::GetFireEnd (0x2f63e0) -- the end of the barrel. The attachment gives it if it knows it.
FVector AEMainGun::GetFireEnd()
{
    FVector FireEnd = GDefaultVector;
    if (ActiveAttach && ActiveAttach->GetFireEnd(FireEnd))
        return FireEnd;
    return AEWeapon::GetFireEnd();
}

// AEMainGun::AltFireWeapon (0x2f6460) -- fires the attachment.
void AEMainGun::AltFireWeapon()
{
    AEWeapon::AltFireWeapon();
    if (ActiveAttach)
        ActiveAttach->AltFire();
}

// AEMainGun::GetFireDirection (0x2f6ca0) -- the direction of a shot, which the scope may set.
FVector AEMainGun::GetFireDirection(const FVector &shotDir)
{
    AEScopeAttachment *ScopeAttach = eventGetScope();
    FRotator ViewRot(0, 0, 0);
    switch (ScopeAttach->GetViewDir(ViewRot)) {
    case eUseViewDir_AsIs:
        return ViewRot.Vector();
    case eUseViewDir_AddAccuracy:
        return AEWeapon::GetFireDirection(ViewRot.Vector());
    default:
        return AEWeapon::GetFireDirection(shotDir);
    }
}

// AEMainGun::AltFireRecoil (0x2f6d50) -- the recoil of a shot of the attachment. A shot inside an explosive volume sets
// that volume off.
void AEMainGun::AltFireRecoil()
{
    AEPlayerController *EPC = (AEPlayerController *)Controller;
    if (EPC) {
        if (EPC->Pawn && EPC->Pawn->PhysicsVolume && EPC->Pawn->PhysicsVolume->IsA(AEVolume::StaticClass())) {
            AEVolume *Volume = (AEVolume *)EPC->Pawn->PhysicsVolume;
            Volume->EVolCheckExplosive(Location);
        }
        if (EPC->bInGunTransition)
            return;
    }

    AEScopeAttachment *ScopeAttach = eventGetScope();
    if (ScopeAttach && ScopeAttach->bScopeMode)
        ScopeAttach->eventRecoil(2.0f);
    else if (EPC)
        EPC->eventNotifyAltFiring();
}
