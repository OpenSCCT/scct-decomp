// versus_splayercontroller_room_checks.cpp -- room beside the ladder or the pipe a player holds
#include "versus_sbase_launchers_layout.h"

enum { TRACE_Room = 0x2df };       // the flags of the traces, name invented

// SBase.SPlayerController.CheckRoomToChangeSideLadder: room to swing to the back of a ladder,
// around its left or right side
void ASPlayerController::execCheckRoomToChangeSideLadder(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bToLeft);
    P_FINISH;
    *(UBOOL *)Result = 0;

    FCoords View = GMath.UnitCoords / Pawn->Rotation;
    FCheckResult Hit;
    Hit.Time = 1.0f;
    FVector Start = Pawn->Location - View.XAxis * 2.0f;
    FVector End = Start + (bToLeft ? -View.YAxis * 70.0f : View.YAxis * 70.0f);
    FVector Extent(35.0f, 35.0f, 87.5f);
    GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Room, Extent);
    if (Hit.Time == 1.0f) {
        Start = End + View.XAxis * (SBPawn->m_NarrowLadderArmsZone.X * 2.0f + 4.0f);
        GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, TRACE_Room, Extent);
        if (Hit.Time == 1.0f) {
            End = Pawn->Location + View.XAxis * (SBPawn->m_NarrowLadderArmsZone.X * 2.0f + 4.0f);
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Room, Extent);
            if (Hit.Time == 1.0f)
                *(UBOOL *)Result = 1;
        }
    }
}

// SBase.SPlayerController.CheckRoomToChangePipeV: the same for a vertical pipe
void ASPlayerController::execCheckRoomToChangePipeV(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bToLeft);
    P_FINISH;
    *(UBOOL *)Result = 0;

    FCoords View = GMath.UnitCoords / Pawn->Rotation;
    FCheckResult Hit;
    Hit.Time = 1.0f;
    FVector Start = Pawn->Location;
    FVector End = Start + (bToLeft ? -View.YAxis * (SBPawn->m_PipeArmsZone.X + 8.0f)
                                   : View.YAxis * (SBPawn->m_PipeArmsZone.X + 8.0f));
    FVector Extent(35.0f, 35.0f, 87.5f);
    GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Room, Extent);
    if (Hit.Time == 1.0f) {
        Start = End + View.XAxis * (SBPawn->m_PipeArmsZone.X * 2.0f + 16.0f);
        GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, TRACE_Room, Extent);
        if (Hit.Time == 1.0f) {
            End = Pawn->Location + View.XAxis * (SBPawn->m_PipeArmsZone.X * 2.0f + 16.0f);
            GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Room, Extent);
            if (Hit.Time == 1.0f)
                *(UBOOL *)Result = 1;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_RoomChecks()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckRoomToChangeSideLadder);
    EscapeNative(&ASPlayerController::execCheckRoomToChangePipeV);
}
