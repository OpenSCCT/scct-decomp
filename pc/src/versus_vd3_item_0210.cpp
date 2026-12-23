// Work item 0210: Versus RVA 0x52270-0x524ed.
// Point-to-segment / point-to-line distance helpers (UnMath, Core). Compiled
// with LTCG: the linker passes the vectors in EAX, ECX and EDX (and the out
// parameter of the third in ESI). Names are neutral; no symbol evidence.
#include "versus_core_math.h"


extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// RVA 0x52270: distance from Point to the segment Start-End.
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

// RVA 0x52350: distance from Point to the infinite line through Start and End.
FLOAT PointLineDist_52350(const FVector &Start, const FVector &Point, const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT T = (Dir | Delta) / Dir.SizeSquared();
    Delta -= Dir * T;
    return Delta.Size();
}

// RVA 0x52400: distance from Point to the segment Start-End; T receives the
// clamped parameter of the closest point along the segment.
FLOAT PointSegmentDist_52400(const FVector &Start, const FVector &End, const FVector &Point, FLOAT &T)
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

// Scaffolding for the link, not part of the unit.
FLOAT Driver_52270(const FVector &A, const FVector &P, const FVector &B)
{
    return PointSegmentDist_52270(A, P, B);
}
FLOAT Driver_52350(const FVector &A, const FVector &P, const FVector &B)
{
    return PointLineDist_52350(A, P, B);
}
FLOAT Driver_52400(const FVector &A, const FVector &P, const FVector &B, FLOAT &T)
{
    return PointSegmentDist_52400(A, B, P, T);
}
