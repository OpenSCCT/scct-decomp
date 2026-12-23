// versus_splayercontroller_pc_rotation_move.cpp -- the server takes a client movement that has only
// its position and the rotation of the player controller
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_server_move_layout.h"

// SBase.SPlayerController.MyServerMoveWithPCRot
void ASPlayerController::execMyServerMoveWithPCRot(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(TimeStamp);
    P_GET_VECTOR(ClientLoc);
    P_GET_INT(View);
    P_GET_BYTE(DiversInfos);
    P_GET_BYTE(OldTimeDelta);
    P_GET_INT(OldAccel);
    P_FINISH;
    FVector Accel;               // never set: this movement carries no acceleration
    AActor *ClientBase = 0;
    if (bWaitingForReinit || !Pawn || !SBPawn)
        return;
    BYTE ClientZone = DiversInfos & 3;
    BYTE bNewJump = (DiversInfos >> 3) & 1;
    INT ClientPhysics = DiversInfos >> 4;
    if (CurrentTimeStamp >= TimeStamp)
        return;
    if (OldTimeDelta && ClientPhysics == Pawn->Physics) {
        FLOAT DeltaTime = OldTimeDelta * .0005f;
        if (CurrentTimeStamp < TimeStamp - DeltaTime - .001) {
            FVector OldAcceleration;
            FLOAT ScaleX = OldAccel & 0x80000000 ? -4.f : 4.f;
            OldAcceleration.X = (OldAccel >> 20) & 0x7ff;
            OldAcceleration.X *= ScaleX;
            FLOAT ScaleY = OldAccel & 0x80000 ? -4.f : 4.f;
            OldAcceleration.Y = (OldAccel >> 8) & 0x7ff;
            OldAcceleration.Y *= ScaleY;
            FLOAT ScaleZ = OldAccel & 0x80 ? -2.f : 2.f;
            OldAcceleration.Z = OldAccel & 0x7f;
            OldAcceleration.Z *= ScaleZ;
            MoveOnServer(0, DeltaTime, OldAcceleration);
            CurrentTimeStamp = TimeStamp - DeltaTime;
        }
    }
    INT ViewPitch = View / 32768;
    INT ViewYaw = 2 * (View - 32768 * ViewPitch);
    ViewPitch *= 2;
    FLOAT DeltaTime = Min(MaxResponseTime, TimeStamp - CurrentTimeStamp);
    if (ServerTimeStamp > 0.f) {
        TimeMargin = Max(0.f, DeltaTime + TimeMargin
                                  - 1.01f * (Level->TimeSeconds - ServerTimeStamp));
        if (TimeMargin > MaxTimeMargin) {
            TimeMargin -= DeltaTime;
            if (TimeMargin < .5f)
                MaxTimeMargin = .35f;
            else
                MaxTimeMargin = .5f;
            DeltaTime = 0.f;
        }
    }
    {
        FRotator ViewRot(ViewPitch, ViewYaw, 0);
        FCheckResult Hit(1.f);
        XLevel->MoveActor(this, FVector(0.f, 0.f, 0.f), ViewRot, Hit, 0, 0, 0, 0, 0);
    }
    if (Pawn)
        SBPawn->iYawPitchFromView = (ViewPitch << 16) | (ViewYaw & 0xffff);
    if (ClientPhysics == Pawn->Physics) {
        fLastTimePhysicsChecked = Level->TimeSeconds;
        CurrentTimeStamp = TimeStamp;
        ServerTimeStamp = Level->TimeSeconds;
        if (!Level->Pauser && DeltaTime > 0.f
            && (ClientPhysics == Pawn->Physics || Pawn->Physics == PHYS_Repositionnal))
            MoveOnServer(bNewJump, DeltaTime, Accel);
        if (ClientZone != SBPawn->ZoneConfig) {
            FLOAT Decal = SBPawn->ZCDecal[SBPawn->ZoneConfig * 4 + ClientZone];
            ClientLoc.Z += Decal;
        }
        FLOAT Error;
        if (Level->TimeSeconds - LastUpdateTime > .3) {
            Error = 10000.f;
        } else {
            if (!(Level->TimeSeconds - LastUpdateTime > 180. / Player->CurrentNetSpeed))
                return;
            if (!(Level->TimeSeconds - ClientUpdateTime > .1f))
                return;
            FVector Move;
            if (!Pawn)
                Move = Location - ClientLoc;
            else
                Move = Pawn->Location - ClientLoc;
            if (Pawn->Base && Pawn->Base->bIsAMover && Pawn->Base->Velocity.Z != 0.f)
                Move.Z = 0.f;
            if (Pawn->Physics == PHYS_OnPipeH || Pawn->Physics == PHYS_Linear)
                Move.Z = 0.f;
            Error = Move.Y * Move.Y + (Move.X * Move.X + Move.Z * Move.Z);
            if (!(Error > 3.f))
                return;
        }
        FVector Vel;
        if (!Pawn) {
            ClientLoc = Location;
            Vel = Velocity;
        } else {
            Vel = Pawn->Velocity;
            ClientBase = Pawn->Base;
            ClientLoc = Pawn->Location;
        }
        if (ClientZone != SBPawn->ZoneConfig) {
            FLOAT Decal = SBPawn->ZCDecal[SBPawn->ZoneConfig * 4 + ClientZone];
            ClientLoc.Z -= Decal;
        }
        ClientUpdateTime = Level->TimeSeconds;
        LastUpdateTime = Level->TimeSeconds;
        if (Vel.IsZero())
            eventScriptMyShortClientAdjustPosition(TimeStamp, ClientLoc.X, ClientLoc.Y,
                                                   ClientLoc.Z, ClientBase);
        else
            eventScriptMyClientAdjustPosition(TimeStamp, ClientLoc.X, ClientLoc.Y, ClientLoc.Z,
                                              Vel.X, Vel.Y, Vel.Z, ClientBase);
        if (Error > 160000.f && (Pawn->Physics != PHYS_Walking || ClientPhysics != PHYS_Walking)
            && Pawn->Health > 0.)
            eventReinitPawnBecauseOfDivergences();
    } else if (Level->TimeSeconds - 3.f > fLastTimePhysicsChecked && Pawn->Health > 0) {
        CurrentTimeStamp = TimeStamp;
        ServerTimeStamp = Level->TimeSeconds;
        eventReinitPawnBecauseOfDivergences();
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ServerMoveRotation()
{
    EscapeNative(&ASPlayerController::execMyServerMoveWithPCRot);
}
