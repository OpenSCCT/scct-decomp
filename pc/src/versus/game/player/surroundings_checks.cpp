// surroundings_checks.cpp -- can the player leave a ledge or grab one with the arms

#include "splayer_moves.h"

// The distance of a point to a line, and the nearest point of the line.
FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Start,
                      const FVector &End);

// SBase.SPlayerController.TestTopLedge
void ASPlayerController::execTestTopLedge(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bQuick);
    P_FINISH;
    INT Type = 0;
    if (SBPawn)
        Type = SBPawn->CheckLedgeGrab(bQuick != 0);
    *(INT *)Result = Type;
}

// SBase.SPlayerController.bTestGrabLedgeGeo
void ASPlayerController::execbTestGrabLedgeGeo(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UBOOL bCanGrab = 0;
    if (SBPawn) {
        FGeometricElement *Current = 0;
        FGeometricElement *Next = 0;
        FVector OldArmsZone = SBPawn->m_CurrentArmsZone;
        SBPawn->m_CurrentArmsZone = FVector(37.f, 0.f, 210.f);
        SBPawn->FindClimbables(Current, Next);
        SBPawn->m_CurrentArmsZone = OldArmsZone;
        FGeometricElement *Ledge;
        if (((Ledge = Current) != 0 && Ledge->GetKind() == GEO_Ledge)
            || ((Ledge = Next) != 0 && Ledge->GetKind() == GEO_Ledge)) {
            FLOAT Height = (FLOAT)fabs(SBPawn->ZipP1.Z - ((FLedgeElement *)Ledge)->Start.Z);
            if (Height > 90.f && Height < 102.f) {
                FVector First, Second;
                PointDistToLine(First, SBPawn->Location, SBPawn->ZipP1, SBPawn->ZipP2);
                PointDistToLine(Second, SBPawn->Location, ((FLedgeElement *)Ledge)->Start,
                    ((FLedgeElement *)Ledge)->End);
                FLOAT X = First.X - Second.X;
                FLOAT Y = First.Y - Second.Y;
                if (X * X + Y * Y < 100.f) {
                    FLOAT T;
                    FCoords Coords = GMath.UnitCoords / Pawn->Rotation;
                    FVector Point = Location - Coords.YAxis * 20.f;
                    PointSegmentDist(((FLedgeElement *)Ledge)->Start, ((FLedgeElement *)Ledge)->End,
                        Point, T);
                    if (T > 0.f && T < 1.f) {
                        Point = Location + Coords.YAxis * 20.f;
                        PointSegmentDist(((FLedgeElement *)Ledge)->Start,
                            ((FLedgeElement *)Ledge)->End, Point, T);
                        if (T > 0.f && T < 1.f)
                            bCanGrab = 1;
                    }
                }
            }
        }
    }
    *(UBOOL *)Result = bCanGrab;
}

// Is there room to climb over the top of the ladder? iCanUncrouch says whether the player can stand
// there. False when the way up is blocked. Name invented.
bool ASPlayerController::TestTopLadder(INT &iCanUncrouch)
{
    FCoords Coords = GMath.UnitCoords / Pawn->Rotation;
    FCheckResult Hit;
    Hit.Time = 1.f;
    FLOAT Up, Ahead;
    if (SPawnType == SPAWNOFFENSE) {
        Up = 192.f;
        Ahead = 73.9f;
    } else {
        Up = 196.f;
        Ahead = 68.8f;
    }
    FVector Start, End;
    APawn *Climber = Pawn;
    Start.X = Climber->Location.X;
    Start.Y = Climber->Location.Y;
    Start.Z = Climber->Location.Z;
    End.X = Climber->Location.X;
    End.Y = Climber->Location.Y;
    End.Z = Pawn->Location.Z;
    End.Z += Up;
    FVector Extent(35.f, 35.f, 87.5f);
    XLevel->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
    if (Hit.Time == 1.f) {
        Start = End + Coords.XAxis * Ahead;
        XLevel->SingleLineCheck(Hit, Pawn, Start, End, 0x243, Extent);
        if (Hit.Time == 1.f) {
            End = Start;
            Start.Z -= 20.f;
            End.Z += 79.5f;
            Extent.Z = 8.f;
            XLevel->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.f)
                iCanUncrouch = 1;
            else
                iCanUncrouch = 0;
            return true;
        }
    }
    return false;
}

// SBase.SPlayerController.bTestTopLadder
void ASPlayerController::execbTestTopLadder(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(iCanUncrouch);
    P_FINISH;
    *(UBOOL *)Result = TestTopLadder(iCanUncrouch);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_LedgeTests()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execTestTopLedge);
    EscapeNative(&ASPlayerController::execbTestGrabLedgeGeo);
    EscapeNative(&ASPlayerController::execbTestTopLadder);
}

// Never a unit of its own: the callers take the register conventions the link gives them from these
// bodies.

// The link reads the functions below as context. Other sources record them.

// The distance of a point to a line, and the nearest point of the line (recorded elsewhere).
__declspec(noinline) FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point,
                                          const FVector &Start, const FVector &End)
{
    FVector Offset = Point - Start;
    FVector Line = End - Start;
    FVector Projected = Line * ((Line | Offset) / Line.SizeSquared());
    OutClosest = Projected + Start;
    Offset = Offset - Projected;
    return Offset.Size();
}
