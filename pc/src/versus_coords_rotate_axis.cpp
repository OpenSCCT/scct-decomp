// versus_coords_rotate_axis.cpp -- turning a coordinate system about an axis
//
// The compiler orders the operands of a product itself, and the last stores with them; the order
// follows the shape of the whole function, so the parentheses here are part of the match.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double X);
extern "C" double __cdecl cos(double X);
extern "C" double __cdecl fabs(double X);

#define PI (3.1415926535897932f)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appCos(FLOAT Value) { return ((FLOAT)cos(Value)); }
inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT Square(FLOAT Value) { return Value * Value; }
inline FLOAT Sgn(FLOAT Value) { return Value < 0.0f ? -1.0f : (Value > 0.0f ? 1.0f : 0.0f); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords &operator*=(const FCoords &TransformCoords);
    FCoords &RotateAboutAxis(FLOAT Angle, const FVector &Axis);
};

extern const FVector &GMath_Zero;

// FCoords::RotateAboutAxis: turns the coordinate system by Angle radians about a unit axis
__declspec(noinline) FCoords &FCoords::RotateAboutAxis(FLOAT Angle, const FVector &Axis)
{
    // The sine comes from the cosine; its sign is that of the angle brought within one turn.
    FLOAT Turned = Angle - ((INT)(Angle * (1.0f / (2.0f * PI))) * (2.0f * PI));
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

// Scaffolding for the link, not part of the unit.
void Driver_RotateAboutAxis(FCoords *Coords, FLOAT Angle, const FVector *Axis)
{
    Coords->RotateAboutAxis(Angle, *Axis);
}
