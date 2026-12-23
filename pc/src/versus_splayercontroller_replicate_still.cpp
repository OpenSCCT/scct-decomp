// versus_splayercontroller_replicate_still.cpp -- the client tells the server of the part of a
// move that ended when the physics changed
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// SBase.SPlayerController.MyReplicateMoveWithoutMoving: sends the part of the frame that the pawn
// moved before its physics changed.
void ASPlayerController::execMyReplicateMoveWithoutMoving(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(LeftTime);
    P_GET_VECTOR(NewAccel);
    P_FINISH;
    if (!Pawn || !SBPawn)
        return;
    bPhysicsChangeWithinPhysics = 1;
    FVector Velocity;
    Velocity = Pawn->Velocity;
    BYTE bNewJump = bPressedJump;
    BYTE ZoneConfig = SBPawn->ZoneConfig;
    INT Info;
    if (SPawnType == 0)
        Info = AdrenalineTime + fTimeWhenHit >= Level->TimeSeconds;
    else
        Info = (bIsCharging ? 1 : 0) << 2;
    BYTE DiversInfos = (bNewJump ? 8 : 0) | (Pawn->Physics << 4) | Info | ZoneConfig;
    FLOAT DeltaTime = Level->m_dT - LeftTime;
    if (!SBPawn->bActionsSendByServerMove
        && (fPendingDeltaTime == 0.f
            || (ePendingPhysics == Pawn->Physics && DiversInfos == PendingDiversInfo))) {
        vPendingAccel = (vPendingAccel * fPendingDeltaTime + DeltaTime * NewAccel)
                        / (DeltaTime + fPendingDeltaTime);
        fPendingDeltaTime += DeltaTime;
        ePendingPhysics = Pawn->Physics;
        PendingDiversInfo = DiversInfos;
    } else {
        if (fPendingDeltaTime > 0.f) {
            BYTE bSend = SBPawn->bActionsSendByServerMove;
            SBPawn->bActionsSendByServerMove = 0;
            SendMove(Level->TimeSeconds - DeltaTime - LeftTime, fPendingDeltaTime, vPendingAccel,
                     Velocity, PendingDiversInfo);
            SBPawn->bActionsSendByServerMove = bSend;
        }
        vPendingAccel = NewAccel;
        fPendingDeltaTime = DeltaTime;
        ePendingPhysics = Pawn->Physics;
        PendingDiversInfo = DiversInfos;
    }
    SendMove(Level->TimeSeconds - LeftTime, fPendingDeltaTime, vPendingAccel, Velocity,
             DiversInfos);
    fLeftTimeForSecondPhysics = LeftTime;
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ReplicateStill()
{
    EscapeNative(&ASPlayerController::execMyReplicateMoveWithoutMoving);
}
