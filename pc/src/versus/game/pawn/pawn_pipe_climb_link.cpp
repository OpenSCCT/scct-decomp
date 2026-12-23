// pawn_pipe_climb_link.cpp -- what the pawn physics on upright pipes calls, linked in as
// context
//
// Each body follows the recorded unit of that function (script/script_event_thunks.cpp,
// game/pawn/pawn_events.cpp, math/distance.cpp and game/pawn/sbase_pawn_pipe_top.cpp), which
// declare their own classes. Never a unit.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "pawn_pipe_climb_layout.h"

struct ASPlayerController_eventTopPipe_Parms {
    UBOOL bLeft;
};

void ASPlayerController::eventTopPipe(UBOOL bLeft)
{
    ASPlayerController_eventTopPipe_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

struct ASPlayerController_eventTopPipeCrouch_Parms {
    UBOOL bLeft;
};

void ASPlayerController::eventTopPipeCrouch(UBOOL bLeft)
{
    ASPlayerController_eventTopPipeCrouch_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipeCrouch, 0), &Parms, 0);
}

void ASPlayerController::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

void ASPlayerController::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// 0x52350
FLOAT PointLineDist(const FVector &Point, const FVector &Start,
                                         const FVector &End)
{
    FVector Delta = Point - Start;
    FVector Dir = End - Start;
    FLOAT T = (Dir | Delta) / Dir.SizeSquared();
    Delta -= Dir * T;
    return Delta.Size();
}

// 0x1e2f70
BYTE ASBasePawn::CheckPipeTop(BYTE bLeft, FLOAT Up, BYTE bCrouched)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    FVector Start, End, Extent;
    FLOAT Forward, Height;
    Extent = FVector(35.f, 35.f, 87.5f);
    if (bCrouched) {
        Extent.Z = CrouchHeight;
        Forward = 92.7f;
        Height = 156.9f;
    } else {
        Forward = 79.4f;
        Height = 191.5f;
    }
    Start = Location;
    Start.Z += Up;
    FCoords Coords = GMath.UnitCoords / Rotation;
    BYTE Result = 0;
    End = Start
        + FVector(Coords.YAxis.X * 30.f, Coords.YAxis.Y * 30.f, Coords.YAxis.Z * 30.f);
    XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
    if (Hit.Time == 1.f) {
        Start = End;
        Start.Z += Height;
        XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            End = Start + Coords.YAxis * 15.f;
            XLevel->SingleLineCheck(Hit, this, End, Start, 0x2df, Extent);
            if (Hit.Time == 1.f) {
                Start = End + Coords.XAxis * Forward;
                XLevel->SingleLineCheck(Hit, this, Start, End, 0x2df, Extent);
                if (Hit.Time == 1.f)
                    Result = 1;
            }
        }
    }
    return Result;
}
