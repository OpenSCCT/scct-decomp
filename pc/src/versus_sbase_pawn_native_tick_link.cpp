// versus_sbase_pawn_native_tick_link.cpp -- what ASBasePawn::execNativeTick calls
//
// Link context, not a unit: it gives the calls the register conventions retail uses.
#define VERSUS_VECTOR_NATIVE_TICK_CALLS
#include "versus_sbase_pawn_moves.h"

// AController::eventPawnTakeDamage (recorded elsewhere): calls the script event PawnTakeDamage.
void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                                      FVector Momentum, BYTE DamageType, INT PillTag,
                                      INT PercentDamageRefillable)
{
    struct FParms {
        INT Damage;
        APawn *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
        INT PercentDamageRefillable;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

// FVector::SizeSquared (recorded elsewhere).
__declspec(noinline) FLOAT FVector::SizeSquared() const
{
    return X * X + Y * Y + Z * Z;
}
