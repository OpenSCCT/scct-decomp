// versus_pawn_walking_users.cpp -- ordinary callers of the functions ASBasePawn::physWalking uses
//
// Context for the link, never a unit of its own. It is compiled without /GL, so these functions
// keep the member convention they have in retail, where ordinary objects call them too.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_walking_layout.h"

void UseMembers(FLOAT (FVector::*)() const, UBOOL (FVector::*)() const, UBOOL (FVector::*)() const,
                FVector (*)(FLOAT, const FVector &));

void UseVectors(UObject *Object, FName Name)
{
    UseMembers(&FVector::Size, &FVector::IsZero, &FVector::IsNearlyZero, &operator*);
    if (Object->IsProbing(Name))
        Object->IsA(Object->Class);
}

FLOAT UseCheckResult()
{
    FCheckResult Hit(1.f);
    return Hit.Time;
}

FLOAT (*UseMin())(const FLOAT, const FLOAT) { return &Min<FLOAT>; }

void UseMove(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
             FCheckResult &Hit, FVector *Undone)
{
    Level->SingleLineCheck(Hit, Actor, Delta, Delta, 0, Delta);
    Level->FarMoveActor(Actor, Delta);
    Level->MoveActor(Actor, Delta, Rotation, Hit, 0, 0, 0, 0, Undone);
}
