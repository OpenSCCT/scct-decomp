// versus_splayercontroller_server_moves.cpp -- the server takes the movement a client sent
#define VERSUS_VECTOR_SIZE_CALLED
#define VERSUS_CHECK_RESULT_CALLED
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ServerMoves()
{
    EscapeNative(&ASPlayerController::execMyServerMove);
    EscapeNative(&ASPlayerController::execBigServerMove);
    EscapeNative(&ASPlayerController::execUnreliableReplicateBigServerMove);
}
