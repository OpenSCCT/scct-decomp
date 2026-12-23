// versus_splayercontroller_send_player_move.cpp -- the client tells the server how the player moved
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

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

// Scaffolding for the link, not part of the unit.
void Driver_PlayerMove(ASPlayerController *Player, FLOAT Time, FLOAT Delta, FVector *V, BYTE Infos)
{
    Player->SendMove(Time, Delta, V[0], V[1], Infos);
    Player[1].SendMove(Delta, Time, V[2], V[3], Infos + 1);
}
