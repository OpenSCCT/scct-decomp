// segment_capsule_check.cpp -- a line segment against a cylinder with round ends

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

// The times at which a line meets the capsule. The recorded function is in math/intersection.cpp.
INT LineCylinderTimes(FLOAT *Times, const FVector &Dir, const FVector &Axis, const FVector &Start,
    const FVector &CylStart, FLOAT Radius);

// SegmentCapsuleCheck: whether the segment from Start to End hits the capsule, and the time of the
// first hit, from 0 to 1. The name is invented.
UBOOL SegmentCapsuleCheck(const FVector &Start, const FVector &End, const FVector &CapsuleEnd,
    const FVector &CapsuleStart, FLOAT Radius, FLOAT &Time)
{
    FLOAT Times[3];
    FVector Dir = End - Start;
    FVector Axis = CapsuleEnd - CapsuleStart;
    INT Count = LineCylinderTimes(Times, Dir, Axis, Start, CapsuleStart, Radius);
    Time = 2.0f;
    for (INT i = 0; i < Count; i++) {
        if (0.0f <= Times[i] && Times[i] <= 1.0f && Times[i] < Time)
            Time = Times[i];
    }
    return Time < 2.0f;
}

// Scaffolding for the link, not part of the unit.
// FVector::SafeNormal
FVector FVector::SafeNormal() const
{
    FLOAT S = X * X + Y * Y + Z * Z;
    if (S < 1.e-8f) return GMath_Zero;
    FLOAT Scale = 1.0f / appSqrt(S);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
void FVector::FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const
{
    FLOAT NX = X < 0 ? -X : X, NY = Y < 0 ? -Y : Y;
    if (NX < NY) {
        FLOAT L = 1.0f / appSqrt(Y * Y + Z * Z);
        Axis1.X = 0;
        Axis1.Y = Z * L;
        Axis1.Z = -Y * L;
    } else {
        FLOAT L = 1.0f / appSqrt(X * X + Z * Z);
        Axis1.X = -Z * L;
        Axis1.Y = 0;
        Axis1.Z = X * L;
    }
    Axis2 = FVector(Axis1.Z * Y - Axis1.Y * Z, Axis1.X * Z - Axis1.Z * X,
        Axis1.Y * X - Axis1.X * Y);
}
INT LineCylinderTimes(FLOAT *Times, const FVector &Dir, const FVector &AxisIn,
                            const FVector &Start, const FVector &CylStart, FLOAT Radius)
{
    FVector Axis = AxisIn;
    FLOAT Height = appSqrt(Axis | Axis);
    FVector N = Axis.SafeNormal();
    FVector U, V;
    N.FindBestAxisVectors(V, U);
    FVector D(V | Dir, U | Dir, N | Dir);
    FLOAT LenSq = D | D;
    D = D.SafeNormal();
    FLOAT InvLen = 1.0f / appSqrt(LenSq);
    FVector P = Start - CylStart;
    FVector L(P | V, P | U, P | N);
    FLOAT R2 = Radius * Radius;
    if ((D.Z < 0 ? -D.Z : D.Z) >= 1.0f)
    {
        FLOAT Disc = R2 - L.X * L.X - L.Y * L.Y;
        if (Disc < 0) return 0;
        FLOAT S = appSqrt(Disc);
        Times[0] = -((L.Z + S) * InvLen);
        Times[1] = (Height - L.Z + S) * InvLen;
        return 2;
    }
    FLOAT A = D.X * D.X + D.Y * D.Y;
    FLOAT B = D.X * L.X + D.Y * L.Y;
    FLOAT C = L.X * L.X + L.Y * L.Y - R2;
    FLOAT Disc = B * B - A * C;
    if (Disc < 0) return 0;
    INT Count = 0;
    if (Disc > 0)
    {
        FLOAT S = appSqrt(Disc);
        FLOAT InvA = 1.0f / A;
        FLOAT T = (-B - S) * InvA;
        FLOAT H = T * D.Z + L.Z;
        if (0 <= H && H <= Height) Times[Count++] = T * InvLen;
        T = (S - B) * InvA;
        H = T * D.Z + L.Z;
        if (0 <= H && H <= Height) Times[Count++] = T * InvLen;
        if (Count == 2) return Count;
    }
    else
    {
        FLOAT T = -(B / A);
        FLOAT H = T * D.Z + L.Z;
        if (0 <= H && H <= Height) { Times[0] = T * InvLen; return 1; }
    }
    // Bottom sphere.
    B += L.Z * D.Z;
    C += L.Z * L.Z;
    Disc = B * B - C;
    if (Disc > 0)
    {
        FLOAT S = appSqrt(Disc);
        FLOAT T = -B - S;
        if (D.Z * T + L.Z <= 0) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
        T = S - B;
        if (D.Z * T + L.Z <= 0) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
    }
    else if (Disc == 0)
    {
        FLOAT T = -B;
        if (D.Z * T + L.Z <= 0) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
    }
    // Top sphere.
    B -= D.Z * Height;
    Disc = B * B - ((Height - (L.Z + L.Z)) * Height + C);
    if (Disc > 0)
    {
        FLOAT S = appSqrt(Disc);
        FLOAT T = -B - S;
        if (D.Z * T + L.Z >= Height) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
        T = S - B;
        if (D.Z * T + L.Z >= Height) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
    }
    else if (Disc == 0)
    {
        FLOAT T = -B;
        if (D.Z * T + L.Z >= Height) { Times[Count++] = T * InvLen; if (Count == 2) return Count; }
    }
    return Count;
}
void Escape(void *);
INT Driver_53930(const FVector &Start, const FVector &End, const FVector &CylEnd,
                 const FVector &CylStart, FLOAT Radius, FLOAT *Out)
{
    FLOAT T;
    if (SegmentCapsuleCheck(Start, End, CylEnd, CylStart, Radius, T))
    {
        *Out = T;
        return 1;
    }
    return 0;
}
