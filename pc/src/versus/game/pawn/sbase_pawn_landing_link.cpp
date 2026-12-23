// sbase_pawn_landing_link.cpp -- what the landing of an SBasePawn calls, and its callers
//
// Link context, not a unit: it gives the calls the register conventions retail uses.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NOT_EQUAL_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "sbase_pawn_moves.h"

// FVector::SafeNormal (recorded elsewhere)
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

struct MyNotifyLandedParms {
    FVector HitNormal;
    FLOAT RemainingTime;
    AActor *HitActor;
    INT ReturnValue;
};

// AController::eventMyNotifyLanded (recorded elsewhere)
INT AController::eventMyNotifyLanded(FVector HitNormal, FLOAT RemainingTime, AActor *HitActor)
{
    MyNotifyLandedParms Parms;
    Parms.HitNormal = HitNormal;
    Parms.RemainingTime = RemainingTime;
    Parms.HitActor = HitActor;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(PreviousState, 0), &Parms, 0);
    return Parms.ReturnValue;
}

UBOOL __fastcall FindSpotImpl(const FVector *Extent, ULevel *Level, FVector *Spot);

// FAKEMATCH: the original is ULevel::FindSpot, 0x11b1f0. This body only keeps its register
// convention and lets the point it moves be written.
__declspec(noinline) UBOOL ULevel::FindSpot(const FVector &Extent, FVector &Spot)
{
    return FindSpotImpl(&Extent, this, &Spot);
}

// FVector::operator!= (recorded elsewhere)
__declspec(noinline) UBOOL FVector::operator!=(const FVector &V) const
{
    return X != V.X || Y != V.Y || Z != V.Z;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

INT Driver_Landing(ASBasePawn *A, ASBasePawn *B, AActor *Other, ULevel *Level, FVector *V)
{
    Escape((void *)&GMath_Zero);
    FVector N = V[0].SafeNormal();
    FVector M = V[1].SafeNormal();
    Escape(&N);
    Escape(&M);
    INT Count = A->LandFrom(V[2], Other, V[3].X, 1);
    Count += B->LandFrom(V[4], A, V[5].X, 2);
    Count += Level->FindSpot(V[6], V[7]) + Level->FindSpot(V[8], V[9]);
    Count += A->Controller->eventMyNotifyLanded(V[1], 1.f, B);
    Count += B->Controller->eventMyNotifyLanded(V[2], 2.f, A);
    return Count;
}
