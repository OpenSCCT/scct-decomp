// polygon_checks.cpp -- what the editor asks of a polygon: is it convex, does a point or a line meet it
#include "polygon.h"

// FPoly::OnPoly: whether a point of the plane lies inside the polygon. The name is invented.
UBOOL FPoly::OnPoly(FVector InVertex)
{
    for (INT i = 0; i < NumVertices; i++) {
        INT Prev = i - 1 < 0 ? NumVertices - 1 : i - 1;
        FVector Side, SideNormal;
        Side = Vertex[i] - Vertex[Prev];
        SideNormal = Side ^ Normal;
        SideNormal.Normalize();
        if (((InVertex - Vertex[i]) | SideNormal) > 0.1f)
            return 0;
    }
    return 1;
}

// FPoly::OnPlane: whether a point lies close to the plane of the polygon. The name is invented.
UBOOL FPoly::OnPlane(FVector InVertex)
{
    return ((InVertex - Vertex[0]) | Normal) > -0.1f && ((InVertex - Vertex[0]) | Normal) < 0.1f;
}

// FPoly::Finalize: takes out double corners and sets what is missing of the normal and the directions of the texture.
// Returns -1 for a polygon that is none. The name is from Versus.
INT FPoly::Finalize(INT NoError)
{
    Fix();
    if (NumVertices < 3 && NoError)
        return -1;
    if (Normal.IsZero() && NumVertices >= 3) {
        if (CalcNormal() && NoError)
            return -1;
    }
    if (TextureU.IsZero() && TextureV.IsZero()) {
        for (INT i = 1; i < NumVertices; i++) {
            TextureU = ((Vertex[0] - Vertex[i]) ^ Normal).SafeNormal();
            TextureV = (Normal ^ TextureU).SafeNormal();
            if (TextureU.SizeSquared() != 0 && TextureV.SizeSquared() != 0)
                break;
        }
    }
    return 0;
}

// FPointsAreNear: whether two points lie within a box of a given size. The name is invented.
UBOOL FPointsAreNear(const FVector &Point1, const FVector &Point2, FLOAT Dist)
{
    if (Abs(Point1.X - Point2.X) >= Dist)
        return 0;
    if (Abs(Point1.Y - Point2.Y) >= Dist)
        return 0;
    if (Abs(Point1.Z - Point2.Z) >= Dist)
        return 0;
    return 1;
}

// FPoly::IsCoplanar: whether another polygon lies in the same plane. The name is invented.
UBOOL FPoly::IsCoplanar(const FPoly &Test) const
{
    return Abs((Base - Test.Base) | Normal) < 0.01f && Abs(Normal | Test.Normal) > 0.9999f;
}

// FPoly::IsConvex: whether all corners turn the same way. Takes out corners that are of no use first. The name is
// invented.
UBOOL FPoly::IsConvex()
{
    FVector Side, SideNormal[MAX_VERTICES];
    INT i, j;
    for (i = 0; i < NumVertices; i++) {
        INT Prev = i - 1;
        if (Prev < 0)
            Prev = NumVertices - 1;
        Side = Vertex[i] - Vertex[Prev];
        SideNormal[i] = Side ^ Normal;
        if (!SideNormal[i].Normalize()) {
            appMemcpy(&Vertex[i], &Vertex[i + 1], (NumVertices - i - 1) * sizeof(FVector));
            if (--NumVertices < 3) {
                NumVertices = 0;
                return 0;
            }
            i--;
        }
    }
    for (i = 0; i < NumVertices; i++) {
        INT Next = i + 1;
        if (Next >= NumVertices)
            Next = 0;
        if (FPointsAreNear(SideNormal[i], SideNormal[Next], THRESH_NORMALS_ARE_SAME)) {
            appMemcpy(&Vertex[i], &Vertex[i + 1], (NumVertices - i - 1) * sizeof(FVector));
            appMemcpy(&SideNormal[i], &SideNormal[i + 1], (NumVertices - i - 1) * sizeof(FVector));
            if (--NumVertices < 3) {
                NumVertices = 0;
                return 0;
            }
            i--;
        } else {
            for (j = 0; j < NumVertices; j++) {
                if (j != i) {
                    switch (SplitWithPlane(Vertex[i], SideNormal[i], 0, 0, 0)) {
                    case SP_Front:
                        return 0;
                    case SP_Split:
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// FPoly::DoesLineIntersect: whether a line meets the polygon, and where. A line that only touches the plane with an
// end does not. The name is invented.
UBOOL FPoly::DoesLineIntersect(FVector Start, FVector End, FVector *Intersect)
{
    FLOAT StartDist = FPointPlaneDist(Start, Vertex[0], Normal);
    FLOAT EndDist = FPointPlaneDist(End, Vertex[0], Normal);
    if ((StartDist < 0 && EndDist < 0) || (StartDist > 0 && EndDist > 0))
        return 0;
    FVector Point = FLinePlaneIntersection(Start, End, Vertex[0], Normal);
    if (Intersect)
        *Intersect = Point;
    if (Point == Start || Point == End)
        return 0;
    return OnPoly(Point);
}
