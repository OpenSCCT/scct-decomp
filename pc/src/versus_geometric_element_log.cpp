// versus_geometric_element_log.cpp -- the lines geometric elements log, and their comparison
//
// The base class writes the end of every line. Each kind writes its own points first.

#include "versus_geometric_element.h"

class FString {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

static inline FLOAT Abs(FLOAT Value)
{
    return Value >= 0.f ? Value : -Value;
}

// Whether two points lie within a tolerance on every axis.
UBOOL PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance)
{
    if (Abs(A.X - B.X) >= Tolerance)
        return 0;
    if (Abs(A.Y - B.Y) >= Tolerance)
        return 0;
    if (Abs(A.Z - B.Z) >= Tolerance)
        return 0;
    return 1;
}

// FGeometricElement::Log
void FGeometricElement::Log(FOutputDevice *Out)
{
    FString NoSlide(L"NOSLIDE=UNUSED");
    FString NoHoist(L"NOHOIST=UNUSED");
    FString NoGetOut(L"NOGETOUT=UNUSED");
    Out->Logf(L" %s %s %s\r\n", *NoSlide, *NoHoist, *NoGetOut);
}

// FPoleElement::Log
void FPoleElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD POLE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FFenceElement::Log
void FFenceElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD FENCE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FHandOverHandElement::Log
void FHandOverHandElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD HOH X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FLedgeElement::Log
void FLedgeElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD LG X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z);
    FGeometricElement::Log(Out);
}

// FLadderElement::Log
void FLadderElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD LADDER X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f X3=%f Y3=%f Z3=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z, Side.X, Side.Y, Side.Z);
    FGeometricElement::Log(Out);
}

// FPipeElement::Log
void FPipeElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD PIPE X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f X3=%f Y3=%f Z3=%f",
              Start.X, Start.Y, Start.Z, End.X, End.Y, End.Z, Side.X, Side.Y, Side.Z);
    FGeometricElement::Log(Out);
}

// FZipLineElement::Log
void FZipLineElement::Log(FOutputDevice *Out)
{
    Out->Logf(L"    GE ADD ZL X1=%f Y1=%f Z1=%f X2=%f Y2=%f Z2=%f",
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

// Scaffolding for the link, not part of the unit.
void Driver_PointsAreNear(const FVector *Points, FLOAT Tolerance, UBOOL *Result)
{
    Result[0] = PointsAreNear(Points[0], Points[1], Tolerance);
    Result[1] = PointsAreNear(Points[2], Points[3], Tolerance);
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
