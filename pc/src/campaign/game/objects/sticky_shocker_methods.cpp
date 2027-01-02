// sticky_shocker_methods.cpp -- AEStickyShocker: a round that gives an electric shock
#include "../../object/class.h"
#include "../../level/level.h"
#include "../../actor/controllers.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_volume.h"
#include "sticky_shocker.h"

// AEStickyShocker::AmmoContact: overrides the virtual function in slot 180. The shock takes half
// the health or half the hit points of what it hits.
UBOOL AEStickyShocker::AmmoContact(const FVector &hitDirection, const FVector &hitNormal,
    UBOOL bInvalidShot,
    AActor *hit)
{
    AESecondaryAmmo::AmmoContact(hitDirection, hitNormal, bInvalidShot, hit);
    if (PhysicsVolume && PhysicsVolume->IsA(AEVolume::StaticClass()))
        ((AEVolume *)PhysicsVolume)->EVolCheckExplosive(Location);
    INT Damage = 0;
    if (hit->bIsPawn)
        Damage = ((AEPawn *)hit)->Health * 0.5f;
    else if (hit->bIsGamePlayObject)
        Damage = ((AEGameplayObject *)hit)->HitPoints * 0.5f;
    if (Damage)
        PlayActorSound(ElectrocuteSound, 0, 0, 0, 0, 0);
    hit->eventTakeDamage(Damage, Controller->Pawn, Location, hitNormal, hitDirection * 50.0f,
        DM_Electrocution, 1);
    XLevel->DestroyActor(this);
    return 1;
}
