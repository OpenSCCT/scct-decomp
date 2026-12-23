// pawn_ledge_corner.cpp -- the end of a ledge that lies on the side a pawn moves to
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

// OrderLedgeEnds: swaps the two ends when the first lies to the left of Direction seen from Corner.
// Name invented.
__declspec(noinline) void OrderLedgeEnds(const FVector *&First, const FVector *&Second, const FVector &Corner,
                    const FVector &Direction)
{
    const FVector *Old = First;
    if (((*First - Corner).SafeNormal() ^ Direction).Z > 0.f) {
        First = Second;
        Second = Old;
    }
}

void Escape(const FVector *);

// Scaffolding for the link, not part of the unit.
void Driver_Ledge(const FVector *First, const FVector *Second, const FVector *Corner,
                           const FVector *Direction)
{
    OrderLedgeEnds(First, Second, *Corner, *Direction);
    Escape(First);
    OrderLedgeEnds(Second, First, *Direction, *Corner);
    Escape(First);
    Escape(Second);
}
