// cutting_plane.h -- what a plane does to lines, triangles and other planes
#ifndef CAMPAIGN_MATH_CUTTING_PLANE_H
#define CAMPAIGN_MATH_CUTTING_PLANE_H

#include "core_math.h"

// The side of a plane a point lies on. The names are invented.
enum EPlaneSide {
    SIDE_On,
    SIDE_Front,
    SIDE_Back
};

// VIEW: part of FPlane, to be joined with core_math.h. The names are invented.
struct FCuttingPlane : public FPlane {
    // The line two planes share. Returns false for parallel planes.
    UBOOL IntersectPlane(const FPlane &Other, FVector &Point, FVector &Direction) const;        // 0x3fe310
    INT WhichSide(const FVector &Point) const;                                                  // 0x3fe4c0
    // The point moved along a direction by its distance from the plane.
    FVector MoveByDistance(const FVector &Point, FVector Direction) const;                      // 0x3fe510
    // The part of a triangle in front of the plane. Returns the number of corners, 0 for none.
    INT ClipTriangle(const FVector &A, const FVector &B, const FVector &C, FVector *Out) const; // 0x3fe590
    // Two unit vectors that span the plane.
    void FindAxes(FVector &Axis1, FVector &Axis2) const;                                        // 0x3fe720
};

// Where the line through A and B meets the plane. 0x436b0; the name is invented.
FVector FLinePlaneIntersection(const FVector &A, const FVector &B, const FPlane &Plane);

#endif // CAMPAIGN_MATH_CUTTING_PLANE_H
