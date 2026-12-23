// intersection_more_2.cpp -- FPlane::StraddlesBox_51dc0
// Both sides of the plane, 0 when they are all on one side.
// Earlier notes cite Unreal Engine 2.

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

UBOOL FPlane::StraddlesBox_51dc0(const FVector *Corners) const
{
    if (PlaneDot(Corners[0]) < 0.f)
    {
        if (PlaneDot(Corners[1]) > 0.f) return 1;
        if (PlaneDot(Corners[2]) > 0.f) return 1;
        if (PlaneDot(Corners[3]) > 0.f) return 1;
        if (PlaneDot(Corners[4]) > 0.f) return 1;
        if (PlaneDot(Corners[5]) > 0.f) return 1;
        if (PlaneDot(Corners[6]) > 0.f) return 1;
        if (PlaneDot(Corners[7]) > 0.f) return 1;
    }
    else
    {
        if (PlaneDot(Corners[1]) < 0.f) return 1;
        if (PlaneDot(Corners[2]) < 0.f) return 1;
        if (PlaneDot(Corners[3]) < 0.f) return 1;
        if (PlaneDot(Corners[4]) < 0.f) return 1;
        if (PlaneDot(Corners[5]) < 0.f) return 1;
        if (PlaneDot(Corners[6]) < 0.f) return 1;
        if (PlaneDot(Corners[7]) < 0.f) return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
void Driver_51dc0(const FPlane *Plane, const FVector *Corners, UBOOL *Out)
{
    *Out = Plane->StraddlesBox_51dc0(Corners);
}
