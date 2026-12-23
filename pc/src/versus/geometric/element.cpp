// element.cpp -- the geometric elements a player can use: poles, fences, ledges, ladders, pipes
//
// Where an element is, how it is drawn, what it logs, and how it is loaded and saved. Most of the
// ledge's functions serve several kinds: retail folded the copies that came out the same.
#include "element.h"
#include "geometric_canvas.h"
#include "points.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) double __cdecl floor(double Value);

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline INT Round(FLOAT Value) { return (INT)floor(Value + 0.5f); }

void ClosestPointOnSegment(FVector &OutPoint, const FVector &Point, const FVector &Start,
    const FVector &End);
FLOAT PointSegmentDist_52270(const FVector &Start, const FVector &Point, const FVector &End);

// The order of the parameters is what the register use of its caller shows.
INT ClipToBox(FVector &OutStart, FVector &OutEnd, const FVector &Min, const FVector &Max,
    const FVector &Start, const FVector &End);

// The bit of FGeometricElement::Flags that turns an element off. The name is ours.
#define GEF_Disabled 2

// The least height a pole or a pipe is drawn with.
static const FLOAT MinDrawHeight = 150.f;

// FGeometricElement::Log
void FGeometricElement::Log(FOutputDevice *Out)
{
    FString NoSlide(L"NOSLIDE=UNUSED");
    FString NoHoist(L"NOHOIST=UNUSED");
    FString NoGetOut(L"NOGETOUT=UNUSED");
    Out->Logf(L" %s %s %s\r\n", *NoSlide, *NoHoist, *NoGetOut);
}

// FGeometricElement::Enable
void FGeometricElement::Enable()
{
    Flags &= ~GEF_Disabled;
}

// FGeometricElement::IsDisabled
UBOOL FGeometricElement::IsDisabled()
{
    return Flags & GEF_Disabled;
}

// Reads or writes an element by pointer, creating it when the archive loads.
FArchive &operator<<(FArchive &Ar, FGeometricElement *&Element)
{
    INT Kind;

    if (Ar.ArIsLoading) {
        Ar << Kind;
        switch (Kind) {
        case GEO_Pole:
            Element = new FPoleElement;
            break;
        case GEO_Fence:
            Element = new FFenceElement;
            break;
        case GEO_HandOverHand:
            Element = new FHandOverHandElement;
            break;
        case GEO_Ledge:
            Element = new FLedgeElement;
            break;
        case GEO_Ladder:
            Element = new FLadderElement;
            break;
        case GEO_Pipe:
            Element = new FPipeElement;
            break;
        case GEO_ZipLine:
            Element = new FZipLineElement;
            break;
        default:
            return Ar;
        }
    } else {
        Kind = Element->GetKind();
        Ar << Kind;
    }
    Ar << Element->Flags;
    if (Ar.ArVer >= 0xaa)
        Ar << Element->unk_c;
    if (Ar.ArVer >= 0xae)
        Ar << Element->unk_10;
    Element->Serialize(Ar);
    return Ar;
}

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

// FPoleElement::Log
void FPoleElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD POLE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FFenceElement::Draw
void FFenceElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.5f, 0.25f, 0.125f, 0.f));
}

// FFenceElement::Log
void FFenceElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD FENCE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FHandOverHandElement::Draw
void FHandOverHandElement::Draw(FGeometricCanvas *Canvas)
{
    Canvas->DrawLine(this, Start, End, FGeometricColor(0.5f, 0.5f, 0.f, 0.f));
}

// FHandOverHandElement::Log
void FHandOverHandElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD HOH X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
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

// FLedgeElement::Log
void FLedgeElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD LG X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FLedgeElement::IsSame
UBOOL FLedgeElement::IsSame(FGeometricElement *Other)
{
    UBOOL Same = 0;
    if (GetKind() == Other->GetKind()) {
        FLedgeElement *Ledge = (FLedgeElement *)Other;
        Same = PointsAreNear(Start, Ledge->Start, 0.1f) && PointsAreNear(End, Ledge->End, 0.1f);
    }
    return Same;
}

// FLedgeElement::Clip
// Every kind of element uses it: retail folded the copy of the ladders and pipes into this one.
UBOOL FLedgeElement::Clip(FVector &OutMin, FVector &OutMax, const FVector &BoxMin,
    const FVector &BoxMax)
{
    FVector First, Second;
    if (!ClipToBox(First, Second, BoxMin, BoxMax, Start, End))
        return 0;
    OutMin.X = Min(First.X, Second.X);
    OutMin.Y = Min(First.Y, Second.Y);
    OutMin.Z = Min(First.Z, Second.Z);
    OutMax.X = Max(First.X, Second.X);
    OutMax.Y = Max(First.Y, Second.Y);
    OutMax.Z = Max(First.Z, Second.Z);
    return 1;
}

// FLadderElement::FLadderElement
// Not an inline constructor: retail calls it for ladders and for pipes.
FLadderElement::FLadderElement()
{
    Start = GMath_Zero;
    End = GMath_Zero;
    Side = GMath_Zero;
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

// FLadderElement::Log
void FLadderElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD LADDER X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f X3=%f Y3=%f Z3=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z, Side.X, Side.Y, Side.Z);
    FGeometricElement::Log(Out);
}

// FLadderElement::IsSame
UBOOL FLadderElement::IsSame(FGeometricElement *Other)
{
    UBOOL Same = 0;
    if (GetKind() == Other->GetKind()) {
        FLadderElement *Ladder = (FLadderElement *)Other;
        Same = PointsAreNear(Start, Ladder->Start, 0.1f) && PointsAreNear(End, Ladder->End, 0.1f) &&
               PointsAreNear(Side, Ladder->Side, 0.1f);
    }
    return Same;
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

// FPipeElement::Log
void FPipeElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD PIPE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f X3=%f Y3=%f Z3=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z, Side.X, Side.Y, Side.Z);
    FGeometricElement::Log(Out);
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

// FZipLineElement::Log
void FZipLineElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD ZL X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FZipLineElement::GetKind
INT FZipLineElement::GetKind()
{
    return GEO_ZipLine;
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

void Driver_PointsAreNear(const FVector *Points, FLOAT Tolerance, UBOOL *Result)
{
    Result[0] = PointsAreNear(Points[0], Points[1], Tolerance);
    Result[1] = PointsAreNear(Points[2], Points[3], Tolerance);
}

void Escape(void *Address);
void Driver_GeometricElement(FArchive &Ar, FGeometricElement **Elements, INT Count)
{
    for (INT i = 0; i < Count; i++)
        Ar << Elements[i];
    Ar << Elements[Count];
    Escape((void *)&GMath_Zero);
}

void Driver_GeometricElements(FGeometricElement **Elements)
{
    Elements[0] = new FPoleElement;
    Elements[1] = new FFenceElement;
    Elements[2] = new FHandOverHandElement;
    Elements[3] = new FLedgeElement;
    Elements[4] = new FLadderElement;
    Elements[5] = new FPipeElement;
    Elements[6] = new FZipLineElement;
}
