// trail_emitter_vertices_link.cpp -- the vector and scene functions the trail vertices call
//
// Context for the link, never a unit of its own.
#include "trail_emitter_vertices.h"
#include <math.h>

// GMath_Zero of versus/math/core_math.h under a second name, see trail_emitter_vertices.cpp.
extern const FVector &GMath_ZeroResult;

// FVector::SafeNormal (0x50d30)
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1e-8f)
        return GMath_ZeroResult;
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
    *A = B->SafeNormal();
}
