// distance.cpp -- distances between points, lines and segments
//
// Point-to-segment / point-to-line distance helpers (UnMath, Core).

#include "../build.h"
#include "core_math.h"
#include "../../unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// PointSegmentDist_52270: distance from Point to the segment Start-End.
FLOAT PointSegmentDist_52270(const FVector &Start, const FVector &Point, const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT Dot = Dir | Delta;
    if (Dot > 0.f) {
        FLOAT LenSq = Dir.SizeSquared();
        if (Dot >= LenSq)
            Delta -= Dir;
        else
            Delta -= Dir * (Dot / LenSq);
    }
    return Delta.Size();
}

// PointLineDist: distance from Point to the infinite line through Start and End.
FLOAT PointLineDist(const FVector &Start, const FVector &Point, const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT T = (Dir | Delta) / Dir.SizeSquared();
    Delta -= Dir * T;
    return Delta.Size();
}

// PointSegmentDist_52400: distance from Point to the segment Start-End; T receives the clamped
// parameter of the closest point along the segment.
FLOAT PointSegmentDist_52400(const FVector &Start, const FVector &End, const FVector &Point,
    FLOAT &T)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT Dot = Dir | Delta;
    T = Dot;
    if (Dot > 0.f) {
        if (Dot >= Dir.SizeSquared()) {
            T = 1.f;
            Delta -= Dir;
        } else {
            T = Dot / Dir.SizeSquared();
            Delta -= Dir * T;
        }
    } else {
        T = 0.f;
    }
    return Delta.Size();
}

// Segment / line / sphere geometry helpers (UE2 UnMath style).

inline double appSqrt(double Value) { return sqrt(Value); }

// ClosestPointOnSegment: closest point to Point on the segment Start-End.
void ClosestPointOnSegment(FVector &OutClosest, const FVector &Point, const FVector &Start,
    const FVector &End)
{
    FVector StartToPoint = Point - Start;
    FVector Segment = End - Start;
    FLOAT Dot = Segment | StartToPoint;
    if (Dot > 0.f) {
        FLOAT LengthSquared = Segment.SizeSquared();
        if (Dot >= LengthSquared)
            OutClosest = End;
        else
            OutClosest = Segment * (Dot / LengthSquared) + Start;
    } else {
        OutClosest = Start;
    }
}

// PointDistToLine: distance from Point to the line through Origin and LinePoint; the closest point
// on the line is written to OutClosest.
FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &LinePoint,
    const FVector &Origin)
{
    FVector Offset = Point - Origin;
    FVector Line = LinePoint - Origin;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Origin;
    Offset -= Projected;
    return Offset.Size();
}

// LineSphereIntersection: ray / sphere intersection; writes the hit distance along the ray.
UBOOL LineSphereIntersection(const FVector &Origin, const FVector &Center,
    const FVector &Direction, FLOAT Radius, FLOAT &OutTime)
{
    FVector Dir = Direction;
    Dir.Normalize();
    FVector Delta = Center - Origin;
    // Written out rather than Delta | Dir: retail adds the terms in this order.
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

// Scaffolding for the link, not part of the units.
FLOAT Driver_52270(const FVector &A, const FVector &P, const FVector &B)
{
    return PointSegmentDist_52270(A, P, B);
}
FLOAT Driver_52350(const FVector &A, const FVector &P, const FVector &B)
{
    return PointLineDist(A, P, B);
}
FLOAT Driver_52400(const FVector &A, const FVector &P, const FVector &B, FLOAT &T)
{
    return PointSegmentDist_52400(A, B, P, T);
}

void Escape(void *);
void Driver_52b10(FVector *R, const FVector *P, const FVector *A, const FVector *B)
{
    ClosestPointOnSegment(*R, *P, *A, *B);
}
void Driver_52c20(FLOAT *D, const FVector *P, const FVector *A, const FVector *B, FVector *C)
{
    *D = PointDistToLine(*C, *P, *A, *B);
}
void Driver_52d00(UBOOL *R, const FVector *C, const FVector *O, const FVector *D, FLOAT Rad,
    FLOAT *T)
{
    *R = LineSphereIntersection(*O, *C, *D, Rad, *T);
}
