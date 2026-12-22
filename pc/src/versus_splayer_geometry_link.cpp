// versus_splayer_geometry_link.cpp -- Core math and level queries, linked in as context
//
// Never a unit of its own: the player controller's checks take the register conventions the link
// gives them from these bodies. The executable names none of the math functions and helpers here;
// their names and those of their parameters are ours or follow common usage for this engine. The
// event functions are named after the script events they send.
#include "versus_splayer_geometry.h"

extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(atan2)

#define PI 3.1415926535897932f

__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f) {
        return GMath_Zero;
    }
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * 65535.f / (2.f * PI));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * 65535.f / (2.f * PI));
    R.Roll = 0;
    return R;
}

extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = Origin.TransformPointBy(Other);
    XAxis = XAxis.TransformVectorBy(Other);
    YAxis = YAxis.TransformVectorBy(Other);
    ZAxis = ZAxis.TransformVectorBy(Other);
    return *this;
}

FCoords &FCoords::operator*=(const FVector &Point)
{
    Origin = Origin - Point;
    return *this;
}

__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;

    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, S, 0.f), FVector(-S, C, 0.f), GMath_UnitZ);

    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, S), GMath_UnitY, FVector(-S, 0.f, C));

    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, -S), FVector(0.f, S, C));

    return *this;
}

__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

__declspec(noinline) void ClosestPointOnSegment(FVector &OutClosest, const FVector &Point,
                                               const FVector &Start, const FVector &End)
{
    FVector StartToPoint = Point - Start;
    FVector Segment = End - Start;
    FLOAT Dot = Segment | StartToPoint;
    if (Dot > 0.f) {
        FLOAT LengthSquared = Segment.SizeSquared();
        if (Dot >= LengthSquared) {
            OutClosest = End;
        } else {
            OutClosest = Segment * (Dot / LengthSquared) + Start;
        }
    } else {
        OutClosest = Start;
    }
}

__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                          const FVector &LinePoint, const FVector &Origin)
{
    FVector Offset = Point - Origin;
    FVector Line = LinePoint - Origin;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Origin;
    Offset -= Projected;
    return Offset.Size();
}

// A node of the search tree.
class FGeometricNode {
public:
    virtual ~FGeometricNode();
    virtual void Find(FGeometricResults *Results, const FVector &Min, const FVector &Max) = 0;
};

__declspec(noinline) UBOOL GetBoxOverlap(FVector &OutMin, FVector &OutMax, const FVector &MinA,
                                         const FVector &MaxA, const FVector &MinB,
                                         const FVector &MaxB)
{
    if (MinB.X >= MaxA.X || MaxB.X <= MinA.X || MinB.Y >= MaxA.Y || MaxB.Y <= MinA.Y
        || MinB.Z >= MaxA.Z || MaxB.Z <= MinA.Z) {
        return 0;
    }
    OutMax.X = Min(MaxB.X, MaxA.X);
    OutMax.Y = Min(MaxB.Y, MaxA.Y);
    OutMax.Z = Min(MaxB.Z, MaxA.Z);
    OutMin.X = Max(MinB.X, MinA.X);
    OutMin.Y = Max(MinB.Y, MinA.Y);
    OutMin.Z = Max(MinB.Z, MinA.Z);
    return 1;
}

__declspec(noinline) void FGeometricIndex::Collect(const FVector &BoxMin, const FVector &BoxMax,
                                                   TArray<FGeometricElement *> &Out)
{
    FGeometricNode *Node = Root;
    if (!Node) {
        return;
    }
    FVector OverlapMin, OverlapMax;
    Found.Last = Found.First;
    if (GetBoxOverlap(OverlapMin, OverlapMax, Min, Max, BoxMin, BoxMax)) {
        Node->Find((FGeometricResults *)this, OverlapMin, OverlapMax);
    }
    for (FGeometricElement **Each = Found.First; Each != Found.Last; Each++) {
        FGeometricElement *Element = *Each;
        if (!Element->unk_10 || (*KindMask & Element->unk_10)) {
            INT Index = Out.Add(1, sizeof(FGeometricElement *));
            Out(Index) = Element;
        }
    }
}

__declspec(noinline) TArray<FGeometricElement *> &ULevel::GetElements(
    const FVector &Min, const FVector &Max, FLOAT Unused)
{
    FoundElements.Empty();
    GeometricIndex.Collect(Min, Max, FoundElements);
    return FoundElements;
}

struct FPlacementParms {
    FVector Position;
    FRotator Facing;
};

// The script functions the checks call.
__declspec(noinline) void ASPlayerController::eventFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_FeetLedge, 0), 0, 0);
}

__declspec(noinline) void ASPlayerController::eventTopLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_TopLadder, 0), 0, 0);
}

__declspec(noinline) void ASPlayerController::eventTopPipe(INT Side)
{
    struct {
        INT Side;
    } Parms;
    Parms.Side = Side;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

__declspec(noinline) void ASPlayerController::eventNarrowLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_NarrowLadder, 0), 0, 0);
}

__declspec(noinline) void ASPlayerController::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

__declspec(noinline) void ASPlayerController::eventPipe(FVector Position, FRotator Facing)
{
    FPlacementParms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

__declspec(noinline) void ASPlayerController::eventZipLine(FVector Position, FRotator Facing)
{
    FPlacementParms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}
