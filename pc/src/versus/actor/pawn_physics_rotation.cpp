// pawn_physics_rotation.cpp -- APawn::physicsRotation (Versus)

#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#include "../game/pawn/pawn_physics_rotation.h"

// APawn::physicsRotation: turns the pawn towards DesiredRotation at a rate its controller sets,
// tilts a crawler with the floor and leans a walking pawn into its sideways acceleration.
void APawn::physicsRotation(FLOAT DeltaTime, const FVector &OldVelocity)
{
    FRotator NewRotation = Rotation;
    UBOOL bWalking = Physics == PHYS_Walking || Physics == PHYS_RootMotion;
    INT DeltaYaw = 0;

    bFixedRotationDir = 0;
    if (Controller && Controller->bIsAPlayerController) {
        bRotateToDesired = Controller->bRotateToDesired;
        if (bRotateToDesired) {
            DeltaYaw = appFloor(2 * Cast<APlayerController>(Controller)->EnemyTurnSpeed * DeltaTime
                                + 0.5f);
            DesiredRotation.Pitch = Controller->DesiredRotation.Pitch;
            DesiredRotation.Yaw = Controller->DesiredRotation.Yaw;
        }
    } else {
        bRotateToDesired = Controller != 0;
        if (bRotateToDesired && Controller->Enemy && Controller->Focus == Controller->Enemy) {
            FLOAT YawRate;
            if (Controller->bEnemyAcquired && Controller->Enemy->Visibility > 1)
                YawRate = Max(RotationRate.Yaw, Controller->RotationRate.Yaw);
            else
                YawRate = Controller->AcquisitionYawRate;
            DeltaYaw = appRound(YawRate * DeltaTime);
            INT YawLeft = Abs((Rotation.Yaw & 65535) - DesiredRotation.Yaw);
            if (YawLeft < 2048 || YawLeft > 63287)
                Controller->bEnemyAcquired = 1;
        } else {
            INT YawLeft = Abs((Rotation.Yaw & 65535) - DesiredRotation.Yaw);
            if (YawLeft > 32768)
                YawLeft -= 32768;
            DeltaYaw = appFloor(Clamp(2 * YawLeft, RotationRate.Yaw, 2 * RotationRate.Yaw)
                                * DeltaTime + 0.5f);
        }
    }

    if (bRotateToDesired) {
        if (DesiredRotation.Yaw != NewRotation.Yaw)
            NewRotation.Yaw = fixedTurn(NewRotation.Yaw, DesiredRotation.Yaw, DeltaYaw);
        if (!bRollToDesired && (bWalking || Physics == PHYS_Falling))
            DesiredRotation.Pitch = 0;
        if ((!bCrawler || !bWalking) && DesiredRotation.Pitch != NewRotation.Pitch)
            NewRotation.Pitch = fixedTurn(NewRotation.Pitch, DesiredRotation.Pitch, DeltaYaw);
        if (Controller->bRotateToDesired) {
            Controller->Rotation.Yaw = NewRotation.Yaw;
            Controller->Rotation.Pitch = fixedTurn(Controller->Rotation.Pitch,
                                                   Controller->DesiredRotation.Pitch, DeltaYaw);
        }
    }

    if (bRollToDesired) {
        if (DesiredRotation.Roll != NewRotation.Roll)
            NewRotation.Roll = fixedTurn(NewRotation.Roll, DesiredRotation.Roll, DeltaYaw);
    } else if (bCrawler) {
        if (!bWalking) {
            DeltaYaw = appTrunc(RotationRate.Yaw * DeltaTime);
            NewRotation.Pitch = fixedTurn(NewRotation.Pitch, 0, DeltaYaw);
            NewRotation.Roll = fixedTurn(NewRotation.Roll, 0, DeltaYaw);
        } else {
            NewRotation = FindSlopeRotation(Floor, NewRotation);
        }
    } else if (RotationRate.Roll > 0 && Physics == PHYS_Walking) {
        NewRotation.Roll = NewRotation.Roll & 65535;
        if (NewRotation.Roll < 32768) {
            if (NewRotation.Roll > RotationRate.Roll)
                NewRotation.Roll = RotationRate.Roll;
        } else if (NewRotation.Roll < 65536 - RotationRate.Roll) {
            NewRotation.Roll = 65536 - RotationRate.Roll;
        }

        if (Velocity.SizeSquared() < 40000.f) {
            FLOAT SmoothRoll = Min(1.f, 8.f * DeltaTime);
            if (NewRotation.Roll < 32768)
                NewRotation.Roll = appTrunc(NewRotation.Roll * (1.f - SmoothRoll));
            else
                NewRotation.Roll = appTrunc(NewRotation.Roll
                                            + (65536 - NewRotation.Roll) * SmoothRoll);
        } else {
            FVector RealAcceleration = (Velocity - OldVelocity) / DeltaTime;
            if ((RealAcceleration | RealAcceleration) > 10000.f) {
                NewRotation.Roll = 0;
                FCoords Coords = GMath.UnitCoords / NewRotation;
                RealAcceleration = RealAcceleration.TransformVectorBy(Coords);
                if (RealAcceleration.Y > 0.f)
                    NewRotation.Roll = Min(RotationRate.Roll,
                                           appTrunc(RealAcceleration.Y / AccelRate * 2048.f));
                else
                    NewRotation.Roll = Max(65536 - RotationRate.Roll,
                                           appTrunc(65536.f
                                                    + RealAcceleration.Y / AccelRate * 2048.f));
                Rotation.Roll = Rotation.Roll & 65535;
                if (NewRotation.Roll > 32768) {
                    if (Rotation.Roll < 32768)
                        Rotation.Roll += 65536;
                } else if (Rotation.Roll > 32768) {
                    Rotation.Roll -= 65536;
                }
                FLOAT SmoothRoll = Min(1.f, 5.f * DeltaTime);
                NewRotation.Roll = appTrunc(NewRotation.Roll * SmoothRoll
                                            + Rotation.Roll * (1.f - SmoothRoll));
            } else {
                FLOAT SmoothRoll = Min(1.f, 8.f * DeltaTime);
                if (NewRotation.Roll < 32768)
                    NewRotation.Roll = appTrunc(NewRotation.Roll * (1.f - SmoothRoll));
                else
                    NewRotation.Roll = appTrunc(NewRotation.Roll
                                                + (65536 - NewRotation.Roll) * SmoothRoll);
            }
        }
    } else {
        NewRotation.Roll = 0;
    }

    if (Physics == PHYS_FollowParent) {
        NewRotation.Roll = 0;
        NewRotation.Pitch = 0;
    }
    if (NewRotation != Rotation) {
        FCheckResult Hit(1.f);
        GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_PhysicsRotation(APawn *A, APawn *B, FLOAT DeltaTime, const FVector *Velocity)
{
    Escape(GMath_Zero.Vector);
    A->APawn::physicsRotation(DeltaTime, *Velocity);
    B->APawn::physicsRotation(DeltaTime + 1.f, *Velocity);
}

// AActor::fixedTurn has the body of the recorded unit in
// actor/actor_physics_find_slope_rotation.cpp.

// The link reads the functions below as context. Other sources record them.

// AActor::fixedTurn (0x12b210)
__declspec(noinline) INT AActor::fixedTurn(INT current, INT desired, INT deltaRate)
{
    INT result = current & 65535;
    if (deltaRate == 0)
        return result;
    current = result;
    desired = desired & 65535;

    if (bFixedRotationDir)
    {
        if (bRotateToDesired)
        {
            if (deltaRate > 0)
            {
                if (current > desired)
                    desired += 65536;
                result += Min(deltaRate, desired - current);
            }
            else
            {
                if (current < desired)
                    current += 65536;
                result += Max(deltaRate, desired - current);
            }
        }
        else
            result += deltaRate;
    }
    else if (bRotateToDesired)
    {
        if (current > desired)
        {
            if (current - desired < 32768)
                result -= Min(current - desired, Abs(deltaRate));
            else
                result += Min(desired + 65536 - current, Abs(deltaRate));
        }
        else
        {
            if (desired - current < 32768)
                result += Min(desired - current, Abs(deltaRate));
            else
                result -= Min(current + 65536 - desired, Abs(deltaRate));
        }
    }
    return (result & 65535);
}
