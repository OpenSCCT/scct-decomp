// versus_vertex_mesh_coords_link.cpp -- coordinate system products, linked in as context
//
// Never a unit of its own. Each body is the one recorded at the address its comment gives.
#include "versus_vertex_mesh_render.h"

FLOAT UnnamedDeadZone_86560(FLOAT Sheer);
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

// The assembly blocks at 0x40a30 and 0x40ab0.
void TransformPoint_40a30(const FCoords &Coords, const FVector &Point, FVector &Result);
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

inline FVector PointBy(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    TransformPoint_40a30(Coords, V, Result);
    return Result;
}

inline FVector VectorBy(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    TransformVector_40ab0(Coords, V, Result);
    return Result;
}

// FCoords::operator*= (0x40ca0). Its address is taken so that it keeps the member convention.
FCoords &FCoords::operator*=(const FCoords &Coords)
{
    Origin = PointBy(Origin, Coords);
    XAxis = VectorBy(XAxis, Coords);
    YAxis = VectorBy(YAxis, Coords);
    ZAxis = VectorBy(ZAxis, Coords);
    return *this;
}
FCoords &(FCoords::*GLinkCoordsProduct)(const FCoords &) = &FCoords::operator*=;

// FCoords::operator*= (0x40d90)
FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

// FCoords::operator* (0x862a0)
FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

// FCoords::operator*= (0x86410)
FCoords &FCoords::operator*=(const FScale &Scale)
{
    FLOAT Sheer = UnnamedDeadZone_86560(Scale.SheerRate);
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
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;
    return *this;
}

// FCoords::operator* (0x86360)
FCoords FCoords::operator*(const FScale &Scale) const
{
    return FCoords(*this) *= Scale;
}

// FCoords::operator* (0x40f40)
FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}
