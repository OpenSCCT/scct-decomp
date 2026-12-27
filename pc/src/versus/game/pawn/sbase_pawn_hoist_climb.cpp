// sbase_pawn_hoist_climb.cpp -- how an SBasePawn could climb a ledge from a place below it

#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#include "../objects/ledge_types.h"
#include "../gadgets/items_layout.h"
#include "../../math/core_math.h"
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line

// ASBasePawn::FindHoistClimbType: 0 when a pawn at Start that faces Direction cannot climb the
// ledge. 1 and 2 when it has to stay low on it or can stand on it, 3 and 4 the same when the space
// above Start is free as well.
// guess: the meaning of the results is read from the boxes traced.
BYTE ASBasePawn::FindHoistClimbType(FGeometricElement *Ledge, FVector Start, FVector Direction,
                                    UBOOL bThroughPawns, UBOOL bQuickCheck)
{
    FVector Extent(((AActor *)GetClass()->GetDefaultObject())->CollisionRadius,
                   ((AActor *)GetClass()->GetDefaultObject())->CollisionRadius,
                   ((AActor *)GetClass()->GetDefaultObject())->CollisionHeight);
    FCheckResult Hit;
    Hit.Actor = 0;
    Hit.Time = 1.0f;
    FVector Low = Start;
    FVector High = Start + GMath_UnitZ * 456.0f;

    FVector FloorExtent(Extent.X, Extent.Y, 5.0f);
    if (GetLevel()->SingleLineCheck(Hit, this, Start - GMath_UnitZ * 97.0f,
                                    Start - GMath_UnitZ * 83.0f, 0x286, FloorExtent))
        return 0;

    if (!bThroughPawns) {
        if (!GetLevel()->SingleLineCheck(Hit, this, Start + Direction * 126.0f, Start, 0x287,
                                         Extent) && Hit.Actor
            && !Hit.Actor->IsA(ASPawnAttaque::StaticClass()))
            return 0;
    } else if (!GetLevel()->SingleLineCheck(Hit, this, Start + Direction * 126.0f, Start, 0x286,
                                            Extent)) {
        return 0;
    }

    GetLevel()->SingleLineCheck(Hit, this, Low - GMath_UnitZ * 10.0f, High, 0x286, Extent);
    if (!(Hit.Time >= 0.96))
        return 0;
    if (!GetLevel()->SingleLineCheck(Hit, this, High - GMath_UnitZ * 10.0f, Low, 0x286, Extent))
        return 0;

    BYTE Type;
    if (Physics == PHYS_Ledge) {
        if (bQuickCheck) {
            FGeometricElement *Current = 0;
            FGeometricElement *Next = 0;
            m_CurrentArmsRadius = 40.0f;
            FVector ArmsZone = m_CurrentArmsZone;
            m_CurrentArmsZone = FVector(37.0f, 0.0f, 210.0f);
            FindClimbables(Current, Next);
            m_CurrentArmsZone = ArmsZone;
            if (Current && Current->GetKind() == GE_Ledge)
                Type = 3;
            else if (Next && Next->GetKind() == GE_Ledge)
                Type = 3;
            else
                Type = 1;
        } else {
            Type = CheckLedgeGrab(0);
        }
    } else {
        if (!Ledge)
            return 0;
        FVector Grab = Start - Direction * 8.0f;
        Grab.Z = ((FLedgeElement *)Ledge)->Start.Z - m_LedgeGrabArmsZone.Z;
        Type = GetHoistType(Ledge, Grab, (-Direction).Rotation(), bThroughPawns);
    }

    if (Type >= 3) {
        High = Start;
        Low = Start - Direction * 75.0f;
        if (GetLevel()->SingleLineCheck(Hit, this, Low + 69.0f * GMath_UnitZ,
                                        High + 69.0f * GMath_UnitZ, 0x286,
                                        FVector(35.0f, 35.0f, 15.0f))
            && GetLevel()->SingleLineCheck(Hit, this, Low + 230.0f * GMath_UnitZ,
                                           High + 230.0f * GMath_UnitZ, 0x286,
                                           FVector(35.0f, 35.0f, 15.0f))
            && GetLevel()->SingleLineCheck(Hit, this, Low + 345.0f * GMath_UnitZ,
                                           High + 345.0f * GMath_UnitZ, 0x286,
                                           FVector(35.0f, 35.0f, 15.0f)))
            return 4;
        return 2;
    }
    if (Type >= 1) {
        High = Start;
        Low = Start - Direction * 75.0f;
        if (GetLevel()->SingleLineCheck(Hit, this, Low + 69.0f * GMath_UnitZ,
                                        High + 69.0f * GMath_UnitZ, 0x286,
                                        FVector(35.0f, 35.0f, 15.0f))
            && GetLevel()->SingleLineCheck(Hit, this, Low + 230.0f * GMath_UnitZ,
                                           High + 230.0f * GMath_UnitZ, 0x286,
                                           FVector(35.0f, 35.0f, 15.0f))
            && GetLevel()->SingleLineCheck(Hit, this, Low + 345.0f * GMath_UnitZ,
                                           High + 345.0f * GMath_UnitZ, 0x286,
                                           FVector(35.0f, 35.0f, 15.0f)))
            return 3;
        return 1;
    }
    return 0;
}

// The link reads the functions below as context. Other sources record them.

// operator*
__declspec(noinline) inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// Keeps the function in the object.
FVector (*GVectorScale)(FLOAT, const FVector &) = operator*;

extern "C" double atan2(double, double);

// FVector::Rotation: the pitch and yaw a vector points at.
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)((FLOAT)atan2(Y, X) * 10430.378f);
    Result.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * 10430.378f);
    Result.Roll = 0;
    return Result;
}
