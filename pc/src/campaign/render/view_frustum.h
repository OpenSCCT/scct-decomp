// view_frustum.h -- FViewFrustum, the pyramid that a camera or a spot light sees
//
// VIEW: the class of level_render_state.h with more functions, to be joined with it. The name of the class is that of
// Versus. The names of the functions are invented.
#ifndef CAMPAIGN_RENDER_VIEW_FRUSTUM_H
#define CAMPAIGN_RENDER_VIEW_FRUSTUM_H

#include "../math/core_math.h"

// VIEW: part of FPlane, to be joined with math/core_math.h
struct FMovedPlane : public FPlane {
    FPlane TransformBy(const FMatrix &M) const;                 // 0x1ef990
};

// 0xc0 bytes
class FViewFrustum {
public:
    FVector Corners[8];             // 0x00
    FPlane  Planes[6];              // 0x60, they face outwards from the pyramid

    FViewFrustum() {}
    FViewFrustum(const FMatrix &ScreenToWorld);                 // 0xaa300
    FViewFrustum(const FBox &Box);                              // 0x1efcd0

    UBOOL   IntersectsSphere(const FSphere &Sphere) const;      // 0x1efa70
    FSphere GetBoundingSphere() const;                          // 0x1efb80
    UBOOL   Contains(const FVector &Point) const;               // 0x193290
    FLOAT   DistanceTo(const FVector &Point) const;             // 0x1f2af0
};

// Whether two of them touch. 0x3fe9c0
UBOOL FrustumsIntersect(const FViewFrustum &A, const FViewFrustum &B);

// VIEW: FPlane::operator- of math/core_math.h in the form that these functions use: W stays as it is.
inline FPlane SubtractPoint(const FPlane &Plane, FPlane Point)
{
    return FPlane(Plane.X - Point.X, Plane.Y - Point.Y, Plane.Z - Point.Z, Plane.W);
}

#endif // CAMPAIGN_RENDER_VIEW_FRUSTUM_H
