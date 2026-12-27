// coords_rotation.cpp -- FCoords: the rotation its axes stand for, and turning it about an axis

#include "../build.h"
#include "core_math.h"
#include "../../unreal_types.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT F) { return F * F; }

// FCoords::OrthoRotation: the pitch and yaw of the X axis, then the roll left between the other two
// axes and those of the unit coordinates turned by that pitch and yaw.
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI));
    return R;
}

// The compiler orders the operands of a product itself, and the last stores with them; the order
// follows the shape of the whole function, so the parentheses here are part of the match.

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT appCos(FLOAT Value) { return ((FLOAT)cos(Value)); }
inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT Sgn(FLOAT Value) { return Value < 0.0f ? -1.0f : (Value > 0.0f ? 1.0f : 0.0f); }

// FCoords::RotateAboutAxis: turns the coordinate system by Angle radians about a unit axis
__declspec(noinline) FCoords &FCoords::RotateAboutAxis(const FVector &Axis, FLOAT Angle)
{
    // The sine comes from the cosine; its sign is that of the angle brought within one turn.
    FLOAT Turned = (Angle - ((INT)(Angle * (1.0f / (2.0f * PI))) * (2.0f * PI)));
    FLOAT Cos = appCos(Angle);
    FLOAT Sin = (Abs(Turned) < PI ? Sgn(Turned) : -Sgn(Turned)) * appSqrt(1.0f - Cos * Cos);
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

// Scaffolding for the link, not part of the units.
void Driver_OrthoRotation(FRotator *Out, const FCoords *C)
{
    Out[0] = C[0].OrthoRotation();
    Out[1] = C[1].OrthoRotation();
}

void Driver_RotateAboutAxis(FCoords *Coords, FLOAT Angle, const FVector *Axis)
{
    Coords->RotateAboutAxis(*Axis, Angle);
}
