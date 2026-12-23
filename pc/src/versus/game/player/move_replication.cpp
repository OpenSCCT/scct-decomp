// move_replication.cpp -- the movement of a player on its way from the client to the server
#include "splayer_moves.h"

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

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

// SBase.SPlayerController.MyServerMove
void ASPlayerController::execMyServerMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(TimeStamp);
    P_GET_VECTOR(InAccel);
    P_GET_VECTOR(ClientLoc);
    P_GET_INT(View);
    P_GET_BYTE(DiversInfos);
    P_GET_BYTE(OldTimeDelta);
    P_GET_INT(OldAccel);
    P_FINISH;
    ServerMove(TimeStamp, InAccel, ClientLoc, View, DiversInfos, OldTimeDelta, OldAccel, 1);
}

// SBase.SPlayerController.BigServerMove
void ASPlayerController::execBigServerMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(MSATime);
    P_GET_FLOAT(TimeStamp);
    P_GET_VECTOR(InAccel);
    P_GET_VECTOR(ClientLoc);
    P_GET_VECTOR(Vel);
    P_GET_INT(View);
    P_GET_BYTE(DiversInfos);
    P_GET_INT(Val0);
    P_GET_INT(Val1);
    P_FINISH;
    if (abs((INT)(MSATime - MirrorStateAcknowledgementTime)) < .01f
        && BigServerMoveLastActionTime < TimeStamp) {
        INT Action1, Action2, Action3, Action4, Action5, Action6;
        BYTE NumActions;
        SBPawn->UnCompressActions(Val0, Val1, Action1, Action2, Action3, Action4, Action5, Action6,
                                  NumActions);
        INT OldPhysics = Pawn->Physics;
        INT Actions[6];
        Actions[0] = Action1;
        Actions[1] = Action2;
        Actions[2] = Action3;
        Actions[3] = Action4;
        Actions[4] = Action5;
        Actions[5] = Action6;
        BYTE bMove = 1;
        if (SBPawn && Pawn) {
            BSMS.TimeStamp = TimeStamp;
            FLOAT Distance = (Pawn->Location - ClientLoc).SizeSquared();
            if (Distance < 10000.f || Pawn->Physics != PHYS_RootMotion
                || bUseRootMotionAdditionnalPhysics)
                SBPawn->ExecuteReceivedActions(Actions, NumActions);
            if (Distance < 10000.f && OldPhysics != PHYS_FollowParent) {
                bMove = 0;
                FCheckResult Hit(1.f);
                GetLevel()->MoveActor(Pawn, ClientLoc - Pawn->Location, Pawn->Rotation, Hit, 0, 0, 0,
                                      0, 0);
                if (Hit.Time < 1.f) {
                    FVector Flat = ClientLoc;
                    Flat.Z = Pawn->Location.Z;
                    GetLevel()->MoveActor(Pawn, Flat - Pawn->Location, Pawn->Rotation, Hit, 0, 0,
                                          0, 0, 0);
                    if (!(Level->TimeSeconds - fLastTimeOnAMover < 3.f
                          && Pawn->Physics == PHYS_Falling)
                        && !(Pawn->Base && Pawn->Base->bIsAMover
                             && Level->TimeSeconds - ((AMover *)Pawn->Base)->fLastTimeMoverMoves
                                 < 3.f))
                        GetLevel()->MoveActor(Pawn, ClientLoc - Pawn->Location, Pawn->Rotation, Hit, 0,
                                              0, 0, 0, 0);
                }
            } else if (Pawn->Physics == PHYS_RootMotion && OldPhysics != PHYS_FollowParent
                       && !bUseRootMotionAdditionnalPhysics) {
                Pawn->Physics = OldPhysics;
            }
            if (Distance < 10000.f)
                Pawn->Velocity = Vel * .01f;
        }
        ServerMove(TimeStamp, InAccel, ClientLoc, View, DiversInfos, 0, 0, bMove);
        BigServerMoveLastActionTime = TimeStamp;
    }
}

