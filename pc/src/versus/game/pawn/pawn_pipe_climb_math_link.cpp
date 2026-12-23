// pawn_pipe_climb_math_link.cpp -- core library functions the pipe physics uses, linked in as
// context
//
// The bodies are those of the recorded units of these addresses (math/vector_operators.cpp to
// 0156.cpp, 0206.cpp, math/distance_closest_point_on_segment.cpp).
// game/pawn/pawn_pipe_climb_math_users.cpp holds some of them to the ordinary member convention.
// Never a unit.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "pawn_pipe_climb_layout.h"

// 0x40540
FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

// 0x405a0
FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}

// 0x405d0
FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

// 0x40600
FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x40630
FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

// 0x40660
FVector FVector::operator-() const
{
    return FVector(-X, -Y, -Z);
}

// 0x406b0
FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// 0x406e0
FVector FVector::operator*=(FLOAT Scale)
{
    X *= Scale;
    Y *= Scale;
    Z *= Scale;
    return *this;
}

// FVector::operator/=
FVector FVector::operator/=(FLOAT Scale)
{
    FLOAT RScale = 1.f / Scale;
    X *= RScale;
    Y *= RScale;
    Z *= RScale;
    return *this;
}

// 0x40750
FLOAT FVector::Size() const
{
    return appSqrt(X * X + Y * Y + Z * Z);
}

// 0x40780
FLOAT FVector::SizeSquared() const
{
    return X * X + Y * Y + Z * Z;
}

// 0x407a0
UBOOL FVector::IsZero() const
{
    return X == 0.f && Y == 0.f && Z == 0.f;
}

// 0x40b20
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only shows the link that the
// rotation's address is not kept.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    Coords.XAxis.X *= (FLOAT)R.Pitch;
    Coords.YAxis.Y *= (FLOAT)R.Yaw;
    Coords.ZAxis.Z *= (FLOAT)R.Roll;
    return Coords;
}

// 0x41330
FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

// 0x500c0
FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * (65535.f / (2.f * 3.1415927f)));
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * (65535.f / (2.f * 3.1415927f)));
    R.Roll = 0;
    return R;
}

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x52c20. The last two parameters are the other way round in the recorded unit. The compiled body
// is the same, but the callers here hand the origin of the line over first.
__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                           const FVector &Origin, const FVector &LinePoint)
{
    FVector Offset = Point - Origin;
    FVector Line = LinePoint - Origin;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Origin;
    Offset -= Projected;
    return Offset.Size();
}

// 0x53200
__declspec(noinline) INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current)
{
    Current &= 0xFFFF;
    Desired &= 0xFFFF;
    INT Result = 0;
    if (Current == Desired)
        Result = Current;
    if (Current > Desired)
    {
        INT Delta = Current - Desired;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
    }
    else if (Desired > Current)
    {
        INT Delta = Desired - Current;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
    }
    return Result & 0xFFFF;
}
