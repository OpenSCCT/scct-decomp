// versus_static_mesh_collision_link.cpp -- bodies the static mesh checks call, for the link only.
// Each one is matched in its own unit; linking them gives the callers retail's register use.

#include "versus_static_mesh_collision_checks.h"

// FPlane::FPlane(const FVector &, const FVector &) (0xc9d30).
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W(InBase | InNormal)
{
    PlaneCheck(1);
}

extern FLOAT SMALL_NUMBER;

// FVector::Normalize (0x4f7a0).
UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER)
    {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// FVector::SafeNormal (0x50d30).
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FBox::operator+= (0x4f820).
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Min = Max = Other;
    }
    return *this;
}

// FAKEMATCH: the original is FBox::FBox(const FVector &, const FVector &) (0x81ad0), which retail
// calls here and expands inline in FStaticMeshExtentLineCheck::CheckNode.
struct FBoxCall : public FBox
{
    __declspec(noinline) FBoxCall(const FVector &InMin, const FVector &InMax)
    {
        Min = InMin;
        Max = InMax;
        Min = GMath_UnitX;
        Max = GMath_Zero;
        *this += InMin;
        *this += InMax;
    }
};

// FAKEMATCH: the original is FMatrix::TransformFVector (0x4ff40), the calls retail left out of line.
__declspec(noinline) FVector FMatrix::TransformFVectorCall(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}

// FMatrix::TransformNormal (0x9e330).
__declspec(noinline) FPlane FMatrix::TransformNormal(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
}

// FLinePlaneIntersection (0x147e00).
__declspec(noinline) FVector FLinePlaneIntersection(
    const FVector &Point1,
    const FVector &Point2,
    const FPlane &Plane)
{
    FVector Delta = Point2 - Point1;
    return Point1 + Delta * ((Plane.W - (Point1 | Plane)) / (Delta | Plane));
}

// DecompressBoundingBox (0x14a2f0).
__declspec(noinline) void DecompressBoundingBox(const FBox &Parent, DWORD Packed, FBox &OutBox)
{
    FVector Min, Max;

    FLOAT BaseX = Parent.Min.X;
    FLOAT StepX = (Parent.Max.X - BaseX) * (1.f / 31.f);
    Min.X = BaseX + ((Packed >> 27) & 0x1f) * StepX;
    Max.X = BaseX + ((Packed >> 11) & 0x1f) * StepX;

    FLOAT BaseY = Parent.Min.Y;
    FLOAT StepY = (Parent.Max.Y - BaseY) * (1.f / 31.f);
    Min.Y = BaseY + ((Packed >> 22) & 0x1f) * StepY;
    Max.Y = BaseY + ((Packed >> 6) & 0x1f) * StepY;

    FLOAT BaseZ = Parent.Min.Z;
    FLOAT StepZ = (Parent.Max.Z - BaseZ) * (1.f / 31.f);
    Min.Z = BaseZ + ((Packed >> 17) & 0x1f) * StepZ;
    Max.Z = BaseZ + ((Packed >> 1) & 0x1f) * StepZ;

    OutBox = FBoxCall(Min, Max);
}

// FindMinMax (0x149e50).
__declspec(noinline) void FindMinMax(FLOAT X0, FLOAT X1, FLOAT X2, FLOAT &OutMin, FLOAT &OutMax)
{
    if (X0 < X1)
    {
        if (X2 < X0)
        {
            OutMin = X2;
            OutMax = X1;
        }
        else
        {
            OutMin = X0;
            OutMax = Max(X1, X2);
        }
    }
    else
    {
        if (X2 < X1)
        {
            OutMin = X2;
            OutMax = X0;
        }
        else
        {
            OutMin = X1;
            OutMax = Max(X0, X2);
        }
    }
}

// FLineBoxIntersection (0x149ee0).
__declspec(noinline) UBOOL FLineBoxIntersection(
    const FBox &Box,
    const FVector &Start,
    const FVector &End,
    const FVector &Direction,
    const FVector &OneOverDirection)
{
    UBOOL Inside = 1;
    FVector Time(0.f, 0.f, 0.f);

    for (INT i = 0; i < 3; i++)
    {
        if (Start[i] < Box.Min[i])
        {
            if (Direction[i] <= 0.f)
                return 0;
            else
            {
                Inside = 0;
                Time[i] = (Box.Min[i] - Start[i]) * OneOverDirection[i];
            }
        }
        else if (Start[i] > Box.Max[i])
        {
            if (Direction[i] >= 0.f)
                return 0;
            else
            {
                Inside = 0;
                Time[i] = (Box.Max[i] - Start[i]) * OneOverDirection[i];
            }
        }
    }

    if (Inside)
        return 1;

    FLOAT MaxTime = Max(Max(Time.X, Time.Y), Time.Z);
    if (MaxTime >= 0.f && MaxTime <= 1.f)
    {
        FVector Hit = Start + Direction * MaxTime;
        if (Hit.X > Box.Min.X - 0.1f && Hit.X < Box.Max.X + 0.1f &&
            Hit.Y > Box.Min.Y - 0.1f && Hit.Y < Box.Max.Y + 0.1f &&
            Hit.Z > Box.Min.Z - 0.1f && Hit.Z < Box.Max.Z + 0.1f)
            return 1;
    }
    return 0;
}

// Face planes of the unit box (0x10c73bf8, 0x10c73c28).
extern FPlane PositiveAxisPlanes[3];
extern FPlane NegativeAxisPlanes[3];

// TestSeparatingPlane (0x148700).
__declspec(noinline) UBOOL TestSeparatingPlane(
    const FPlane &Plane,
    const FVector &Start,
    const FVector &Delta,
    const FVector &Extent,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    UBOOL &bHit)
{
    FLOAT PushOut = FCylinderPushOut(Plane, Extent.X, Extent.Z);
    FLOAT StartDist = Plane.PlaneDot(Start);
    FLOAT EndDist = Plane.PlaneDot(Start + Delta);
    FLOAT Diff = StartDist - PushOut;

    if (StartDist > EndDist && Diff >= -PushOut && Diff < 0.f)
    {
        Diff = 0.f;
    }

    FLOAT Denom = StartDist - EndDist;
    if (Denom > 0.00001f)
    {
        FLOAT T = Diff / Denom;
        if (T > T0)
        {
            T0 = T;
            HitNormal = Plane;
            bHit = 1;
        }
    }
    else if (Denom < -0.00001f)
    {
        FLOAT T = Diff / Denom;
        if (T < T1)
        {
            T1 = T;
        }
    }
    else
    {
        if (StartDist > PushOut && EndDist > PushOut)
            return 0;
    }

    if (T0 < T1)
        return 1;
    return 0;
}

// TestBoxAxes (0x148b40).
__declspec(noinline) UBOOL TestBoxAxes(
    const FBox &Box,
    const FVector &Start,
    const FVector &Delta,
    const FVector &Extent,
    const FVector &StartToCenter,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    UBOOL &bHit)
{
    for (INT i = 0; i < 3; i++)
    {
        FPlane *Plane;
        if (StartToCenter.Component(i) > 0.f)
        {
            PositiveAxisPlanes[i].W = Box.Max.Component(i);
            Plane = &PositiveAxisPlanes[i];
        }
        else
        {
            NegativeAxisPlanes[i].W = -Box.Min.Component(i);
            Plane = &NegativeAxisPlanes[i];
        }
        if (!TestSeparatingPlane(*Plane, Start, Delta, Extent, T0, T1, HitNormal, bHit))
            return 0;
    }
    return 1;
}
