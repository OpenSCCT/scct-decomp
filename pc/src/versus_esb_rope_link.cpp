// versus_esb_rope_link.cpp -- coordinate system callees of the soft body rope, linked in as context
//
// Never a unit of its own. The bodies follow the recorded units at 0x92c40 (FCoords::Transpose)
// and 0x50920 (FCoords::RotateAboutAxis); the link takes their register conventions from them.
#include "versus_esb_rope_types.h"

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT appCos(FLOAT Value) { return ((FLOAT)cos(Value)); }
inline FLOAT AbsValue(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT Square(FLOAT Value) { return Value * Value; }
inline FLOAT Sgn(FLOAT Value) { return Value < 0.0f ? -1.0f : (Value > 0.0f ? 1.0f : 0.0f); }

// 0x40ab0
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector Transformed(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    ASMTransformVector(Coords, V, Result);
    return Result;
}

// FCoords::Transpose (0x92c40)
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Transformed(Origin, *this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// FCoords::RotateAboutAxis (0x50920)
__declspec(noinline) FCoords &FCoords::RotateAboutAxis(FLOAT Angle, const FVector &Axis)
{
    FLOAT Turned = Angle - ((INT)(Angle * (1.0f / (2.0f * PI))) * (2.0f * PI));
    FLOAT Cos = appCos(Angle);
    FLOAT Sin = (AbsValue(Turned) < PI ? Sgn(Turned) : -Sgn(Turned)) * appSqrt(1.0f - Cos * Cos);
    FLOAT OneMinusCos = 1.0f - Cos;

    FCoords Rotation;
    Rotation.Origin = GMath_Zero;

    FLOAT XX = Square(Axis.X);
    Rotation.XAxis.X = (XX + (1.0f - XX) * Cos);
    Rotation.XAxis.Y = Axis.Y * Axis.X * OneMinusCos + Sin * Axis.Z;
    Rotation.XAxis.Z = Axis.Z * Axis.X * OneMinusCos - Sin * Axis.Y;

    Rotation.YAxis.X = Axis.Y * Axis.X * OneMinusCos - Sin * Axis.Z;
    FLOAT YY = Square(Axis.Y);
    Rotation.YAxis.Y = (YY + (1.0f - YY) * Cos);
    Rotation.YAxis.Z = Axis.Z * Axis.Y * OneMinusCos + Sin * Axis.X;

    Rotation.ZAxis.X = Axis.Z * Axis.X * OneMinusCos + Sin * Axis.Y;
    Rotation.ZAxis.Y = Axis.Z * Axis.Y * OneMinusCos - Sin * Axis.X;
    FLOAT ZZ = Square(Axis.Z);
    Rotation.ZAxis.Z = (ZZ + (1.0f - ZZ) * Cos);

    *this *= Rotation;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Driver_CoordsTranspose(FCoords *Out, const FCoords *C) { *Out = C->Transpose(); }
void Driver_CoordsRotate(FCoords *C, FLOAT Angle, const FVector *Axis)
{
    C->RotateAboutAxis(Angle, *Axis);
}
