// versus_cylinder_hit_times.cpp -- where a line meets a cylinder with round caps
//
// The compiler orders the operands of a product itself. The order follows the shape of the whole
// function, so the parentheses in the helpers here are part of the match.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT F)
{
    return ((FLOAT)sqrt(F));
}

template <class T> inline T Abs(const T A)
{
    return (A >= (T)0) ? A : -A;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) { X = V.X; Y = V.Y; Z = V.Z; }

    FVector operator-(const FVector &V) const
    {
        return FVector(X - V.X, Y - V.Y, Z - V.Z);
    }

    FLOAT Size() const
    {
        return appSqrt(X * X + Y * Y + Z * Z);
    }

    FLOAT SizeSquared() const
    {
        return X * X + Y * Y + Z * Z;
    }

    FLOAT operator|(const FVector &V) const
    {
        return X * V.X + Y * V.Y + Z * V.Z;
    }

    FVector operator^(const FVector &V) const
    {
        return FVector((Y * V.Z) - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }

    FVector SafeNormal() const;
};

extern const FVector &GMath_Zero;

// FVector::SafeNormal (0x50d30), defined here so that the link gives it the convention of the
// executable. It is compared on its own elsewhere.
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FindPerpendicularAxes: two unit axes perpendicular to N, the first built from its Z component and
// the larger of the other two.
__declspec(noinline) void FindPerpendicularAxes(FVector &Axis1, FVector &Axis2, const FVector &N)
{
    if (Abs(N.X) >= Abs(N.Y)) {
        FLOAT Scale = 1.f / appSqrt(N.X * N.X + N.Z * N.Z);
        Axis1.X = -(Scale * N.Z);
        Axis1.Y = 0.f;
        Axis1.Z = Scale * N.X;
    } else {
        FLOAT Scale = 1.f / appSqrt(N.Y * N.Y + N.Z * N.Z);
        Axis1.X = 0.f;
        Axis1.Y = Scale * N.Z;
        Axis1.Z = -(Scale * N.Y);
    }
    Axis2 = N ^ Axis1;
}

// ToFrame: a vector measured along three axes.
inline FVector ToFrame(const FVector &V, const FVector &AxisX, const FVector &AxisY,
                       const FVector &AxisZ)
{
    return FVector(V | AxisX, V | AxisY, V | AxisZ);
}

// LineCylinderTimes: the times, at most two, at which a line meets a cylinder with round caps. The
// line starts at Start and covers Dir in one unit of time.
__declspec(noinline) INT LineCylinderTimes(FLOAT *Times, const FVector &Dir, const FVector &Axis,
    const FVector &Start, const FVector &CylStart, FLOAT Radius)
{
    // Everything is measured in a frame that has the cylinder along its Z axis.
    FVector AxisX, AxisY, AxisZ = Axis;
    FLOAT Height = AxisZ.Size();
    AxisZ = AxisZ.SafeNormal();
    FindPerpendicularAxes(AxisX, AxisY, AxisZ);

    FVector LocalDir = ToFrame(Dir, AxisX, AxisY, AxisZ);
    FLOAT DirSquared = LocalDir.SizeSquared();
    LocalDir = LocalDir.SafeNormal();
    FLOAT InvSize = 1.0f / appSqrt(DirSquared);
    FVector Delta = Start - CylStart;
    FVector LocalStart = ToFrame(Delta, AxisX, AxisY, AxisZ);
    FLOAT RadiusSquared = Radius * Radius;

    if (Abs(LocalDir.Z) >= 1.0f) {
        FLOAT Reach = RadiusSquared - LocalStart.X * LocalStart.X - LocalStart.Y * LocalStart.Y;
        if (Reach >= 0.0f) {
            Reach = appSqrt(Reach);
            Times[0] = -(LocalStart.Z + Reach) * InvSize;
            Times[1] = (Height - LocalStart.Z + Reach) * InvSize;
            return 2;
        }
        return 0;
    }

    // The wall of the cylinder.
    FLOAT A = LocalDir.X * LocalDir.X + LocalDir.Y * LocalDir.Y;
    FLOAT B = LocalDir.X * LocalStart.X + LocalDir.Y * LocalStart.Y;
    FLOAT C = LocalStart.X * LocalStart.X + LocalStart.Y * LocalStart.Y - RadiusSquared;
    FLOAT Discr = B * B - A * C;
    if (Discr < 0.0f)
        return 0;
    INT Count = 0;
    if (Discr > 0.0f) {
        FLOAT Root = appSqrt(Discr);
        FLOAT InvA = 1.0f / A;
        FLOAT T = (-B - Root) * InvA;
        FLOAT H = LocalStart.Z + T * LocalDir.Z;
        if (0.0f <= H && H <= Height)
            Times[Count++] = T * InvSize;
        T = (Root - B) * InvA;
        H = LocalStart.Z + T * LocalDir.Z;
        if (0.0f <= H && H <= Height)
            Times[Count++] = T * InvSize;
        if (Count == 2)
            return Count;
    } else {
        FLOAT T = -B / A;
        FLOAT H = LocalStart.Z + T * LocalDir.Z;
        if (0.0f <= H && H <= Height) {
            Times[Count++] = T * InvSize;
            return Count;
        }
    }

    // The sphere round its start.
    B += LocalDir.Z * LocalStart.Z;
    C += LocalStart.Z * LocalStart.Z;
    Discr = B * B - C;
    if (Discr > 0.0f) {
        FLOAT Root = appSqrt(Discr);
        FLOAT T = -B - Root;
        if (LocalStart.Z + T * LocalDir.Z <= 0.0f) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
        T = Root - B;
        if (LocalStart.Z + T * LocalDir.Z <= 0.0f) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
    } else if (Discr == 0.0f) {
        FLOAT T = -B;
        if (LocalStart.Z + T * LocalDir.Z <= 0.0f) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
    }

    // The sphere round its end.
    B -= LocalDir.Z * Height;
    C += Height * (Height - 2.0f * LocalStart.Z);
    Discr = B * B - C;
    if (Discr > 0.0f) {
        FLOAT Root = appSqrt(Discr);
        FLOAT T = -B - Root;
        if (LocalStart.Z + T * LocalDir.Z >= Height) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
        T = Root - B;
        if (LocalStart.Z + T * LocalDir.Z >= Height) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
    } else if (Discr == 0.0f) {
        FLOAT T = -B;
        if (LocalStart.Z + T * LocalDir.Z >= Height) {
            Times[Count++] = T * InvSize;
            if (Count == 2)
                return Count;
        }
    }
    return Count;
}

// SegmentHitsCylinder, 0x53930: the caller, whose shape gives the function above its registers.
__declspec(noinline) UBOOL SegmentHitsCylinder(const FVector &Start, const FVector &End,
    const FVector &CylEnd, const FVector &CylStart, FLOAT Radius, FLOAT &Time)
{
    FLOAT Times[3];
    FVector Dir = End - Start;
    FVector Axis = CylEnd - CylStart;
    INT Count = LineCylinderTimes(Times, Dir, Axis, Start, CylStart, Radius);
    Time = 2.0f;
    for (INT i = 0; i < Count; i++) {
        if (0.0f <= Times[i] && Times[i] <= 1.0f && Times[i] < Time)
            Time = Times[i];
    }
    return Time < 2.0f;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_53460(const FVector *V, FLOAT Radius, FLOAT *Time)
{
    return SegmentHitsCylinder(V[0], V[1], V[2], V[3], Radius, Time[0])
        + SegmentHitsCylinder(V[4], V[5], V[6], V[7], Radius, Time[1]);
}
