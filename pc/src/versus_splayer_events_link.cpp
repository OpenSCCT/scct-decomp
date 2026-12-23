// versus_splayer_events_link.cpp -- script events of the player controller, linked in as context
//
// The bodies are those of the recorded units in versus_script_event_move_thunks.cpp and its
// siblings. Those sit on placeholder classes; the callers need them on ASPlayerController, whose
// scripts declare the events. Never a unit.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

struct ASPlayerController_eventScriptMyServerMove_Parms {
    FLOAT   TimeStamp;
    FVector InAccel;
    FVector ClientLoc;
    INT     View;
    BYTE    DiversInfos;
    UBOOL   bSendOldMove;
    BYTE    OldTimeDelta;
    INT     OldAccel;
};

// SBase.SPlayerController.ScriptMyServerMove
void ASPlayerController::eventScriptMyServerMove(FLOAT TimeStamp, FVector InAccel,
                                                 FVector ClientLoc, INT View, BYTE DiversInfos,
                                                 UBOOL bSendOldMove, BYTE OldTimeDelta,
                                                 INT OldAccel)
{
    ASPlayerController_eventScriptMyServerMove_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.InAccel = InAccel;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMove, 0), &Parms, 0);
}

struct ASPlayerController_eventScriptMyShortServerMove_Parms {
    FLOAT   TimeStamp;
    FVector ClientLoc;
    INT     View;
    BYTE    DiversInfos;
    UBOOL   bSendOldMove;
    BYTE    OldTimeDelta;
    INT     OldAccel;
};

// SBase.SPlayerController.ScriptMyShortServerMove
void ASPlayerController::eventScriptMyShortServerMove(FLOAT TimeStamp, FVector ClientLoc, INT View,
                                                      BYTE DiversInfos, UBOOL bSendOldMove,
                                                      BYTE OldTimeDelta, INT OldAccel)
{
    ASPlayerController_eventScriptMyShortServerMove_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortServerMove, 0), &Parms, 0);
}

// SBase.SPlayerController.ScriptMyServerMoveWithPCRot
void ASPlayerController::eventScriptMyServerMoveWithPCRot(FLOAT TimeStamp, FVector ClientLoc,
                                                          INT View, BYTE DiversInfos,
                                                          UBOOL bSendOldMove, BYTE OldTimeDelta,
                                                          INT OldAccel)
{
    ASPlayerController_eventScriptMyShortServerMove_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLoc = ClientLoc;
    Parms.View = View;
    Parms.DiversInfos = DiversInfos;
    Parms.bSendOldMove = bSendOldMove;
    Parms.OldTimeDelta = OldTimeDelta;
    Parms.OldAccel = OldAccel;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMoveWithPCRot, 0), &Parms, 0);
}

struct ASPlayerController_eventScriptUnreliableReplicateBigServerMove_Parms {
    FBigServerMoveStruct BSMToResend;
};

// SBase.SPlayerController.ScriptUnreliableReplicateBigServerMove
void ASPlayerController::eventScriptUnreliableReplicateBigServerMove(
    FBigServerMoveStruct BSMToResend)
{
    ASPlayerController_eventScriptUnreliableReplicateBigServerMove_Parms Parms;
    Parms.BSMToResend = BSMToResend;
    ProcessEvent(FindFunctionChecked(NAME_ScriptUnreliableReplicateBigServerMove, 0), &Parms, 0);
}

struct ASPlayerController_eventScriptMyShortClientAdjustPosition_Parms {
    FLOAT   TimeStamp;
    FLOAT   ClientLocX;
    FLOAT   ClientLocY;
    FLOAT   ClientLocZ;
    AActor *ClientBase;
};

// SBase.SPlayerController.ScriptMyShortClientAdjustPosition
void ASPlayerController::eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
                                                                FLOAT ClientLocY, FLOAT ClientLocZ,
                                                                AActor *ClientBase)
{
    ASPlayerController_eventScriptMyShortClientAdjustPosition_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortClientAdjustPosition, 0), &Parms, 0);
}

struct ASPlayerController_eventScriptMyClientAdjustPosition_Parms {
    FLOAT   TimeStamp;
    FLOAT   ClientLocX;
    FLOAT   ClientLocY;
    FLOAT   ClientLocZ;
    FLOAT   ClientVelX;
    FLOAT   ClientVelY;
    FLOAT   ClientVelZ;
    AActor *ClientBase;
};

// SBase.SPlayerController.ScriptMyClientAdjustPosition
void ASPlayerController::eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
                                                           FLOAT ClientLocY, FLOAT ClientLocZ,
                                                           FLOAT ClientVelX, FLOAT ClientVelY,
                                                           FLOAT ClientVelZ, AActor *ClientBase)
{
    ASPlayerController_eventScriptMyClientAdjustPosition_Parms Parms;
    Parms.TimeStamp = TimeStamp;
    Parms.ClientLocX = ClientLocX;
    Parms.ClientLocY = ClientLocY;
    Parms.ClientLocZ = ClientLocZ;
    Parms.ClientVelX = ClientVelX;
    Parms.ClientVelY = ClientVelY;
    Parms.ClientVelZ = ClientVelZ;
    Parms.ClientBase = ClientBase;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyClientAdjustPosition, 0), &Parms, 0);
}

// SBase.SPlayerController.ReinitPawnBecauseOfDivergences
void ASPlayerController::eventReinitPawnBecauseOfDivergences()
{
    ProcessEvent(FindFunctionChecked(NAME_ReinitPawnBecauseOfDivergences, 0), 0, 0);
}

struct ASPlayerController_eventChangeState_Parms {
    FName NewState;
    FName NewLabel;
    UBOOL bForce;
};

// SBase.SPlayerController.ChangeState. Retail calls it out of line.
__declspec(noinline) void ASPlayerController::eventChangeState(FName NewState, FName NewLabel, UBOOL bForce)
{
    ASPlayerController_eventChangeState_Parms Parms;
    Parms.NewState = NewState;
    Parms.NewLabel = NewLabel;
    Parms.bForce = bForce;
    ProcessEvent(FindFunctionChecked(NAME_ChangeState, 0), &Parms, 0);
}
