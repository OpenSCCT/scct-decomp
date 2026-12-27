// sbase_pawn_hoist_type.cpp -- how a pawn can get up on a ledge it hangs from

#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "../objects/ledge_types.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)

FLOAT PointSegmentDist(const FVector &Start, const FVector &End, const FVector &Point, FLOAT &T);

// ASBasePawn::GetHoistType: 0 when the pawn cannot get up, 2 when it can stand up to the ledge,
// 3 when there is also room above it, 4 when a second ledge lies between.
// guess: the meaning of the results is read from the boxes traced. Name invented.
INT ASBasePawn::GetHoistType(FGeometricElement *Ledge, FVector Start, FRotator Facing,
                             UBOOL bThroughPawns)
{
    FCheckResult Hit;
    Hit.Time = 1.0f;
    DWORD TraceFlags = bThroughPawns ? 0x286 : 0x287;
    if (!Ledge)
        return 0;

    FCoords Coords = GMath.UnitCoords / Facing;
    FVector LedgeStart = ((FLedgeElement *)Ledge)->Start;
    FVector LedgeEnd = ((FLedgeElement *)Ledge)->End;
    FVector Extent;
    Extent = FVector(35.0f, 35.0f, 87.5f);
    Extent.Z = CrouchHeight;
    m_CurrentArmsRadius = 150.0f;

    INT Type = 0;
    FVector From, To;
    From = Start;
    From.Z -= ((AActor *)Class->GetDefaultObject())->CollisionHeight - CrouchHeight;
    To = From;
    To.Z += 206.1f;
    GetLevel()->SingleLineCheck(Hit, this, To, From, TraceFlags, Extent);
    if (Hit.Time == 1.0f) {
        From = To + Coords.XAxis * 75.7f + Coords.YAxis * 0.0f;
        GetLevel()->SingleLineCheck(Hit, this, From, To, TraceFlags, Extent);
        if (Hit.Time == 1.0f) {
            Type = 2;
            From = Start;
            From.Z += m_LedgeGrabArmsZone.Z + 45.0f;
            Extent.Z = 44.0f;
            To = From + Coords.XAxis * 95.0f;
            GetLevel()->SingleLineCheck(Hit, this, To, From, TraceFlags, Extent);
            if (Hit.Time == 1.0f) {
                From = Start + Coords.XAxis * 95.0f;
                From.Z += m_LedgeGrabArmsZone.Z + 45.0f;
                To = Start + Coords.XAxis * 95.0f;
                To.Z += 78.0f;
                GetLevel()->SingleLineCheck(Hit, this, To, From, TraceFlags, Extent);
                if (Hit.Time == 1.0f)
                    Type = 3;
            }
        }
    }
    if (!Type) {
        FGeometricElement *Current = 0;
        FGeometricElement *Next = 0;
        FVector ArmsZone = m_CurrentArmsZone;
        m_CurrentArmsZone = FVector(0.0f, 0.0f,
                                    512.0f - ((AActor *)Class->GetDefaultObject())->CollisionHeight + 96.0f);
        FindClimbables(Current, Next);
        m_CurrentArmsZone = ArmsZone;

        FGeometricElement *Upper = Current;
        if ((Upper && Upper->GetKind() == GE_Ledge)
            || ((Upper = Next) != 0 && Upper->GetKind() == GE_Ledge)) {
            FLOAT Height = fabs(LedgeStart.Z - ((FLedgeElement *)Upper)->Start.Z);
            if (Height > 90.0f && Height < 102.0f) {
                FLOAT T;
                FVector Point = Start - Coords.YAxis * 20.0f;
                PointSegmentDist(((FLedgeElement *)Upper)->Start, ((FLedgeElement *)Upper)->End,
                    Point, T);
                if (T > 0.0f && T < 1.0f) {
                    Point = Start + Coords.YAxis * 75.0f;
                    PointSegmentDist(LedgeStart, LedgeEnd, Point, T);
                    if (T > 0.0f && T < 1.0f) {
                        From = Start;
                        To = Start;
                        To.Z = CrouchHeight * 2.0f + 2.0f + ((FLedgeElement *)Upper)->Start.Z
                            - CollisionHeight;
                        Extent.Z = CollisionHeight;
                        GetLevel()->SingleLineCheck(Hit, this, To, From, TraceFlags, Extent);
                        if (Hit.Time == 1.0f) {
                            From = To;
                            From += Coords.YAxis * (75.0f - CollisionRadius);
                            GetLevel()->SingleLineCheck(Hit, this, From, To, TraceFlags, Extent);
                            if (Hit.Time == 1.0f) {
                                Extent.Z = CrouchHeight;
                                To.Z += CollisionHeight - CrouchHeight;
                                From = To;
                                From += Coords.XAxis * 95.0f;
                                GetLevel()->SingleLineCheck(Hit, this, From, To, TraceFlags,
                                                            Extent);
                                if (Hit.Time == 1.0f) {
                                    To = From;
                                    To.Z = Start.Z + 173.0f;
                                    GetLevel()->SingleLineCheck(Hit, this, To, From, TraceFlags,
                                                                Extent);
                                    if (Hit.Time == 1.0f)
                                        Type = 4;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return Type;
}

// The link reads the functions below as context. Other sources record them.

// The distance of a point to a segment; T is where on the segment the nearest point lies.
__declspec(noinline) FLOAT PointSegmentDist(const FVector &Start, const FVector &End,
                                            const FVector &Point, FLOAT &T)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT Dot = Dir | Delta;
    T = Dot;
    if (Dot > 0.0f) {
        if (Dot >= Dir.SizeSquared()) {
            T = 1.0f;
            Delta = Delta - Dir;
        } else {
            T = Dot / Dir.SizeSquared();
            Delta = Delta - Dir * T;
        }
    } else {
        T = 0.0f;
    }
    return Delta.Size();
}

// FCoords::operator/ (recorded elsewhere).
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}
