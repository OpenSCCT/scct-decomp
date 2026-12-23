// skeletal_math_link.cpp -- coordinate system math, linked in as context
//
// Never a unit of its own, only ltcg_context: the skeletal functions that call these take the
// register conventions the link gives them from these bodies. operator*= by coordinates stays
// external, because retail reaches it through the ordinary convention. The bodies follow the
// recorded units in actor/actor_transpose.cpp, mesh/mesh_archives_get_abs_max.cpp,
// math/coords_operators.cpp, mesh/skeletal_archives_quat_constructor.cpp and
// math/coords_pivot_inverse.cpp.
#include "../math/quat_coords.h"

// FAKEMATCH: a plain copy of the coordinates (return FCoords(*this) *= X). Copying axis by axis
// keeps the out-of-line copy constructor away.
#define COPY(C) FCoords((C).Origin, (C).XAxis, (C).YAxis, (C).ZAxis)

extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
FLOAT FSheerSnap(FLOAT Sheer);

__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Origin.TransformVectorBy(*this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    FCoords Result(Origin, XAxis, YAxis, ZAxis);
    Result *= Coords;
    return COPY(Result);
}

__declspec(noinline) FCoords FCoords::operator*(const FVector &Point) const
{
    FCoords Result(Origin, XAxis, YAxis, ZAxis);
    Result *= Point;
    return COPY(Result);
}

__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, S, 0.f), FVector(-S, C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, S), GMath_UnitY, FVector(-S, 0.f, C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, -S), FVector(0.f, S, C));
    return *this;
}

__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    FCoords Result(Origin, XAxis, YAxis, ZAxis);
    Result *= Rot;
    return COPY(Result);
}

inline void ScaleAxis(FVector &V, const FVector &Scale)
{
    V.X *= Scale.X;
    V.Y *= Scale.Y;
    V.Z *= Scale.Z;
}

__declspec(noinline) FCoords &FCoords::operator*=(const FScale &Scale)
{
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    FCoords TempCoords(GMath.UnitCoords.Origin, GMath.UnitCoords.XAxis,
                       GMath.UnitCoords.YAxis, GMath.UnitCoords.ZAxis);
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
    ScaleAxis(XAxis, Scale.Scale);
    ScaleAxis(YAxis, Scale.Scale);
    ScaleAxis(ZAxis, Scale.Scale);
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;
    return *this;
}

__declspec(noinline) FCoords FCoords::operator*(const FScale &Scale) const
{
    FCoords Result(Origin, XAxis, YAxis, ZAxis);
    Result *= Scale;
    return COPY(Result);
}

__declspec(noinline) FCoords FCoords::ApplyPivot(const FCoords &CoordsB) const
{
    FCoords Temp;
    Temp.Origin = CoordsB.Origin + Origin.TransformVectorBy(CoordsB);
    Temp.XAxis = CoordsB.XAxis.TransformVectorBy(*this);
    Temp.YAxis = CoordsB.YAxis.TransformVectorBy(*this);
    Temp.ZAxis = CoordsB.ZAxis.TransformVectorBy(*this);
    return COPY(Temp);
}
