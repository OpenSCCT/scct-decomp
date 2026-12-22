// versus_pawn_falling_users.cpp -- ordinary callers of the functions ASBasePawn::physFalling uses
//
// Context for the link, never a unit of its own. It is compiled without /GL, so these functions
// keep the member convention they have in retail, where ordinary objects call them too.
#include "versus_pawn_falling_layout.h"

FLOAT UseVectors(FVector &A, const FVector &B, FRotator &Rotation)
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    A.Normalize();
    return (A.*Minus)(B) | Rotation.Vector();
}

FLOAT UseCheckResult()
{
    FCheckResult Hit(1.f);
    return Hit.Time;
}

void UseMove(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
             FCheckResult &Hit, FVector *Undone)
{
    Level->SingleLineCheck(Hit, Actor, Delta, Delta, 0, Delta);
    Level->MoveActor(Actor, Delta, Rotation, Hit, 0, 0, 0, 0, Undone);
}
