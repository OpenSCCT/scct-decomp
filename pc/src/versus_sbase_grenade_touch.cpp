// versus_sbase_grenade_touch.cpp -- what a grenade does to the actor it flies into
#include "versus_sbase_items_helpers.h"

// ASProjGrenade with its own ProcessTouch, which the shared layout does not declare. Name invented.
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
