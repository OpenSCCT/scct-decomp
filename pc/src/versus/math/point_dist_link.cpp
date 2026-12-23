// point_dist_link.cpp -- the point to line distance, linked in as context
//
// The body of the recorded unit at 0x52c20 (math/intersection_line_sphere_intersection.cpp) with
// the last two parameters the other way round. The compiled body is the same, but the callers here
// hand the origin of the line over first. Never a unit.
#include "../game/pawn/pawn_physics_layout.h"

__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                           const FVector &Origin, const FVector &LinePoint)
{
    FVector Offset = Point - Origin;
    FVector Line = LinePoint - Origin;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Origin;
    Offset -= Projected;
    return Offset.Size();
}
