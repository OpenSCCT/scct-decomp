// versus_sbase_grenade_touch.cpp -- what a grenade does to the actor it flies into
#include "versus_sbase_items_helpers.h"

// FAKEMATCH: this is ASProjGrenade itself, whose ProcessTouch (0x1c1cb0) the shared layout does not
// declare. The game has no such class.
class ASTouchingGrenade : public ASProjGrenade {
public:
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
};

// ASProjGrenade::ProcessTouch: a pawn stops the grenade, which explodes where it is. A client
// removes its copy.
void ASTouchingGrenade::ProcessTouch(AActor *Other, const FVector &HitLocation,
                                     const FVector &HitNormal)
{
    if (Owner && Owner != Other) {
        bAlreadyRebounded = 1;
        if (IsKindOf(Other, APawn::StaticClass())) {
            if (Role == ROLE_Authority) {
                bBounce = 0;
                setPhysics(PHYS_None, 0, GMath_UnitZ);
                Explode(Location, GMath_Zero);
            } else {
                GetLevel()->DestroyActor(this, 0);
            }
        } else {
            AProjectile::ProcessTouch(Other, HitLocation, HitNormal);
        }
    }
}
