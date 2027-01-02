// primitive_distance.cpp -- distances between points, rectangles, triangles and segments
#include "segment_distance.h"

// PointToRectangleDistanceSquared: the squared distance from a point to the rectangle that two edges open at a
// corner. S and T receive how far along the edges the nearest place lies. The name is invented.
FLOAT PointToRectangleDistanceSquared(const FVector &Point, const FVector &Corner, const FVector &Edge0,
                                      const FVector &Edge1, FLOAT *OutS, FLOAT *OutT)
{
    FVector Diff = Corner - Point;
    FLOAT A00 = Edge0.SizeSquared();
    FLOAT A11 = Edge1.SizeSquared();
    FLOAT B0 = Diff | Edge0;
    FLOAT B1 = Diff | Edge1;
    FLOAT S = -B0;
    FLOAT T = -B1;
    FLOAT DistSquared = Diff.SizeSquared();

    if (S < 0.f) {
        S = 0.f;
    } else if (S <= A00) {
        S /= A00;
        DistSquared += B0 * S;
    } else {
        S = 1.f;
        DistSquared += A00 + 2.f * B0;
    }

    if (T < 0.f) {
        T = 0.f;
    } else if (T <= A11) {
        T /= A11;
        DistSquared += B1 * T;
    } else {
        T = 1.f;
        DistSquared += A11 + 2.f * B1;
    }

    *OutS = S;
    *OutT = T;
    return Abs(DistSquared);
}

// PushPointOffSegment: moves a point away from the segment from A to B until it is Radius away from it. Returns
// whether the point was nearer than that. The name is invented.
UBOOL PushPointOffSegment(FVector &Point, const FVector &A, const FVector &B, FLOAT Radius)
{
    FLOAT Alpha = 0.f;
    if (PointToSegmentDistance(A, B, Point, Alpha) < Radius) {
        FVector Nearest = A + (B - A) * Alpha;
        if (Point != Nearest) {
            FVector Direction = Point - Nearest;
            Point = Nearest + Direction.SafeNormal() * Radius;
            return 1;
        } else {
            Point.X += 0.1f;
            return 1;
        }
    }
    return 0;
}

// PointToTriangleDistance: the distance from a point to a triangle. The name is invented.
FLOAT PointToTriangleDistance(const FVector &Point, const FVector &A, const FVector &B, const FVector &C)
{
    FVector Origin = C;
    FVector Edge0 = A - C;
    FVector Edge1 = B - C;
    FVector Diff = Origin - Point;
    FLOAT A00 = Edge0.SizeSquared();
    FLOAT A01 = Edge0 | Edge1;
    FLOAT A11 = Edge1.SizeSquared();
    FLOAT B0 = Diff | Edge0;
    FLOAT B1 = Diff | Edge1;
    FLOAT C0 = Diff.SizeSquared();
    FLOAT Det = Abs(A00 * A11 - A01 * A01);
    FLOAT S = A01 * B1 - A11 * B0;
    FLOAT T = A01 * B0 - A00 * B1;
    FLOAT DistSquared;
    FLOAT Tmp0, Tmp1, Numer, Denom;

    if (S + T <= Det) {
        if (S < 0.f) {
            if (T < 0.f) {
                if (B0 < 0.f) {
                    if (-B0 >= A00)
                        DistSquared = A00 + 2.f * B0 + C0;
                    else {
                        S = -B0 / A00;
                        DistSquared = B0 * S + C0;
                    }
                } else {
                    if (B1 >= 0.f)
                        DistSquared = C0;
                    else if (-B1 >= A11)
                        DistSquared = A11 + 2.f * B1 + C0;
                    else {
                        T = -B1 / A11;
                        DistSquared = B1 * T + C0;
                    }
                }
            } else {
                if (B1 >= 0.f)
                    DistSquared = C0;
                else if (-B1 >= A11)
                    DistSquared = A11 + 2.f * B1 + C0;
                else {
                    T = -B1 / A11;
                    DistSquared = B1 * T + C0;
                }
            }
        } else if (T < 0.f) {
            if (B0 >= 0.f)
                DistSquared = C0;
            else if (-B0 >= A00)
                DistSquared = A00 + 2.f * B0 + C0;
            else {
                S = -B0 / A00;
                DistSquared = B0 * S + C0;
            }
        } else {
            FLOAT InvDet = 1.f / Det;
            S *= InvDet;
            T *= InvDet;
            DistSquared = S * (A00 * S + A01 * T + 2.f * B0) + T * (A01 * S + A11 * T + 2.f * B1) + C0;
        }
    } else {
        if (S < 0.f) {
            Tmp0 = A01 + B0;
            Tmp1 = A11 + B1;
            if (Tmp1 > Tmp0) {
                Numer = Tmp1 - Tmp0;
                Denom = A00 - 2.f * A01 + A11;
                if (Numer >= Denom) {
                    DistSquared = A00 + 2.f * B0 + C0;
                } else {
                    S = Numer / Denom;
                    T = 1.f - S;
                    DistSquared = S * (A00 * S + A01 * T + 2.f * B0) + T * (A01 * S + A11 * T + 2.f * B1) + C0;
                }
            } else {
                if (Tmp1 <= 0.f)
                    DistSquared = A11 + 2.f * B1 + C0;
                else if (B1 >= 0.f)
                    DistSquared = C0;
                else {
                    T = -B1 / A11;
                    DistSquared = B1 * T + C0;
                }
            }
        } else if (T < 0.f) {
            Tmp0 = A01 + B1;
            Tmp1 = A00 + B0;
            if (Tmp1 > Tmp0) {
                Numer = Tmp1 - Tmp0;
                Denom = A00 - 2.f * A01 + A11;
                if (Numer >= Denom) {
                    DistSquared = A11 + 2.f * B1 + C0;
                } else {
                    T = Numer / Denom;
                    S = 1.f - T;
                    DistSquared = S * (A00 * S + A01 * T + 2.f * B0) + T * (A01 * S + A11 * T + 2.f * B1) + C0;
                }
            } else {
                if (Tmp1 <= 0.f)
                    DistSquared = A00 + 2.f * B0 + C0;
                else if (B0 >= 0.f)
                    DistSquared = C0;
                else {
                    S = -B0 / A00;
                    DistSquared = B0 * S + C0;
                }
            }
        } else {
            Numer = A11 + B1 - A01 - B0;
            if (Numer <= 0.f) {
                DistSquared = A11 + 2.f * B1 + C0;
            } else {
                Denom = A00 - 2.f * A01 + A11;
                if (Numer >= Denom) {
                    DistSquared = A00 + 2.f * B0 + C0;
                } else {
                    S = Numer / Denom;
                    T = 1.f - S;
                    DistSquared = S * (A00 * S + A01 * T + 2.f * B0) + T * (A01 * S + A11 * T + 2.f * B1) + C0;
                }
            }
        }
    }
    return appSqrt(Abs(DistSquared));
}
