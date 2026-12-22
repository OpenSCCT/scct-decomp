// versus_cam_network_fire_link.cpp -- the events and vector functions the camera's shot calls,
// linked in as context with the conventions they have in retail
#include "versus_cam_network_fire.h"

extern "C" double atan2(double, double);

// TakeDamage
__declspec(noinline) void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator,
                                                  FVector HitLocation, FVector Momentum,
                                                  BYTE DamageType, INT PillTag)
{
    struct FParms {
        INT     Damage;
        APawn  *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE    DamageType;
        INT     PillTag;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

// PawnTakeDamage
__declspec(noinline) void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator,
                                                           FVector HitLocation, FVector Momentum,
                                                           BYTE DamageType, INT PillTag,
                                                           INT PercentDamageRefillable)
{
    struct FParms {
        INT     Damage;
        APawn  *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE    DamageType;
        INT     PillTag;
        INT     PercentDamageRefillable;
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

// AddImpact
__declspec(noinline) void ASImpactManager::eventAddImpact(UClass *EffectClass, FVector Location,
                                                          FRotator Rotation)
{
    struct FParms {
        UClass  *EffectClass;
        FVector  Location;
        FRotator Rotation;
    } Parms;
    Parms.EffectClass = EffectClass;
    Parms.Location = Location;
    Parms.Rotation = Rotation;
    ProcessEvent(FindFunctionChecked(NAME_AddImpact, 0), &Parms, 0);
}

// FVector::Rotation: the pitch and yaw a vector points at.
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)((FLOAT)atan2(Y, X) * 10430.378f);
    Result.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * 10430.378f);
    Result.Roll = 0;
    return Result;
}

// FCoords::operator/ (recorded elsewhere).
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}
