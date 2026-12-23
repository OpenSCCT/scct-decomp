// sbase_pawn_hoist_type_link.cpp -- what ASBasePawn::GetHoistType calls, linked in as context
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "../objects/ledge_types.h"

// The distance of a point to a segment; T is where on the segment the nearest point lies.
__declspec(noinline) FLOAT PointSegmentDist(const FVector &Start, const FVector &End,
                                            const FVector &Point, FLOAT &T)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT Dot = Dir | Delta;
    T = Dot;
    if (Dot > 0.0f) {
        if (Dot >= Dir.SizeSquared()) {
            T = 1.0f;
            Delta = Delta - Dir;
        } else {
            T = Dot / Dir.SizeSquared();
            Delta = Delta - Dir * T;
        }
    } else {
        T = 0.0f;
    }
    return Delta.Size();
}

// FCoords::operator/ (recorded elsewhere).
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}