// SBase.SPlayerController.UnreliableReplicateBigServerMove
void ASPlayerController::execUnreliableReplicateBigServerMove(FFrame &Stack, RESULT_DECL)
{
    FBigServerMoveStruct Move;
    Stack.Step(Stack.Object, &Move);
    P_FINISH;
    if (abs((INT)(Move.MSATime - MirrorStateAcknowledgementTime)) < .01f
        && BigServerMoveLastActionTime < Move.TimeStamp) {
        BSMS = Move;
        INT OldPhysics = Pawn->Physics;
        INT Actions[6];
        BYTE NumActions;
        SBPawn->UnCompressActions(Move.Val0, Move.Val1, Actions[0], Actions[1], Actions[2],
                                  Actions[3], Actions[4], Actions[5], NumActions);
        BYTE bMove = 1;
        if (SBPawn && Pawn) {
            FLOAT Distance = (Pawn->Location - Move.ClientLoc).SizeSquared();
            if (Distance < 10000.f || Pawn->Physics != PHYS_RootMotion
                || bUseRootMotionAdditionnalPhysics)
                SBPawn->ExecuteReceivedActions(Actions, NumActions);
            if (Distance < 10000.f && OldPhysics != PHYS_FollowParent) {
                bMove = 0;
                FCheckResult Hit(1.f);
                GetLevel()->MoveActor(Pawn, Move.ClientLoc - Pawn->Location, Pawn->Rotation, Hit, 0, 0, 0,
                                      0, 0);
                if (Hit.Time < 1.f) {
                    FVector Flat = Move.ClientLoc;
                    Flat.Z = Pawn->Location.Z;
                    GetLevel()->MoveActor(Pawn, Flat - Pawn->Location, Pawn->Rotation, Hit, 0, 0,
                                          0, 0, 0);
                    if (!(Level->TimeSeconds - fLastTimeOnAMover < 3.f
                          && Pawn->Physics == PHYS_Falling)
                        && !(Pawn->Base && Pawn->Base->bIsAMover
                             && Level->TimeSeconds - ((AMover *)Pawn->Base)->fLastTimeMoverMoves
                                 < 3.f))
                        GetLevel()->MoveActor(Pawn, Move.ClientLoc - Pawn->Location, Pawn->Rotation, Hit, 0,
                                              0, 0, 0, 0);
                }
            } else if (Pawn->Physics == PHYS_RootMotion && !bUseRootMotionAdditionnalPhysics) {
                Pawn->Physics = OldPhysics;
            }
            if (Distance < 10000.f)
                Pawn->Velocity = Move.Vel * .01f;
        }
        switch (Pawn->Physics) {
        case PHYS_Repositionnal:
            SBPawn->NewZipP1 = Move.ZipP1;
            SBPawn->NewZipP2 = Move.DifZipP2 + Move.ZipP1;
            SBPawn->ZipP1 = SBPawn->NewZipP1;
            SBPawn->ZipP2 = SBPawn->NewZipP2;
            if (!SBPawn->bKeepLocalVandammePos)
                SBPawn->vVandammePos = Move.vect3;
            SBPawn->m_geoNormal = Move.vectUnit * .001f;
            break;
        case PHYS_Vandamme:
            if (!SBPawn->bKeepLocalVandammePos)
                SBPawn->vVandammePos = Move.vect3;
            SBPawn->vWallJumpDir = Move.vectUnit * .001f;
            break;
        case PHYS_OnPipe:
        case PHYS_Linear:
        case PHYS_Ledge:
        case PHYS_OnLadder:
            SBPawn->NewZipP1 = Move.ZipP1;
            SBPawn->NewZipP2 = Move.DifZipP2 + Move.ZipP1;
            SBPawn->ZipP1 = SBPawn->NewZipP1;
            SBPawn->ZipP2 = SBPawn->NewZipP2;
            break;
        case PHYS_OnPipeH:
            SBPawn->NewZipP1 = Move.ZipP1;
            SBPawn->NewZipP2 = Move.DifZipP2 + Move.ZipP1;
            if (OldPhysics != PHYS_OnPipe) {
                SBPawn->ZipP1 = SBPawn->NewZipP1;
                SBPawn->ZipP2 = SBPawn->NewZipP2;
            }
            break;
        }
        ServerMove(Move.TimeStamp, Move.InAccel, Move.ClientLoc, Move.View,
                   (BYTE)Move.iDiversInfos, 0, 0, bMove);
        BigServerMoveLastActionTime = Move.TimeStamp;
    }
}

// How a pawn leans on a wall (SBasePawn.BTW_) and hangs from a pipe (SBasePawn.PipHFire_), with the
// script packages' names. Only the values used here.
enum { BTWFireStandLeft = 7, BTWFireStandRight, BTWFireCrouchLeft, BTWFireCrouchRight };
enum { PipH4 = 2, PipH2 };

// Whether the next move goes to the server although the player stands still: every second one
// does. Name invented.
BYTE bSendWhenStill = 1;

