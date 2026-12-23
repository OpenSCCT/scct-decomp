// damage_events_link.cpp -- the damage events of actors and controllers, linked in as context
//
// Never a unit of its own: the bodies follow the units at 0x186140, 0x1861c0 and 0x186240, so that
// the link gives them the conventions they have in retail.
#include "../game/objects/damage_volume.h"

void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                             FVector Momentum, BYTE DamageType, INT PillTag)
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
    ProcessEvent(FindFunctionChecked((EName)NAME_TakeDamage, 0), &Parms, 0);
}

void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                                      FVector Momentum, BYTE DamageType, INT PillTag, INT unk_1)
{
    struct FParms {
        INT     Damage;
        APawn  *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE    DamageType;
        INT     PillTag;
        INT     unk_1;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.unk_1 = unk_1;
    ProcessEvent(FindFunctionChecked((EName)NAME_PawnTakeDamage, 0), &Parms, 0);
}

UBOOL AController::eventbIsDamageVolumeSensitive()
{
    struct FParms { UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked((EName)NAME_bIsDamageVolumeSensitive, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Retail also reaches the class test and the difference of two vectors from callers that the link
// cannot change, so both copies keep the convention of their class. Their addresses stand for
// those callers.
typedef UBOOL (AActor::*FClassTest)(const UClass *) const;
typedef FVector (FVector::*FCombineVectors)(const FVector &) const;

FClassTest ClassTest = &AActor::IsA;
FCombineVectors SubtractVectors = &FVector::operator-;
