// versus_segment_point_link.cpp -- segment against point and sphere, linked in as context
//
// Never a unit of its own. FVector::Normalize is an inline function that the compiler left out of
// line, as in the units beside it. Callers then know its effects but not which registers it
// spares. Its body follows the recorded unit in versus_vd3_item_0201.cpp.
#include "versus_vd4_item_0211.cpp"

__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = SizeSquared();
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = (FLOAT)(1.f / appSqrt(SquareSum));
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// 0x52270: the distance from a point to a segment, after versus_vd3_item_0210.cpp. The point comes
// first here, which is the order this caller evaluates its arguments in.
FLOAT PointSegmentDist(const FVector &Point, const FVector &Start, const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Segment = End - Start;
    FLOAT Dot = Segment | Delta;
    if (Dot > 0.f) {
        FLOAT LengthSquared = Segment.SizeSquared();
        if (Dot >= LengthSquared)
            Delta -= Segment;
        else
            Delta -= Segment * (Dot / LengthSquared);
    }
    return Delta.Size();
}
FLOAT Driver_PointSegmentDist(const FVector &Point, const FVector &Start, const FVector &End)
{
    return PointSegmentDist(Point, Start, End);
}
