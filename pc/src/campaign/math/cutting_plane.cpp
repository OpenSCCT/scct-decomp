// cutting_plane.cpp -- what a plane does to lines, triangles and other planes
#include "cutting_plane.h"

// FPlane, WhichSide: the side of the plane a point lies on. The name is invented.
INT FCuttingPlane::WhichSide(const FVector &Point) const
{
    FLOAT Distance = PlaneDot(Point);
    if (Distance < 0.f)
        return SIDE_Back;
    if (Distance > 0.f)
        return SIDE_Front;
    return SIDE_On;
}

// FPlane, MoveByDistance: the point moved along a direction by its distance from the plane. The name is invented.
FVector FCuttingPlane::MoveByDistance(const FVector &Point, FVector Direction) const
{
    Direction = Point + Direction * PlaneDot(Point);
    return Direction;
}

// FPlane, ClipTriangle: the part of a triangle in front of the plane. The name is invented.
INT FCuttingPlane::ClipTriangle(const FVector &A, const FVector &B, const FVector &C, FVector *Out) const
{
    const FVector *Corners[3] = { &A, &B, &C };
    INT Count = 0;
    for (INT i = 0; i < 3; i++) {
        const FVector &Start = *Corners[i];
        const FVector &End = i == 2 ? A : *Corners[i + 1];
        INT StartSide = WhichSide(Start);
        INT EndSide = WhichSide(End);
        if (StartSide == SIDE_On || StartSide == SIDE_Front) {
            Out[Count++] = Start;
            if (EndSide == SIDE_Back)
                Out[Count++] = FLinePlaneIntersection(Start, End, *this);
        } else if (EndSide == SIDE_Front) {
            Out[Count++] = FLinePlaneIntersection(Start, End, *this);
        }
    }
    if (Count == 1 || Count == 2)
        Count = 0;
    return Count;
}
