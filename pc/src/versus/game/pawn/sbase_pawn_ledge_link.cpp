// sbase_pawn_ledge_link.cpp -- what ASBasePawn::CheckLedgeGrab calls, and a caller of it
//
// Link context, not a unit: it gives the calls the register conventions retail uses.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

// FCoords::operator/ (recorded elsewhere): the link sees that it keeps no address of its result, so
// what its callers compute from the result outlives their next calls.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}

// The distance of a point to a segment (recorded elsewhere).
__declspec(noinline) FLOAT PointSegmentDist(const FVector &Start, const FVector &End,
                                            const FVector &Point, FLOAT &T)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT Dot = Dir | Delta;
    T = Dot;
    if (Dot > 0.f) {
        if (Dot >= Dir.SizeSquared()) {
            T = 1.f;
            Delta = Delta - Dir;
        } else {
            T = Dot / Dir.SizeSquared();
            Delta = Delta - Dir * T;
        }
    } else {
        T = 0.f;
    }
    return Delta.Size();
}

// Scaffolding for the link, not part of the unit.
INT Driver_CheckLedgeGrab(ASBasePawn *A, BYTE Mode)
{
    if (A->CheckLedgeGrab(0) != 1)
        return A->CheckLedgeGrab(Mode);
    return 0;
}
