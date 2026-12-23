// versus_splayer_moves_link.cpp -- what the player controller's movement checks call, linked in as
// context
//
// Never a unit of its own: the callers take the register conventions the link gives them from these
// bodies.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// The distance of a point to a line, and the nearest point of the line (recorded elsewhere).
__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                          const FVector &Start, const FVector &End)
{
    FVector Offset = Point - Start;
    FVector Line = End - Start;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Start;
    Offset = Offset - Projected;
    return Offset.Size();
}
