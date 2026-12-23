// sbase_pawn_ledge_grab.cpp -- what an SBasePawn can do at the top of a ledge
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

extern "C" double fabs(double);

// ASBasePawn::CheckLedgeGrab: says how the pawn can leave the ledge it hangs from: 0 not at all,
// 1 standing up on it, 2 crouched, 3 over a low ceiling, 4 by a second ledge close above it.
// Mode 0 makes every test; another mode only looks for room to crouch.
// guess: the meaning of the four results is read from the boxes traced.
INT ASBasePawn::CheckLedgeGrab(BYTE Mode)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    INT Result = 0;
    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector Start, End, Extent;
    Start = Location;
    End = Location;
    End.Z += 210.8f;
    Extent = FVector(35.f, 35.f, 87.5f);

    if (!Mode) {
        XLevel->SingleLineCheck(Hit, this, End, Location, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            Start = End + Coords.XAxis * 57.8f + Coords.YAxis * 0.f;
            XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
            if (Hit.Time == 1.f)
                Result = 1;
        }
    }
    if (Result == 0) {
        Extent.Z = CrouchHeight;
        Start = Location;
        Start.Z -= CollisionHeight - CrouchHeight;
        End = Start;
        End.Z += 206.1f;
        XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            Start = End + Coords.XAxis * 75.7f + Coords.YAxis * 0.f;
            XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
            if (Hit.Time == 1.f)
                Result = 2;
        }
    }
    if (!Mode) {
        if (Result > 0) {
            Start = Location;
            Start.Z += m_LedgeGrabArmsZone.Z + 45.f;
            Extent.Z = 44.f;
            End = Start + Coords.XAxis * 95.f;
            XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.f) {
                Start = Location + Coords.XAxis * 95.f;
                Start.Z += m_LedgeGrabArmsZone.Z + 45.f;
                End = Location + Coords.XAxis * 95.f;
                End.Z += 78.f;
                XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
                if (Hit.Time == 1.f)
                    Result = 3;
            }
        }
        if (Result == 0) {
            FGeometricElement *Current = 0;
            FGeometricElement *Next = 0;
            FVector OldArmsZone = m_CurrentArmsZone;
            m_CurrentArmsZone = FVector(37.f, 0.f, 210.f);
            FindClimbables(Current, Next);
            m_CurrentArmsZone = OldArmsZone;
            FGeometricElement *Ledge;
            if (((Ledge = Current) != 0 && Ledge->GetKind() == GEO_Ledge)
                || ((Ledge = Next) != 0 && Ledge->GetKind() == GEO_Ledge)) {
                FLOAT Height = (FLOAT)fabs(ZipP1.Z - ((FLedgeElement *)Ledge)->Start.Z);
                if (Height > 90.f && Height < 102.f) {
                    FLOAT T;
                    FVector Point = Location - Coords.YAxis * 20.f;
                    PointSegmentDist(((FLedgeElement *)Ledge)->Start, ((FLedgeElement *)Ledge)->End,
                        Point, T);
                    if (T > 0.f && T < 1.f) {
                        Point = Location + Coords.YAxis * 75.f;
                        PointSegmentDist(ZipP1, ZipP2, Point, T);
                        if (T > 0.f && T < 1.f) {
                            Start = Location;
                            End = Location;
                            End.Z = ((FLedgeElement *)Ledge)->Start.Z + CrouchHeight * 2.f + 2.f
                                - CollisionHeight;
                            Extent.Z = CollisionHeight;
                            XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
                            if (Hit.Time == 1.f) {
                                Start = End;
                                Start += Coords.YAxis * (75.f - CollisionRadius);
                                XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                                if (Hit.Time == 1.f) {
                                    Extent.Z = CrouchHeight;
                                    End.Z += CollisionHeight - CrouchHeight;
                                    Start = End;
                                    Start += Coords.XAxis * 95.f;
                                    XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                                    if (Hit.Time == 1.f) {
                                        End = Start;
                                        End.Z = Location.Z + 173.f;
                                        XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df,
                                                                Extent);
                                        if (Hit.Time == 1.f)
                                            Result = 4;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return Result;
}
