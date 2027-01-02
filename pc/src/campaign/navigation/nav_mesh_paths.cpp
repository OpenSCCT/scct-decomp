// nav_mesh_paths.cpp -- turns a way over triangles of the navigation mesh into a line of points
#include "nav_mesh_paths.h"
#include "../core/compiled_out_check.h"

extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(fabs)
inline FLOAT appAbs(FLOAT Value) { return (FLOAT)fabs(Value); }

// FVector::Normalize: makes the vector one unit long. Returns 0 for a vector that is too short.
// It is inline here because retail's compiler knew its body: retail keeps the copy at 0x2d230.
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8) {
        FLOAT Scale = 1.0 / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Where a ray meets a triangle. The name is invented.                                    0x3fa9e0
UBOOL RayTriangleIntersect(const FVector &Origin, const FVector &Direction, const FVector &A,
    const FVector &B, const FVector &C, const FVector &Normal, FLOAT &T, FLOAT &U, FLOAT &V);
// How far a point is from a stretch, and the nearest point on it. The name is invented.  0x3fa8a0
FLOAT PointToSegmentDistance(FVector &Closest, const FVector &Point, const FVector &A,
    const FVector &B);

// Above 0 when Point lies on one side of the line through A and B, below 0 on the other side.
// All three are seen from above.
inline FLOAT SideOfLine(const FVector &A, const FVector &B, const FVector &Point)
{
    return (A.X - B.X) * (Point.Y - B.Y) - (Point.X - B.X) * (A.Y - B.Y);
}

// Whether a number is almost 0. The result is a FLOAT: retail converts it before it is tested.
inline FLOAT IsNearlyZero(FLOAT Value) { return appAbs(Value) < 0.001f; }

// UENavMesh::FindPointOnTriangle: finds the point of a triangle straight above or below Location
// and returns 1. When there is none, Point receives the nearest point on the sides, moved 2 units
// inwards. The name is invented.
UBOOL UENavMesh::FindPointOnTriangle(const FVector &Location, const INT &TriangleIdx,
    FVector &Point)
{
    FVector Origin = Location;
    FLOAT Distance = 0.f;
    FVector Normal;
    FVector Direction;
    FVector A = Vertices(Triangles(TriangleIdx).Vertices[0]);
    FVector B = Vertices(Triangles(TriangleIdx).Vertices[1]);
    FVector C = Vertices(Triangles(TriangleIdx).Vertices[2]);
    Normal = ((C - B) ^ (A - B)).SafeNormal();
    Direction = FVector(0.f, 0.f, -1.f);
    FLOAT U = 0.f;
    FLOAT V = 0.f;
    Distance = 0.f;
    if (RayTriangleIntersect(Origin, Direction, A, B, C, Normal, Distance, U, V)) {
        Distance *= -1.f;
        Point = FVector(Origin.X, Origin.Y, Origin.Z + Distance);
        return 1;
    }
    FLOAT BestDistance = -1.f;
    for (INT i = 0; i < 3; i++) {
        INT Next = i + 1;
        if (Next > 2)
            Next = 0;
        FVector Closest;
        FLOAT SideDistance = PointToSegmentDistance(Closest, Origin,
            Vertices(Triangles(TriangleIdx).Vertices[i]),
            Vertices(Triangles(TriangleIdx).Vertices[Next]));
        if (SideDistance < BestDistance || BestDistance < 0.f) {
            Point = Closest + (Triangles(TriangleIdx).Center - Closest).SafeNormal() * 2.f;
            BestDistance = SideDistance;
        }
    }
    return 0;
}

// IntersectLines: finds where two lines cross, seen from above, in parts of their lengths.
// Returns false for parallel lines. The name is invented.
bool IntersectLines(const FNavEdge &A, FLOAT &PartOfA, const FNavEdge &B, FLOAT &PartOfB,
    const TArray<FVector> &Vertices)
{
    const FVector &FromA = Vertices(A.VertexA);
    const FVector &FromB = Vertices(B.VertexA);
    FVector DirA = Vertices(A.VertexB) - FromA;
    FVector DirB = Vertices(B.VertexB) - FromB;
    FVector Delta = FromA - FromB;
    FLOAT Determinant = DirA.X * DirB.Y - DirA.Y * DirB.X;
    if (IsNearlyZero(Determinant))
        return false;
    FLOAT NumeratorA = Delta.Y * DirB.X - Delta.X * DirB.Y;
    if (IsNearlyZero(NumeratorA - 1.f))
        return false;
    FLOAT Scale = 1.f / Determinant;
    PartOfA = Scale * NumeratorA;
    PartOfB = (Delta.Y * DirA.X - Delta.X * DirA.Y) * Scale;
    return true;
}

// UENavMesh::GetOutline: collects the sides of the triangles of a way that the way does not cross.
// Outline receives them in an order in which each one begins where the last one ends. The name is
// invented.
void UENavMesh::GetOutline(TArray<INT> &Way, TArray<FNavEdge *> &Outline, TArray<FNavEdge> &Edges)
{
    check(1);
    check(1);
    for (INT i = 0; i < Way.Num(); i++) {
        const FNavTriangle &Triangle = Triangles(Way(i));
        for (INT Side = 0; Side < 3; Side++) {
            INT Neighbor = Triangle.Neighbors[Side];
            INT Previous = i > 0 ? Way(i - 1) : -1;
            INT Next = i < Way.Num() - 1 ? Way(i + 1) : -1;
            if (Neighbor == -1 || Previous != Neighbor && Next != Neighbor) {
                bool bOutside = true;
                if (Neighbor == -1) {
                    INT Current = Way(i);
                    for (INT k = 0; k < OpenSides.Num(); k += 2) {
                        INT Other = -1;
                        if (OpenSides(k) == Current && OpenSides(k + 1) == Previous
                            || OpenSides(k + 1) == Current && OpenSides(k) == Previous)
                            Other = Previous;
                        else if (OpenSides(k) == Current && OpenSides(k + 1) == Next
                            || OpenSides(k + 1) == Current && OpenSides(k) == Next)
                            Other = Next;
                        if (Other != -1) {
                            const FNavTriangle &TriangleA = Triangles(Current);
                            const FNavTriangle &TriangleB = Triangles(Other);
                            INT A = TriangleA.Vertices[Side];
                            INT B = Side + 1 > 2 ? TriangleA.Vertices[0]
                                : TriangleA.Vertices[Side + 1];
                            for (INT m = 0; m < 3; m++) {
                                INT C = TriangleB.Vertices[m];
                                INT D = m + 1 > 2 ? TriangleB.Vertices[0]
                                    : TriangleB.Vertices[m + 1];
                                if (A == C && B == D || A == D && B == C) {
                                    bOutside = false;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (bOutside) {
                    check(1);
                    FNavEdge Edge;
                    INT Following = Side + 1 == 3 ? 0 : Side + 1;
                    Edge.Set(Triangle.Vertices[Side], Triangle.Vertices[Following],
                        Triangle.Neighbors[Side] == -1, Way(i));
                    Edges.AddItem(Edge);
                }
            }
        }
    }

    Outline.Add(Edges.Num());
    for (INT j = 0; j < Edges.Num(); j++)
        Outline(j) = &Edges(j);

    for (INT n = 1; n < Outline.Num(); n++) {
        FNavEdge *Last = Outline(n - 1);
        for (INT m = n; m < Outline.Num(); m++) {
            if (Last->Join(*Outline(m))) {
                if (m != n) {
                    FNavEdge *Temp = Outline(n);
                    Outline(n) = Outline(m);
                    Outline(m) = Temp;
                }
                break;
            }
        }
    }
}

// UENavMesh::StraightenWay: turns a way over triangles into a line of points that cuts the corners
// where nothing stands in between. Returns the length of the line. The name is invented.
FLOAT UENavMesh::StraightenWay(const FVector &Start, const FVector &End, TArray<INT> &Way,
    TArray<FVector> &Points)
{
    Points.Reset();
    check(1);
    UBOOL bStartOutside = 0;
    UBOOL bEndOutside = 0;
    if (Way.Num() == 0) {
        Points.AddItem(Start);
        Points.AddItem(End);
        return (End - Start).Size();
    }

    FVector StartPoint;
    if (!FindPointOnTriangle(Start, Way(0), StartPoint))
        bStartOutside = 1;
    FVector EndPoint;
    if (!FindPointOnTriangle(End, Way.Last(), EndPoint))
        bEndOutside = 1;

    TArray<FNavEdge *> Outline;
    TArray<FNavEdge> Edges;
    GetOutline(Way, Outline, Edges);

    // The sides at whose first vertex the border turns inwards.
    TArray<FNavEdge *> Corners;
    for (INT i = 0; i < Outline.Num(); i++) {
        FNavEdge &Edge = *Outline(i);
        FNavEdge &Previous = i >= 1 ? *Outline(i - 1) : *Outline(Outline.Num() - 1);
        if (Edge.bBorder || Previous.bBorder) {
            const FVector &A = Vertices(Previous.VertexA);
            const FVector &B = Vertices(Edge.VertexA);
            const FVector &C = Vertices(Edge.VertexB);
            if (SideOfLine(A, B, C) > 0.f) {
                FVector DirA = B - A;
                FVector DirB = C - B;
                DirA.Z = 0.f;
                DirA.Normalize();
                DirB.Z = 0.f;
                DirB.Normalize();
                // FAKEMATCH: DirB | DirA. Only this order of the products gives retail's loads.
                if (appAbs(DirA.Y * DirB.Y + DirA.X * DirB.X + DirB.Z * DirA.Z) < 0.985f)
                    Corners.AddItem(&Edge);
            }
        }
    }

    TArray<FVector> Line;
    TArray<INT> LineTriangles;
    TArray<bool> bUsed;
    TArray<INT> LineVertices;
    Line.AddItem(StartPoint);
    LineTriangles.AddItem(Way(0));
    bUsed.AddZeroed(Corners.Num());
    LineVertices.AddItem(-1);
    for (INT w = 0; w < Way.Num(); w++) {
        for (INT j = 0; j < Corners.Num(); j++) {
            const FNavTriangle &Triangle = Triangles(Way(w));
            if (!bUsed(j)) {
                INT Vertex = Corners(j)->VertexA;
                if (Vertex == Triangle.Vertices[0] || Vertex == Triangle.Vertices[1]
                    || Vertex == Triangle.Vertices[2]) {
                    Line.AddItem(Vertices(Vertex));
                    LineTriangles.AddItem(Way(w));
                    LineVertices.AddItem(Vertex);
                    bUsed(j) = true;
                }
            }
        }
    }
    Line.AddItem(EndPoint);
    LineTriangles.AddItem(Way.Last());
    LineVertices.AddItem(-1);

    TArray<FVector> Segment;
    Segment.Add(4);
    Points.AddItem(Line(0));
    FNavEdge Step(0, 1);
    FNavEdge Border(2, 3);
    INT LastGood = 0;
    INT Anchor = 0;
    for (INT p = 1; p < Line.Num(); p++) {
        Segment(0) = Line(Anchor);
        Segment(1) = Line(p);
        INT Ends[2];
        Ends[0] = LineVertices(Anchor);
        Ends[1] = LineVertices(p);
        INT TriangleFrom = LineTriangles(Anchor);
        INT TriangleTo = LineTriangles(p);
        INT First = 0;
        while (Edges(First).Triangle != TriangleFrom)
            First++;
        INT Last = First;
        while (Edges(Last).Triangle != TriangleTo)
            Last++;
        Last++;
        while (Last < Edges.Num() && Edges(Last).Triangle == TriangleTo)
            Last++;

        bool bBlocked = false;
        for (INT e = First; e < Last; e++) {
            if (Ends[0] == Edges(e).VertexA || Ends[1] == Edges(e).VertexA) {
                const FVector &A = Vertices(Edges(e).VertexA);
                const FVector &B = Vertices(Edges(e).VertexB);
                if (SideOfLine(A, B, Segment(1)) < 0.f) {
                    bBlocked = true;
                    break;
                }
            } else if (Ends[0] == Edges(e).VertexB || Ends[1] == Edges(e).VertexB) {
                const FVector &A = Vertices(Edges(e).VertexA);
                const FVector &B = Vertices(Edges(e).VertexB);
                if (SideOfLine(A, B, Segment(1)) > 0.f) {
                    bBlocked = true;
                    break;
                }
            } else {
                Segment(2) = Vertices(Edges(e).VertexA);
                Segment(3) = Vertices(Edges(e).VertexB);
                FLOAT PartOfStep;
                FLOAT PartOfBorder;
                if (IntersectLines(Step, PartOfStep, Border, PartOfBorder, Segment)
                    && PartOfBorder >= 0.f && PartOfBorder <= 1.f
                    && PartOfStep >= 0.f && PartOfStep <= 1.f) {
                    bBlocked = true;
                    break;
                }
            }
        }
        if (bBlocked) {
            if (LastGood == Anchor) {
                Points.AddItem(Line(p));
                LastGood = p;
                Anchor = p;
            } else {
                Points.AddItem(Line(LastGood));
                p = LastGood;
                Anchor = LastGood;
            }
        } else {
            LastGood = p;
        }
    }
    Points.AddItem(Line(Line.Num() - 1));
    if (bStartOutside) {
        Points.Insert(0);
        Points(0) = Start;
    }
    if (bEndOutside)
        Points.AddItem(End);

    FLOAT Length = 0.f;
    for (INT q = 1; q < Points.Num(); q++)
        Length += (Points(q) - Points(q - 1)).Size();
    return Length;
}
