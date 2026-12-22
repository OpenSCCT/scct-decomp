// versus_trail_emitter_vertices_link.cpp -- the vector and scene functions the trail vertices call
//
// Context for the link, never a unit of its own.
#include "versus_trail_emitter_vertices.h"
#include <math.h>
extern const FLOAT SMALL_NUMBER_Value;

// FVector::SafeNormal (0x50d30)
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < SMALL_NUMBER_Value)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FVector::SafeNormal (0x50d30), where the link kept the call
// FAKEMATCH: the original is SafeNormal above, one function for both kinds of call.
__declspec(noinline) FVector FVector::CalledSafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < SMALL_NUMBER_Value)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FSceneNode::Deproject (0x112dd0)
__declspec(noinline) FVector FSceneNode::Deproject(const FPlane &Screen)
{
    return ScreenToWorld.TransformFPlane(FPlane(Screen.X * Screen.W, Screen.Y * Screen.W,
                                                Screen.Z * Screen.W, Screen.W));
}

// FVector::RotateAngleAxis (0x40ba0)
__declspec(noinline) FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S, C;
    GMath.SinCos(Angle, &S, &C);

    const FLOAT XS = Axis.X * S;
    const FLOAT YS = Axis.Y * S;
    const FLOAT ZS = Axis.Z * S;
    const FLOAT OMC = 1.f - C;
    const FLOAT XY = (Axis.Y * Axis.X) * OMC;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OMC;
    const FLOAT ZX = (Axis.Z * Axis.X) * OMC;
    return FVector(((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
                   (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
                   (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}

// Scaffolding for the link, not part of the unit.
void Driver_Normal(FVector *A, FVector *B)
{
    *A = B->CalledSafeNormal();
}
