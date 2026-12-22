// versus_sbase_shotgun_pellets_link.cpp -- what the shotgun's TraceFire calls, linked in
// as context. Never a unit of its own.
#include "versus_sbase_defense_layout.h"

class AControllerEvents : public UObject {
public:
    void eventPawnTakeDamage(INT Damage, APawn *InstigatedBy, FVector HitLocation, FVector Momentum,
                             BYTE DamageType, INT PillTag, INT PercentDamageRefillable);
};

struct AController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *InstigatedBy;
    FVector HitLocation;
    FVector Momentum;
    BYTE    DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

// The controllers' eventPawnTakeDamage (0x1861c0)
// FAKEMATCH: the original is the script event call AController::eventPawnTakeDamage, 0x1861c0
__declspec(noinline) void AControllerEvents::eventPawnTakeDamage(
    INT Damage, APawn *InstigatedBy, FVector HitLocation, FVector Momentum, BYTE DamageType,
    INT PillTag, INT PercentDamageRefillable)
{
    AController_eventPawnTakeDamage_Parms Parms;
    Parms.Damage = Damage;
    Parms.InstigatedBy = InstigatedBy;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}
