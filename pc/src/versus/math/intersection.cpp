// intersection.cpp -- where lines, spheres, planes and quadrilaterals meet
//
// The compiler orders the operands of a product itself. The order follows the shape of the whole
// function, so the parentheses in the helpers here are part of the match.

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

void SwapVectors(FVector *A, FVector *B);

void QuadsIntersect(const FVector &A0, const FVector &A1, const FVector &A2, const FVector &A3,
                       const FVector &B0, const FVector &B1, const FVector &B2, const FVector &B3)
{
    FVector A[4];
    FVector B[4];
    A[0] = A0;
    A[1] = A1;
    A[2] = A2;
    A[3] = A3;
    B[0] = B0;
    B[1] = B1;
    B[2] = B2;
    B[3] = B3;
    SwapVectors(A, B);
}

UBOOL FPlane::StraddlesBox_51dc0(const FVector *Corners) const
{
    if (PlaneDot(Corners[0]) < 0.f)
    {
        if (PlaneDot(Corners[1]) > 0.f) return 1;
        if (PlaneDot(Corners[2]) > 0.f) return 1;
        if (PlaneDot(Corners[3]) > 0.f) return 1;
        if (PlaneDot(Corners[4]) > 0.f) return 1;
        if (PlaneDot(Corners[5]) > 0.f) return 1;
        if (PlaneDot(Corners[6]) > 0.f) return 1;
        if (PlaneDot(Corners[7]) > 0.f) return 1;
    }
    else
    {
        if (PlaneDot(Corners[1]) < 0.f) return 1;
        if (PlaneDot(Corners[2]) < 0.f) return 1;
        if (PlaneDot(Corners[3]) < 0.f) return 1;
        if (PlaneDot(Corners[4]) < 0.f) return 1;
        if (PlaneDot(Corners[5]) < 0.f) return 1;
        if (PlaneDot(Corners[6]) < 0.f) return 1;
        if (PlaneDot(Corners[7]) < 0.f) return 1;
    }
    return 0;
}

// Segment / line / sphere geometry helpers (UE2 UnMath style).

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
inline double appSqrt(double Value) { return sqrt(Value); }

// LineSphereIntersection: ray / sphere intersection; writes the hit distance along the ray.
UBOOL LineSphereIntersection(const FVector &Origin, const FVector &Center, const FVector &Direction, FLOAT Radius, FLOAT &OutTime)
{
    FVector Dir = Direction;
    Dir.Normalize();
    FVector Delta = Center - Origin;
    // Written out rather than Delta | Dir: this grouping is what reproduces retail's x87 stack order.
    FLOAT B = Dir.X * Delta.X + (Dir.Y * Delta.Y + Dir.Z * Delta.Z);
    FLOAT DistSquared = Delta | Delta;
    Radius = Radius * Radius;
    if (B < 0.f && DistSquared > Radius)
        return 0;
    FLOAT M = DistSquared - B * B;
    if (M > Radius)
        return 0;
    FLOAT Q = (FLOAT)appSqrt(Radius - M);
    if (DistSquared > Radius)
        OutTime = B - Q;
    else
        OutTime = B + Q;
    return 1;
}

template <class T> inline T Abs(const T A)
{
    return (A >= (T)0) ? A : -A;
}

// Defined here so that the link gives it the convention of the executable. It is compared on its
// own elsewhere.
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
        FLOAT Scale = 1.f / appSqrt(N.X * N.X + (N.Z * N.Z));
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

inline FLOAT Abs(FLOAT A) { return (A >= 0.f) ? A : -A; }

// Where a ray meets the triangle A B C: the time T along Dir and the coordinates U and V within the
// triangle.
// Where a ray meets the triangle A B C: the time T along Dir and the coordinates U and V within the
// triangle.
UBOOL RayTriangleIntersect_52000(const FVector &Origin, const FVector &Dir,
                                 const FVector &A, const FVector &B, const FVector &C,
                                 const FVector &Normal, FLOAT &T, FLOAT &U, FLOAT &V)
{
    FLOAT Denom = Dir | Normal;
    if (Denom > -0.0001f && Denom < 0.0001f)
        return 0;
    T = ((Normal | A) - (Origin | Normal)) / Denom;
    if (T < 0.f)
        return 0;

    // Drop the axis in which the normal is longest. What is left is a triangle in two dimensions.
    FLOAT AbsX = Abs(Normal.X);
    FLOAT AbsY = Abs(Normal.Y);
    FLOAT AbsZ = Abs(Normal.Z);
    INT First, Second;
    if (AbsX > AbsY && AbsX > AbsZ) { First = 1; Second = 2; }
    else if (AbsY > AbsZ)       { First = 2; Second = 0; }
    else                    { First = 0; Second = 1; }

    const FLOAT *From = &Origin.X, *Along = &Dir.X;
    const FLOAT *CornerA = &A.X, *CornerB = &B.X, *CornerC = &C.X;
    FLOAT PointU = T * Along[First] + From[First] - CornerA[First];
    FLOAT PointV = T * Along[Second] + From[Second] - CornerA[Second];
    FLOAT EdgeBU = CornerB[First] - CornerA[First];
    FLOAT EdgeBV = CornerB[Second] - CornerA[Second];
    FLOAT EdgeCU = CornerC[First] - CornerA[First];
    FLOAT EdgeCV = CornerC[Second] - CornerA[Second];

    if (EdgeBU < -0.0001f || EdgeBU > 0.0001f)
    {
        V = (EdgeBU * PointV - EdgeBV * PointU) / (EdgeCV * EdgeBU - EdgeCU * EdgeBV);
        if (V < 0.f || V > 1.f)
            return 0;
        U = (PointU - V * EdgeCU) / EdgeBU;
    }
    else
    {
        V = PointU / EdgeCU;
        if (V < 0.f || V > 1.f)
            return 0;
        U = (PointV - V * EdgeCV) / EdgeBV;
    }
    if (U < 0.f || U + V > 1.f)
        return 0;
    return 1;
}

// Scaffolding for the link, not part of the units.
void Driver_51780(FVector *V)
{
    QuadsIntersect(V[0], V[1], V[2], V[3], V[4], V[5], V[6], V[7]);
}

void Driver_51dc0(const FPlane *Plane, const FVector *Corners, UBOOL *Out)
{
    *Out = Plane->StraddlesBox_51dc0(Corners);
}

void Driver_52d00(UBOOL *R, const FVector *C, const FVector *O, const FVector *D, FLOAT Rad, FLOAT *T) { *R = LineSphereIntersection(*O, *C, *D, Rad, *T); }

UBOOL Driver_53460(const FVector *V, FLOAT Radius, FLOAT *Time)
{
    return SegmentHitsCylinder(V[0], V[1], V[2], V[3], Radius, Time[0])
        + SegmentHitsCylinder(V[4], V[5], V[6], V[7], Radius, Time[1]);
}

UBOOL Sink(UBOOL);
void Driver_52000(const FVector &O, const FVector &D, const FVector &A, const FVector &B,
                  const FVector &C, const FVector &N, const FVector &N2, FLOAT &T, FLOAT &U, FLOAT &V)
{
    if (!RayTriangleIntersect_52000(O, D, A, B, C, N, T, U, V))
        Sink(RayTriangleIntersect_52000(O, D, A, B, N, N2, T, U, V));
}
