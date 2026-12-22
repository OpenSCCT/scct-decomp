// versus_sbase_gadget_natives.cpp -- energy of the sticky camera, touch of the phosphorus grenade
#include "versus_sbase_items_helpers.h"

// ComputeEnergyLevel: adds a refill each time the counter passes a whole number.
void ASCamNetwork::execComputeEnergyLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    FLOAT OldRefill = EnergyRefill;
    EnergyRefill += DeltaTime;
    if ((INT)EnergyRefill > (INT)OldRefill && EnergyLevelMax > EnergyLevel)
        EnergyLevel += EnergyRefillAmount;
}

// ASProjPhospho::ProcessTouch: explodes at once on a pawn, otherwise as any grenade does.
void ASProjPhospho::ProcessTouch(AActor *Other, const FVector &HitLocation,
                                 const FVector &HitNormal)
{
    if (!bAlreadyRebounded && Owner && Owner == Other)
        return;
    bAlreadyRebounded = 1;
    if (IsKindOf(Other, APawn::StaticClass())) {
        if (Role == ROLE_Authority) {
            bBounce = 0;
            setPhysics(PHYS_None, 0, GMath_UnitZ);
            Explode(Location, GMath_Zero);
        } else {
            XLevel->DestroyActor(this, 0);
        }
    } else {
        ASProjGrenade::ProcessTouch(Other, HitLocation, HitNormal);
    }
}
