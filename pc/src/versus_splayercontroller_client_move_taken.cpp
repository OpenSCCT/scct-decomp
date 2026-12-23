// versus_splayercontroller_client_move_taken.cpp -- the server takes one movement a client sent
#define VERSUS_VECTOR_SIZE_CALLED
#define VERSUS_CHECK_RESULT_CALLED
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// Turns the pawn to where its player looks. Retail has no copy of its own of this function: what
// shows it is that the early return and the turn share one scope. Name invented.
__forceinline void TurnPawn(ASPlayerController *Player, INT ViewPitch, INT ViewYaw)
{
    FRotator Facing;
    Facing.Roll = Player->Pawn->Rotation.Roll;
    Player->SBPawn->iYawPitchFromView = (Player->SBPawn->iYawPitchFromView & 0xffff)
                                        | (ViewPitch << 16);
    if (Player->Pawn->Physics == PHYS_Flying) {
        Player->SBPawn->iYawPitchFromView = (Player->SBPawn->iYawPitchFromView & 0xffff)
                                            | (ViewPitch << 16);
        return;
    }
    Player->SBPawn->iYawPitchFromView = (Player->SBPawn->iYawPitchFromView & 0xffff0000)
                                        | (ViewYaw & 0xffff);
    Facing.Yaw = ViewYaw;
    INT Factor;
    if (Player->Pawn->Physics == PHYS_Flying)
        Factor = 2;
    else
        Factor = 0;
    INT MaxPitch = Player->RotationRate.Pitch * Factor;
    if (ViewPitch > MaxPitch && ViewPitch < 65536 - MaxPitch) {
        if (ViewPitch < 32768)
            Facing.Pitch = MaxPitch;
        else
            Facing.Pitch = 65536 - MaxPitch;
    } else {
        Facing.Pitch = ViewPitch;
    }
    FCheckResult Hit(1.f);
    Player->XLevel->MoveActor(Player->Pawn, FVector(0.f, 0.f, 0.f), Facing, Hit, 0, 0, 0, 0, 0);
}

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
        if (CurrentTimeStamp < TimeStamp - Delta - .001) {
            FVector Accel;
            Accel.X = (OldAccel & 0x80000000 ? -4.f : 4.f) * ((OldAccel >> 20) & 0x7ff);
            Accel.Y = (OldAccel & 0x80000 ? -4.f : 4.f) * ((OldAccel >> 8) & 0x7ff);
            Accel.Z = (OldAccel & 0x80 ? -2.f : 2.f) * (OldAccel & 0x7f);
            FLOAT DeltaTime = Min(MaxResponseTime, TimeStamp - Delta - CurrentTimeStamp);
            MoveOnServer(0, DeltaTime, Accel);
            CurrentTimeStamp = TimeStamp - Delta;
        }
    }
    INT ViewPitch = View / 32768;
    INT ViewYaw = 2 * (View - 32768 * ViewPitch);
    ViewPitch *= 2;
    FVector NewAccel = InAccel * .1f;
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
            FLOAT Fraction = InAccel.Size() / 3000.f;
            Pawn->GroundSpeed = Fraction * SBPawn->RunningSpeed;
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
        {
            FLOAT Fraction = InAccel.Size() / 191.f;
            Pawn->GroundSpeed = Fraction * SBPawn->RunningSpeed;
        }
        if (Pawn->Physics == PHYS_FollowParent) {
            MoveOnServer(bNewJump, DeltaTime, NewAccel);
            return;
        }
        TurnPawn(this, ViewPitch, ViewYaw);
        if (Pawn->Physics == PHYS_RootMotion && !Pawn->bUseRootMotionAdditionnalPhysics)
            return;
        if (bMove && !Level->Pauser && DeltaTime > 0.f
            && (ClientPhysics == Pawn->Physics || Pawn->Physics == PHYS_Repositionnal))
            MoveOnServer(bNewJump, DeltaTime, NewAccel);
        if (ClientZone != SBPawn->ZoneConfig)
        {
            FLOAT Lift = SBPawn->ZCDecal[SBPawn->ZoneConfig * 4 + ClientZone];
            ClientLoc.Z += Lift;
        }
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
            Error = ClientLoc.Z * ClientLoc.Z;
            Error += ClientLoc.Y * ClientLoc.Y;
            Error += ClientLoc.X * ClientLoc.X;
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
            ClientBase = Pawn->Base;
            Loc = Pawn->Location;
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
