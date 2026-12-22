// versus_sbase_frag_touch.cpp -- what a fragmentation grenade does when it touches an actor
#include "versus_sbase_defense_layout.h"

// SBase.SProjFrag; only the function here is named.
class ASProjFrag : public ASProjGrenade {
public:
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
};

// 0x1b4fe0: ASProjFrag::ProcessTouch: the grenade's own rebound is passed over.
void ASProjFrag::ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal)
{
    AProjectile::ProcessTouch(Other, HitLocation, HitNormal);
}
