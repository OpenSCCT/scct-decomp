// versus_pawn_fall_users.cpp -- ordinary callers of the functions the falling physics use
//
// Context for the link, never a unit of its own. It is compiled without /GL, so these functions
// keep the member convention they have in retail, where ordinary objects call them too.
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_pawn_fall_layout.h"

// Retail 0x405d0, which comes from an ordinary object too: its callers assume nothing about the
// registers it leaves alone.
FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

FLOAT UseFallVectors(const FVector &A, const FVector &B, FRotator &Rotation)
{
    return (A - B) | Rotation.Vector();
}

FLOAT UseFallCheckResult()
{
    FCheckResult Hit(1.f);
    return Hit.Time;
}

void UseFallMove(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
                 FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit, 0, 0, 0, 0, 0);
}
