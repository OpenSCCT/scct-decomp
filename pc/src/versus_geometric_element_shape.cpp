// versus_geometric_element_shape.cpp -- where a geometric element is, and how it is drawn
//
// Most of these serve several kinds: retail folded the copies that came out the same.

#define GEOMETRIC_ELEMENT_FROM_POINTS
#include "versus_geometric_element.h"
#include "versus_geometric_canvas.h"
#include "versus_geometric_points.h"

extern const FVector &GMath_UnitZ;

extern "C" __declspec(dllimport) double __cdecl floor(double Value);

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline INT Round(FLOAT Value) { return (INT)floor(Value + 0.5f); }

void ClosestPointOnSegment(FVector &OutPoint, const FVector &Point, const FVector &Start,
    const FVector &End);
FLOAT PointSegmentDist_52270(const FVector &Start, const FVector &Point, const FVector &End);


// The least height a pole or a pipe is drawn with.
static const FLOAT MinDrawHeight = 150.f;

// FPoleElement::FindClosest
void FPoleElement::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    ClosestPointOnSegment(OutPoint, Point, Start, End);
    OutNormal = GMath_UnitZ;
}

// FPoleElement::Draw
// Stands the pole upright over its start first.
void FPoleElement::Draw(FGeometricCanvas *Canvas)
{
    FLOAT Height = Max(End.Z - Start.Z, MinDrawHeight);
    End = Start;
    End.Z += Height;
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.375f, 0.36f, 0.48f, 0.f));
}

// FFenceElement::Draw
void FFenceElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.5f, 0.25f, 0.125f, 0.f));
}

// FHandOverHandElement::Draw
void FHandOverHandElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.5f, 0.5f, 0.f, 0.f));
}

// FLedgeElement::GetPoints
void FLedgeElement::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = 0;
}

// FLedgeElement::Draw
void FLedgeElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.5f, 0.f, 0.5f, 0.f));
}

// FLedgeElement::Serialize
void FLedgeElement::Serialize(FArchive &Ar)
{
    Ar << Start;
    Ar << End;
}

// FLedgeElement::FindClosest
void FLedgeElement::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    ClosestPointOnSegment(OutPoint, Point, Start, End);
    OutNormal = Start - End;
    OutNormal.Z = 0.f;
    OutNormal.Normalize();
}

// FLedgeElement::Touches
// Whether the two elements share an end.
UBOOL FLedgeElement::Touches(FGeometricElement *Other)
{
    FLedgeElement *Ledge = (FLedgeElement *)Other;
    UBOOL bTouches = 0;
    if (PointsAreNear(Start, Ledge->Start, 2.f) || PointsAreNear(Start, Ledge->End, 2.f)
        || PointsAreNear(End, Ledge->Start, 2.f) || PointsAreNear(End, Ledge->End, 2.f))
        bTouches = 1;
    return bTouches;
}

// FLedgeElement::GetBounds
void FLedgeElement::GetBounds(FVector &OutMin, FVector &OutMax)
{
    OutMin.X = Min(Start.X, End.X);
    OutMin.Y = Min(Start.Y, End.Y);
    OutMin.Z = Min(Start.Z, End.Z);
    OutMax.X = Max(Start.X, End.X);
    OutMax.Y = Max(Start.Y, End.Y);
    OutMax.Z = Max(Start.Z, End.Z);
}

// FLedgeElement::Distance
FLOAT FLedgeElement::Distance(const FVector &Point)
{
    return PointSegmentDist_52270(Start, Point, End);
}

// FLedgeElement::GetEnds
void FLedgeElement::GetEnds(FVector &First, FVector &Second)
{
    First = Start;
    Second = End;
}

// FLadderElement::Draw
// Fits the ladder's height to a whole number of rungs first.
void FLadderElement::Draw(FGeometricCanvas *Canvas)
{
    FLOAT Height = End.Z - Start.Z;
    INT Rungs = Round(Height / 64.f);
    if (Rungs <= 3)
        Rungs = 3;
    FLOAT Rest = Height - Rungs * 64.f;
    if (Rest > 0.1f)
        Rungs++;
    else if (Rest < -0.1f)
        Rungs--;
    Rungs = Min(Max(3, Rungs), 46);
    Height = Rungs * 64.f;
    End = Start;
    End.Z += Height;
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.f, 0.5f, 0.5f, 0.f));
    FVector Direction = Side - Start;
    Direction.Z = 0.f;
    Direction = Direction.SafeNormal();
    Direction *= 10.f;
    Side = Start + Direction;
    Canvas->DrawLine(this, Start, Side, FGeometricColor(0.f, 0.5f, 0.5f, 0.f));
}

// FLadderElement::Serialize
void FLadderElement::Serialize(FArchive &Ar)
{
    Ar << Start;
    Ar << End;
    Ar << Side;
}

// FLadderElement::FindClosest
void FLadderElement::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    ClosestPointOnSegment(OutPoint, Point, Start, End);
    OutNormal = Side - Start;
    OutNormal.Normalize();
}

// FLadderElement::GetPoints
void FLadderElement::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = &Side;
}

// FPipeElement::Draw
// Stands the pipe upright over its start first.
void FPipeElement::Draw(FGeometricCanvas *Canvas)
{
    FLOAT Height = Max(End.Z - Start.Z, MinDrawHeight);
    End = Start;
    End.Z += Height;
    FGeometricColor Color(0.f, 0.5f, 0.f, 0.f);
    Canvas->DrawLine(this, Start, End, Color);
    FVector Direction = Side - Start;
    Direction.Z = 0.f;
    Direction = Direction.SafeNormal();
    Direction *= 10.f;
    Side = Start + Direction;
    Canvas->DrawLine(this, Start, Side, Color);
}

// FZipLineElement::Draw
void FZipLineElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.375f, 0.375f, 0.375f, 0.f));
}

// FZipLineElement::FindClosest
// The direction leads down the line.
void FZipLineElement::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    ClosestPointOnSegment(OutPoint, Point, Start, End);
    if (Start.Z < End.Z)
        OutNormal = Start - End;
    else
        OutNormal = End - Start;
    OutNormal.Normalize();
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricElementShapes(FGeometricElement **Elements, const FVector *Points)
{
    Elements[0] = new FPoleElement(Points[0], Points[1]);
    Elements[1] = new FFenceElement(Points[0], Points[1]);
    Elements[2] = new FHandOverHandElement(Points[0], Points[1]);
    Elements[3] = new FLedgeElement(Points[0], Points[1]);
    Elements[4] = new FLadderElement(Points[0], Points[1], Points[2]);
    Elements[5] = new FPipeElement(Points[0], Points[1], Points[2]);
    Elements[6] = new FZipLineElement(Points[0], Points[1]);
}
