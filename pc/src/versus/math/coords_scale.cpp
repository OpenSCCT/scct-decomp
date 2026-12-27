// coords_scale.cpp -- coordinate systems times a scale or a vector
#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

FLOAT FVector::GetAbsMax() const
{
    return Max(Max(Abs(X), Abs(Y)), Abs(Z));
}

FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

FCoords FCoords::operator*(const FScale &Scale) const
{
    return FCoords(*this) *= Scale;
}

// Holds a sheer rate at zero and at one half while it is near them.
FLOAT FSheerSnap(FLOAT Value)
{
    if (Value < -0.65f)
        return Value + 0.15f;
    if (Value > 0.65f)
        return Value - 0.15f;
    if (Value < -0.55f)
        return -0.5f;
    if (Value > 0.55f)
        return 0.5f;
    if (Value < -0.05f)
        return Value + 0.05f;
    if (Value > 0.05f)
        return Value - 0.05f;
    return 0.0f;
}

// Shears the axes, then scales them and divides the origin.
FCoords &FCoords::operator*=(const FScale &Scale)
{
    // Apply sheering.
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    FCoords TempCoords = GMath.UnitCoords;
    switch (Scale.SheerAxis) {
    case SHEER_XY: TempCoords.XAxis.Y = Sheer; break;
    case SHEER_XZ: TempCoords.XAxis.Z = Sheer; break;
    case SHEER_YX: TempCoords.YAxis.X = Sheer; break;
    case SHEER_YZ: TempCoords.YAxis.Z = Sheer; break;
    case SHEER_ZX: TempCoords.ZAxis.X = Sheer; break;
    case SHEER_ZY: TempCoords.ZAxis.Y = Sheer; break;
    default: break;
    }
    *this *= TempCoords;

    // Apply scaling.
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;

    return *this;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_Scale(FCoords *Coords, const FScale *Scale, const FVector *Point)
{
    Escape(&GMath);
    *Coords *= *Scale;
    Coords[1] = Coords[2] * *Scale;
    Coords[3] = Coords[4] * *Point;
}
