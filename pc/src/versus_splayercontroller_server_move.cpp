// versus_splayercontroller_server_move.cpp -- the server takes one movement a client sent
#define VERSUS_VECTOR_SIZE_CALLED
#define VERSUS_CHECK_RESULT_CALLED
#include "versus_splayer_moves.h"

// Takes the movement of a client: moves the pawn up to the client's time stamp and tells the client
// where it stands when the two have moved apart. Name invented.
void ASPlayerController::ServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, INT View,
                                    BYTE DiversInfos, BYTE OldTimeDelta, INT OldAccel, BYTE bMove)
{
    AActor *ClientBase = 0;
    if (bWaitingForReinit || !Pawn || !SBPawn)
        return;
    BYTE ClientZone = DiversInfos & 3;
    BYTE bAdrenaline = (DiversInfos >> 2) & 1;
    BYTE bNewJump = (DiversInfos >> 3) & 1;
    INT ClientPhysics = DiversInfos >> 4;
    if (CurrentTimeStamp >= TimeStamp)
        return;
    if (OldTimeDelta && ClientPhysics == Pawn->Physics) {
        FLOAT Delta = OldTimeDelta * .0005f;
        FLOAT OldTimeStamp = TimeStamp;
        OldTimeStamp -= Delta;
        if (CurrentTimeStamp < OldTimeStamp - .001) {
            FVector Accel;
            Accel.X = (OldAccel & 0x80000000 ? -4.f : 4.f) * ((OldAccel >> 20) & 0x7ff);
            Accel.Y = (OldAccel & 0x80000 ? -4.f : 4.f) * ((OldAccel >> 8) & 0x7ff);
            Accel.Z = (OldAccel & 0x80 ? -2.f : 2.f) * (OldAccel & 0x7f);
            FLOAT DeltaTime = Min(MaxResponseTime, OldTimeStamp - CurrentTimeStamp);
            MoveOnServer(DeltaTime, Accel, 0);
            CurrentTimeStamp = OldTimeStamp;
        }
    }
    INT ViewPitch = View / 32768;
    INT ViewYaw = 2 * (View - 32768 * ViewPitch);
    ViewPitch *= 2;
    FVector NewAccel;
    NewAccel.X = InAccel.X * .1f;
    NewAccel.Y = InAccel.Y * .1f;
    NewAccel.Z = InAccel.Z * .1f;
    InAccel = NewAccel;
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
    if (!Pawn)
        return;
    if (ClientPhysics == Pawn->Physics) {
        fLastTimePhysicsChecked = Level->TimeSeconds;
        CurrentTimeStamp = TimeStamp;
        ServerTimeStamp = Level->TimeSeconds;
        if (Pawn->Physics == PHYS_Walking || Pawn->Physics == PHYS_Falling) {
            Pawn->GroundSpeed = InAccel.Size() * (1.f / 3000.f) * SBPawn->RunningSpeed;
            FLOAT MaxSpeed = 423.5f;
            if (SBPawn->bIsRolling)
                MaxSpeed = 603.2f;
            if (bAdrenaline)
                MaxSpeed *= AdrenalineFactor;
            if (SPawnType == SPAWNDEFENSE) {
                if (!bAdrenaline)
                    MaxSpeed = 346.5f;
                else
                    MaxSpeed = 770.f;
            }
            if (Pawn->GroundSpeed > MaxSpeed)
                Pawn->GroundSpeed = MaxSpeed;
        }
        if (Pawn->Physics == PHYS_Linear)
            Pawn->GroundSpeed = InAccel.Size() * (1.f / 191.f) * SBPawn->RunningSpeed;
        if (Pawn->Physics == PHYS_FollowParent) {
            MoveOnServer(DeltaTime, NewAccel, bNewJump);
            return;
        }
        FRotator Facing;
        Facing.Roll = Pawn->Rotation.Roll;
        SBPawn->iYawPitchFromView = (SBPawn->iYawPitchFromView & 0xffff) | (ViewPitch << 16);
        if (Pawn->Physics == PHYS_Flying) {
            SBPawn->iYawPitchFromView = (SBPawn->iYawPitchFromView & 0xffff) | (ViewPitch << 16);
        } else {
            SBPawn->iYawPitchFromView = (SBPawn->iYawPitchFromView & 0xffff0000)
                | (ViewYaw & 0xffff);
            Facing.Yaw = ViewYaw;
            INT MaxPitch = RotationRate.Pitch * (Pawn->Physics == PHYS_Flying ? 2 : 0);
            if (ViewPitch > MaxPitch && ViewPitch < 65536 - MaxPitch) {
                if (ViewPitch < 32768)
                    Facing.Pitch = MaxPitch;
                else
                    Facing.Pitch = 65536 - MaxPitch;
            } else {
                Facing.Pitch = ViewPitch;
            }
            FCheckResult Hit(1.f);
            XLevel->MoveActor(Pawn, FVector(0.f, 0.f, 0.f), Facing, Hit, 0, 0, 0, 0, 0);
        }
        if (Pawn->Physics == PHYS_RootMotion && !Pawn->bUseRootMotionAdditionnalPhysics)
            return;
        if (bMove && !Level->Pauser && DeltaTime > 0.f
            && (ClientPhysics == Pawn->Physics || Pawn->Physics == PHYS_Repositionnal))
            MoveOnServer(DeltaTime, NewAccel, bNewJump);
        if (ClientZone != SBPawn->ZoneConfig)
            ClientLoc.Z += SBPawn->ZCDecal[SBPawn->ZoneConfig * 4 + ClientZone];
        FLOAT Error;
        if (Level->TimeSeconds - LastUpdateTime > 1.f) {
            Error = 10000.f;
        } else {
            if (!(Level->TimeSeconds - LastUpdateTime > 180. / Player->CurrentNetSpeed))
                return;
            if (!(Level->TimeSeconds - ClientUpdateTime > .3f))
                return;
            if (!Pawn)
                ClientLoc = Location - ClientLoc;
            else
                ClientLoc = Pawn->Location - ClientLoc;
            if ((Level->TimeSeconds - fLastTimeOnAMover < 3.f && Pawn->Physics == PHYS_Falling)
                || (Pawn->Base && Pawn->Base->bIsAMover
                    && Level->TimeSeconds - ((AMover *)Pawn->Base)->fLastTimeMoverMoves < 3.f))
                ClientLoc.Z = 0.f;
            if (Pawn->Physics == PHYS_OnPipeH || Pawn->Physics == PHYS_Linear)
                ClientLoc.Z = 0.f;
            Error = ClientLoc | ClientLoc;
            if (Pawn->Physics == PHYS_RootMotion)
                Error *= 10.f;
            if (!(Error > 3.f))
                return;
        }
        ClientUpdateTime = Level->TimeSeconds;
        FVector Loc, Vel;
        if (!Pawn) {
            Loc = Location;
            Vel = Velocity;
        } else {
            Vel = Pawn->Velocity;
            Loc = Pawn->Location;
            ClientBase = Pawn->Base;
        }
        LastUpdateTime = Level->TimeSeconds;
        if (Pawn->Physics == PHYS_FollowParent)
            return;
        if (Vel.IsZero())
            eventScriptMyShortClientAdjustPosition(TimeStamp, Loc.X, Loc.Y, Loc.Z, ClientBase);
        else
            eventScriptMyClientAdjustPosition(TimeStamp, Loc.X, Loc.Y, Loc.Z, Vel.X, Vel.Y, Vel.Z,
                                              ClientBase);
        if (Error > 160000.f && (Pawn->Physics != PHYS_Walking || ClientPhysics != PHYS_Walking)
            && Pawn->Health > 0.)
            eventReinitPawnBecauseOfDivergences();
    } else if (Level->TimeSeconds - 3.f > fLastTimePhysicsChecked && Pawn->Health > 0) {
        CurrentTimeStamp = TimeStamp;
        ServerTimeStamp = Level->TimeSeconds;
        eventReinitPawnBecauseOfDivergences();
    }
}
