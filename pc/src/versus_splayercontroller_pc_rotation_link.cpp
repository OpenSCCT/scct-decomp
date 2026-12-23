// versus_splayercontroller_pc_rotation_link.cpp -- what the server's movement native calls on the
// player controller, linked in as context
//
// The bodies are those of 0x1ac370, 0x1b2b80, 0x1b2b10 and 0x1b2be0. MoveOnServer takes the button
// before the time and the acceleration: only then do its callers evaluate their arguments the way
// retail does. Never a unit of its own.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_server_move_layout.h"

// Moves the pawn for one step of the client's movement, then rounds its acceleration the way the
// network does. Name invented.
void ASPlayerController::MoveOnServer(BYTE bNewJump, FLOAT DeltaTime, FVector NewAccel)
{
    bPressedJump = bNewJump;
    eventScriptMyProcessMove(DeltaTime, NewAccel);
    if (Pawn) {
        Pawn->Acceleration.X = (INT)Pawn->Acceleration.X * 10 * .1f;
        Pawn->Acceleration.Y = (INT)Pawn->Acceleration.Y * 10 * .1f;
        Pawn->Acceleration.Z = (INT)Pawn->Acceleration.Z * 10 * .1f;
        if (Pawn->Physics != PHYS_None)
            Pawn->performPhysics(DeltaTime);
    }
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
