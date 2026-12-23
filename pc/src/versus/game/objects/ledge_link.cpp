// ledge_link.cpp -- the vector functions the ledge search calls, linked in as context
//
// Compiled with /GL: the link knows what each does to its arguments, and gives the ones that only
// such code calls a register convention of their own.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "ledge_types.h"

// FVector::Size
__declspec(noinline) FLOAT FVector::Size() const
{
    return appSqrt(X * X + Y * Y + Z * Z);
}

// FVector::Normalize
__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// FVector::operator/=
__declspec(noinline) FVector FVector::operator/=(FLOAT Scale)
{
    FLOAT Inverse = 1.0f / Scale;
    X *= Inverse;
    Y *= Inverse;
    Z *= Inverse;
    return *this;
}

// FVector::SizeSquared
__declspec(noinline) FLOAT FVector::SizeSquared() const
{
    return X * X + Y * Y + Z * Z;
}

// FVector::SafeNormalInPlace: name from versus-vd-140e00.
__declspec(noinline) FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// ClosestPointOnSegment
__declspec(noinline) void ClosestPointOnSegment(FVector &Closest, const FVector &Point,
                                                const FVector &Start, const FVector &End)
{
    FVector StartToPoint(Point.X - Start.X, Point.Y - Start.Y, Point.Z - Start.Z);
    FVector Segment(End.X - Start.X, End.Y - Start.Y, End.Z - Start.Z);
    FLOAT Dot = Segment | StartToPoint;
    if (Dot > 0.0f) {
        FLOAT LengthSquared = Segment | Segment;
        if (Dot >= LengthSquared) {
            Closest = End;
        } else {
            Segment = Segment * (Dot / LengthSquared);
            Closest = FVector(Segment.X + Start.X, Segment.Y + Start.Y, Segment.Z + Start.Z);
        }
    } else {
        Closest = Start;
    }
}