// ASPlayerController::SendMove: saves a move for later correction, then sends it to the server in
// the shortest form that holds it. Name invented.
void ASPlayerController::SendMove(FLOAT TimeStamp, FLOAT DeltaTime, FVector &InAccel,
                                  FVector Velocity, BYTE DiversInfos)
{
    if (NumberOfBigServerMoveToReSend > 0) {
        if (NumberOfBigServerMoveToReSend < 4)
            eventScriptUnreliableReplicateBigServerMove(BSMS);
        NumberOfBigServerMoveToReSend--;
    }
    ASSavedMove *Move;
    if (LastSMove && LastSMove->NextMove)
        Move = LastSMove->NextMove;
    else
        Move = GetFreeMove();
    if (!Move)
        return;
    if (!LastSMove)
        LastSMove = Move;
    else
        LastSMove->NextMove = Move;
    if (bTestBackFeetGrab)
        Velocity = FVector(0.f, 0.f, 0.f);
    if (Pawn->Physics == PHYS_RootMotion) {
        Velocity.X = Pawn->Rotation.Yaw;
        Velocity.Y = Velocity.Z = 0.f;
    }
    LastSMove = Move;
    Move->SavedPhysics = Pawn->Physics;
    Move->SavedLocation = Pawn->Location;
    Move->TimeStamp = TimeStamp;
    Move->ZoneConfig = DiversInfos & 3;
    FVector ClientLoc;
    ClientLoc = Pawn->Location;
    INT OldAccel = 0;
    BYTE bSendOldMove = 0;
    BYTE OldTimeDelta = 0;
    if (fLastMovementTime >= 0.f) {
        INT Delta = (INT)((TimeStamp - fLastMovementTime) * 2000.f);
        if (Delta < 256) {
            OldTimeDelta = Delta;
            bSendOldMove = 1;
            INT X = (INT)(vOldAccel.X * .1f);
            if (X > 0)
                X = X & ~3;
            else
                X = (-X & ~3) + 0x2000;
            OldAccel = X << 18;
            INT Y = (INT)(vOldAccel.Y * .1f);
            if (Y > 0)
                Y = Y & ~3;
            else
                Y = (-Y & ~3) + 0x2000;
            OldAccel |= Y << 6;
            INT Z = (INT)(vOldAccel.Z * .1f);
            if (Z > 0)
                Z = Z >> 1;
            else
                Z = (-Z >> 1) + 0x80;
            OldAccel |= Z;
        }
    }
    if (SBPawn->bActionsSendByServerMove && SBPawn->iNbAction > 0) {
        bSendWhenStill = 1;
        eventScriptBigServerMove(Move->TimeStamp, InAccel * 10.f, ClientLoc, Velocity * 100.f,
                                 (((Rotation.Pitch / 2) & 0x7fff) << 15)
                                     + ((Pawn->Rotation.Yaw / 2) & 0x7fff),
                                 DiversInfos, SBPawn->AllActions[0], SBPawn->AllActions[1],
                                 SBPawn->AllActions[2], SBPawn->AllActions[3],
                                 SBPawn->AllActions[4], SBPawn->AllActions[5],
                                 SBPawn->iNbActionInTable);
        SBPawn->bActionsHasBeenSentByServerMove = 1;
        SBPawn->iNbAction = 0;
        return;
    }
    if (Pawn->Physics == PHYS_RootMotion || Pawn->Physics == PHYS_FollowParent)
        return;
    if (Pawn->Physics != PHYS_Vandamme && SBPawn->BTW != BTWFireStandLeft
        && SBPawn->BTW != BTWFireStandRight && SBPawn->BTW != BTWFireCrouchLeft
        && SBPawn->BTW != BTWFireCrouchRight && SBPawn->PipHFire != PipH4
        && SBPawn->PipHFire != PipH2) {
        INT Yaw = Pawn->Rotation.Yaw;
        if (InAccel.IsZero()) {
            if (bSendWhenStill)
                eventScriptMyShortServerMove(Move->TimeStamp, ClientLoc,
                                             (((Rotation.Pitch / 2) & 0x7fff) << 15)
                                                 + ((Yaw / 2) & 0x7fff),
                                             DiversInfos, bSendOldMove, OldTimeDelta, OldAccel);
            bSendWhenStill = !bSendWhenStill;
        } else {
            bSendWhenStill = 1;
            eventScriptMyServerMove(Move->TimeStamp, InAccel * 10.f, ClientLoc,
                                    (((Rotation.Pitch / 2) & 0x7fff) << 15)
                                        + ((Yaw / 2) & 0x7fff),
                                    DiversInfos, bSendOldMove, OldTimeDelta, OldAccel);
        }
    } else {
        INT Yaw = Rotation.Yaw;
        eventScriptMyServerMoveWithPCRot(Move->TimeStamp, ClientLoc,
                                         (((Rotation.Pitch / 2) & 0x7fff) << 15)
                                             + ((Yaw / 2) & 0x7fff),
                                         DiversInfos, bSendOldMove, OldTimeDelta, OldAccel);
    }
}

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

// Scaffolding for the link, not part of the units.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ServerMoves()
{
    EscapeNative(&ASPlayerController::execMyServerMove);
    EscapeNative(&ASPlayerController::execBigServerMove);
    EscapeNative(&ASPlayerController::execUnreliableReplicateBigServerMove);
}

void Driver_PlayerMove(ASPlayerController *Player, FLOAT Time, FLOAT Delta, FVector *V, BYTE Infos)
{
    Player->SendMove(Time, Delta, V[0], V[1], Infos);
    Player[1].SendMove(Delta, Time, V[2], V[3], Infos + 1);
}

void Driver_ReplicateStill()
{
    EscapeNative(&ASPlayerController::execMyReplicateMoveWithoutMoving);
}
