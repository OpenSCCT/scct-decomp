// versus_splayercontroller_client_move.cpp -- the client moves the player, then tells the server
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "versus_client_move_layout.h"

// SBase.SPlayerController.MyReplicateMove: moves the pawn at once. What the server has to know of
// it waits until there is enough of it for the connection.
void ASPlayerController::execMyReplicateMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_GET_VECTOR(NewAccel);
    P_FINISH;
    if (!Pawn || !SBPawn)
        return;
    BYTE bJump = bPressedJump;
    bPhysicsChangeWithinPhysics = 0;
    MoveOnServer(DeltaTime, bPressedJump, NewAccel);
    FVector Velocity;
    Velocity = Pawn->Velocity;
    if (bPhysicsChangeWithinPhysics && fLeftTimeForSecondPhysics < .00001f
        && !SBPawn->bActionsSendByServerMove)
        return;
    BYTE ZoneConfig = SBPawn->ZoneConfig;
    INT Info;
    if (SPawnType == 0)
        Info = AdrenalineTime + fTimeWhenHit >= Level->TimeSeconds;
    else
        Info = (bIsCharging ? 1 : 0) << 2;
    BYTE DiversInfos = (bJump ? 8 : 0) | ((Pawn ? Pawn->Physics : 0) << 4) | Info
                       | ZoneConfig;
    UNetConnection *Connection = GetLevel()->NetDriver->ServerConnection;
    FLOAT Free = Max(0.f, 1.f - (FLOAT)Connection->QueuedBits / Connection->Driver->MaxQueuedBits);
    FLOAT SendDelta = .09f * (1.f - Free);
    if (!SBPawn->bActionsSendByServerMove
        && (fPendingDeltaTime == 0.f
            || (ePendingPhysics == Pawn->Physics && DiversInfos == PendingDiversInfo))) {
        if (fPendingDeltaTime > 0.f)
            vPendingAccel = (vPendingAccel * fPendingDeltaTime + DeltaTime * NewAccel)
                            / (DeltaTime + fPendingDeltaTime);
        else
            vPendingAccel = NewAccel;
        fPendingDeltaTime += DeltaTime;
        ePendingPhysics = Pawn->Physics;
        PendingDiversInfo = DiversInfos;
        if (SendDelta > fPendingDeltaTime)
            return;
    } else {
        if (fPendingDeltaTime > 0.f) {
            BYTE bSend = SBPawn->bActionsSendByServerMove;
            SBPawn->bActionsSendByServerMove = 0;
            SendMove(Level->TimeSeconds - DeltaTime, fPendingDeltaTime, vPendingAccel, Velocity,
                     PendingDiversInfo);
            SBPawn->bActionsSendByServerMove = bSend;
        }
        vPendingAccel = NewAccel;
        fPendingDeltaTime = DeltaTime;
        ePendingPhysics = Pawn->Physics;
        PendingDiversInfo = DiversInfos;
        if (SendDelta > DeltaTime && !SBPawn->bActionsSendByServerMove)
            return;
    }
    SendMove(Level->TimeSeconds, fPendingDeltaTime, vPendingAccel, Velocity, DiversInfos);
    fPendingDeltaTime = 0.f;
}
// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ReplicateMove()
{
    EscapeNative(&ASPlayerController::execMyReplicateMove);
}
