// client_move.cpp -- the client moves the player, then tells the server

#include "client_move_layout.h"
#include "../../math/core_math.h"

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
    FLOAT Free = Max(0.f, 1.f - (FLOAT)Connection->UnAckBunches / Connection->Driver->maxAcceptableUnAckBunch);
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

// MoveOnServer takes the time before the button here, against game/player/splayer_moves.h: only
// then does its caller read the button before it pushes the time, as retail does.
//
// The bodies are those of 0x1ac370, 0x40570, 0x405a0, 0x40600 and 0x40630. Never a unit.

// The link reads the functions below as context. Other sources record them.

// Moves the pawn for one step of the client's movement, then rounds its acceleration the way the
// network does. Name invented.
void ASPlayerController::MoveOnServer(FLOAT DeltaTime, BYTE bNewJump, FVector NewAccel)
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

// Keeps a copy of the inline operator in this object. The link takes the first copy it meets.
void ScaleElsewhere(FVector (FVector::*)(FLOAT) const);
void KeepVectorScale()
{
    ScaleElsewhere(&FVector::operator*);
}
