// view_frustum.cpp -- what a view frustum touches, and the shapes around it
//
// The names of the functions are invented.
#include "view_frustum.h"

// FMovedPlane::TransformBy -- the plane in another space: a place on it is moved, and so is its normal
FPlane FMovedPlane::TransformBy(const FMatrix &M) const
{
    return FPlane(M.TransformFVector(*this * W), M.TransformNormal(*this).SafeNormal());
}

// FViewFrustum::IntersectsSphere -- whether a sphere reaches into the frustum
UBOOL FViewFrustum::IntersectsSphere(const FSphere &Sphere) const
{
    FLOAT Limit = -Sphere.W;
    if (Planes[0].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    if (Planes[1].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    if (Planes[2].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    if (Planes[3].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    if (Planes[4].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    if (Planes[5].PlaneDot(Sphere) <= Limit) {
        return 0;
    }
    return 1;
}

// FViewFrustum::GetBoundingSphere -- the sphere around the middle of the corners that reaches the first corner
FSphere FViewFrustum::GetBoundingSphere() const
{
    FVector Center = GDefaultVector;
    Center += Corners[0];
    Center += Corners[1];
    Center += Corners[2];
    Center += Corners[3];
    Center += Corners[4];
    Center += Corners[5];
    Center += Corners[6];
    Center += Corners[7];
    Center *= 0.125f;
    return FSphere(Center, (Center - Corners[0]).Size());
}
