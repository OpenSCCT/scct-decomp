// versus_sprite_emitter_fill_link.cpp -- the math routines the sprite vertex fill calls
//
// Context for the link, never a unit of its own. The bodies follow the recorded units at the
// addresses given.
#include "versus_sprite_emitter_fill.h"

// FSceneNode::Deproject (0x112dd0)
__declspec(noinline) FVector FSceneNode::Deproject(const FPlane &Screen)
{
    return ScreenToWorld.TransformFPlane(FPlane(Screen.X * Screen.W, Screen.Y * Screen.W,
                                                Screen.Z * Screen.W, Screen.W));
}

// FCoords::operator+ (0x7c470)
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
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

    return FVector(
        ((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}
