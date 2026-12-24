// ifv_tank_methods.cpp -- AEIFVTank: a tank with a turret (hatch) and a gun (cannon)
#include "../../engine/engine.h"
#include "../../engine/rotation_component.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../pawn/ai_pawn.h"
#include "../ai/ai_controller.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ifv_tank.h"
#include "muzzle_flash.h"
#include "tracer.h"

// AEIFVTank::DecideKnowLocation: forgets the target when it was not seen for long enough.
void AEIFVTank::DecideKnowLocation(FLOAT DeltaTime)
{
    LastKnownTargetTime -= DeltaTime;
    if (LastKnownTargetTime <= 0) {
        LastKnownTargetTime = 0;
        LastKnownTargetYaw = -1;
    }
}

// AEIFVTank::PostBeginPlay: overrides the virtual function in slot 81. Turret and gun point to the
// front.
void AEIFVTank::PostBeginPlay()
{
    AEBaseTurret::PostBeginPlay();
    UObject::StaticLoadClass(AActor::StaticClass(), 0, L"EchelonIngredient.ETracer", 0, 1, 0);
    if (PatrolAngleStartAngle)
        RealPatrolAngleStartAngle = (INT)(65535.0f / (360.0f / PatrolAngleStartAngle));
    goCannon->SetRelativeRotation(FRotator(0, 0, 0));
    goHatch->SetRelativeRotation(FRotator(0, 0, 0));
    FRotator Start(0, RealPatrolAngleStartAngle, 0);
    SetSensorRotation(Start);
    CurrentRotation = Start;
    FLOAT Wait = appFrand() * 5.0f;
    TimerBoost = Wait + 5.0f;
}

// AEIFVTank::Tick: overrides the virtual function in slot 44. The tank shakes the ground and lets
// the motor roar now and then.
UBOOL AEIFVTank::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEBaseTurret::Tick(DeltaTime, TickType))
        return 0;
    if (Level)
        Level->DistantRumble(Location, 1000.0f, 0.5f, 0);
    TimerBoost -= DeltaTime;
    if (TimerBoost <= 0) {
        PlayActorSound(RandomBoost, 0, 0, 0, 0, 0);
        FLOAT Wait = appFrand() * 5.0f;
        TimerBoost = Wait + 5.0f;
    }
    if (eState != STATE_Alert) {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio && Audio->IsPlaying(this, SoundBurstStart))
            XLevel->Engine->Audio->PlaySound(this, SoundBurstEnd, 0, 0, 0, 0, 0);
    }
    return 1;
}

// AEIFVTank::SeePoint: overrides the virtual function in slot 125. Whether nothing stands between
// the turret and a place, apart from the target and what is fixed on it.
UBOOL AEIFVTank::SeePoint(FVector &Point, AActor *TargetActor)
{
    FCheckResult Hit(1.0f);
    FVector Start(0, 0, 0);
    GetLevel()->SingleLineCheck(Hit, GetFireStart(Start), Point, goHatch->Location, 0x80100,
        GDefaultVector);
    if (Hit.Actor && Hit.Actor != TargetActor) {
        for (AActor *Other = Hit.Actor; Other; Other = Other->Base) {
            if (Other == TargetActor)
                return 1;
        }
        return 0;
    }
    return 1;
}

// AEIFVTank::GetFireStart: overrides the virtual function in slot 193. The muzzle belongs to the
// gun, but the turret fires.
AActor *AEIFVTank::GetFireStart(FVector &fireStart)
{
    fireStart = goCannon->ToWorld(MuzzleOffset);
    return goHatch;
}

// AEIFVTank::IsWithinRotationRange: overrides the virtual function in slot 189. Whether the turret
// may turn so far.
UBOOL AEIFVTank::IsWithinRotationRange(const FRotator &WantedRotation)
{
    FRotator Turn = WantedRotation - FRotator(0, RealPatrolAngleStartAngle, 0);
    Turn.Pitch &= 0xffff;
    if (Turn.Pitch > 32767)
        Turn.Pitch -= 65536;
    Turn.Yaw &= 0xffff;
    if (Turn.Yaw > 32767)
        Turn.Yaw -= 65536;
    INT Pitch = Turn.Pitch;
    INT Yaw = Turn.Yaw;
    INT Range = (INT)(FLOAT)(RealPatrolAngle / 2);
    if (Abs(Yaw) < Range && Abs(Pitch) < Range)
        return 1;
    return 0;
}

// AEIFVTank::DecideYawRotation: turns the turret on patrol. By turns it moves and rests. It
// searches where the target was seen last. A shooting master shows it the way.
void AEIFVTank::DecideYawRotation(FLOAT DeltaTime, FRotator &in_rot)
{
    PatrolTurretRotTime -= DeltaTime;
    if (PatrolTurretRotTime <= 0) {
        PatrolTurretMode = !PatrolTurretMode;
        if (LastKnownTargetYaw > 0) {
            INT Yaw = in_rot.Yaw;
            if (!PatrolTurretMode)
                PatrolTurretRotTime = (appFrand() + 1.0f) * 1.5f;
            else
                PatrolTurretRotTime = (appFrand() + 1.0f) * 1.5f + (20.0f - LastKnownTargetTime)
                    * 0.1f;
            if (LastKnownTargetYaw > 50000 && Yaw < 16000)
                Yaw += 65536;
            if (LastKnownTargetYaw < 16000 && Yaw > 50000)
                Yaw -= 65536;
            if (Yaw < LastKnownTargetYaw)
                PatrolTurretRotSide = 0.025f;
            else
                PatrolTurretRotSide = -0.025f;
        } else {
            PatrolTurretRotTime = appFrand() * 3.0f + 1.0f;
            if (PatrolTurretMode)
                PatrolTurretRotTime = appFrand() * 3.0f + 1.0f;
            PatrolTurretRotSide = appFrand() > 0.5f ? 1.0f : -1.0f;
        }
    }
    if (NPCMaster && NPCMaster->Controller && ((AEAIController *)NPCMaster->Controller)->bFiring) {
        FLOAT Wanted = WrapAngle(NPCMaster->Rotation.Yaw);
        FLOAT Turn = Wanted - WrapAngle(goCannon->Rotation.Yaw);
        if (Abs(Turn) > 700.0f) {
            LastKnownTargetYaw = WrapAngle((INT)Wanted);
            LastKnownTargetTime = appFrand() * 5.0f + 15.0f;
            PatrolTurretMode = 1;
            PatrolTurretRotTime = appFrand() + 0.25f;
            if (Turn < 0) {
                if (Turn < -32768.0f)
                    PatrolTurretRotSide = 1.0f;
                else
                    PatrolTurretRotSide = -1.0f;
            } else {
                if (Turn < 32768.0f)
                    PatrolTurretRotSide = 1.0f;
                else
                    PatrolTurretRotSide = -1.0f;
            }
            GunAimPitch = (INT)((GunMaxPitch - GunMinPitch) * 0.25f + GunMinPitch);
        } else {
            PatrolTurretMode = 0;
            PatrolTurretRotTime = appFrand() + 0.5f;
        }
        bDesperateFire = 1;
    }
    if (PatrolTurretMode)
        in_rot.Yaw = (INT)(RealRotationSpeed * PatrolTurretRotSide * DeltaTime + in_rot.Yaw);
}

// AEIFVTank::DecidePitchRotation: chooses now and then another height for the gun while no target
// is known.
void AEIFVTank::DecidePitchRotation(FLOAT DeltaTime, FRotator &in_rot)
{
    PatrolGunRotTime -= DeltaTime;
    if (PatrolGunRotTime <= 0) {
        PatrolGunMode = !PatrolGunMode;
        PatrolGunRotTime = appFrand() * 2.0f + 1.0f;
        if (LastKnownTargetYaw < 0 && PatrolGunMode) {
            INT Half = (GunMaxPitch - GunMinPitch) / 2;
            INT Turn = appRand() % Half + Half;
            INT Pitch = GunAimPitch;
            if (Pitch > (GunMinPitch + GunMaxPitch) * 0.5f)
                Pitch -= Turn;
            else
                Pitch += Turn;
            GunAimPitch = Clamp(Pitch, GunMinPitch, GunMaxPitch);
        }
    }
}

// AEIFVTank::ValidateAiming: brings the gun a step nearer to its wanted height.
void AEIFVTank::ValidateAiming(FLOAT DeltaTime, FRotator &in_rotsrc, FRotator &in_rotdst)
{
    if (PatrolGunMode) {
        in_rotdst = in_rotsrc;
        if (in_rotsrc.Pitch < GunAimPitch) {
            in_rotdst.Pitch = (INT)(RealRotationSpeed * DeltaTime * 0.1f + in_rotdst.Pitch);
            if (in_rotdst.Pitch > GunAimPitch)
                in_rotdst.Pitch = GunAimPitch;
        } else if (in_rotsrc.Pitch > GunAimPitch) {
            in_rotdst.Pitch = (INT)(in_rotdst.Pitch - RealRotationSpeed * DeltaTime * 0.1f);
            if (in_rotdst.Pitch < GunAimPitch)
                in_rotdst.Pitch = GunAimPitch;
        }
        in_rotdst.Pitch = Clamp(in_rotdst.Pitch, GunMinPitch, GunMaxPitch);
    } else
        in_rotdst.Pitch = CurrentRotation.Pitch;
}

// AEIFVTank::RotateIntoValidRange: overrides the virtual function in slot 190. The tank patrols:
// turret and gun look about.
void AEIFVTank::RotateIntoValidRange(FLOAT DeltaTime)
{
    if (eState != STATE_Patrol) {
        AESensor::RotateIntoValidRange(DeltaTime);
        return;
    }
    fGunIsReadyToFire -= DeltaTime;
    if (fGunIsReadyToFire < 0)
        fGunIsReadyToFire = 0;
    if (LastKnownTargetTime > 0)
        bDesperateFire = 0;
    FRotator Wanted = CurrentRotation;
    if (Wanted.Pitch > 32000)
        Wanted.Pitch -= 65536;
    FRotator Next = Wanted;
    DecideKnowLocation(DeltaTime);
    DecideYawRotation(DeltaTime, Next);
    DecidePitchRotation(DeltaTime, Next);
    if (IsWithinRotationRange(Next))
        Wanted.Yaw = Next.Yaw;
    else {
        Next.Yaw = CurrentRotation.Yaw;
        Wanted.Yaw = Next.Yaw;
    }
    ValidateAiming(DeltaTime, Next, Wanted);
    AdjustTrajectory(DeltaTime, Wanted, 1);
}

// AEIFVTank::SetSensorRotation: overrides the virtual function in slot 184. The turret turns
// sideways, the gun also up and down.
void AEIFVTank::SetSensorRotation(const FRotator &NewRotation)
{
    FRotator Part(0, 0, 0);
    Part = goHatch->Rotation;
    Part.Yaw = NewRotation.Yaw;
    goHatch->SetRotation(Part);
    Part = goCannon->Rotation;
    Part.Yaw = NewRotation.Yaw;
    Part.Pitch = NewRotation.Pitch;
    goCannon->SetRotation(Part);
}

// AEIFVTank::ProcessDetectMovement: overrides the virtual function in slot 180. Sees pawns that
// move, and near ones that do not.
UBOOL AEIFVTank::ProcessDetectMovement(AActor *newTarget, FLOAT &out_fDetectionValue)
{
    if (!newTarget->bIsPawn)
        return 1;
    FLOAT Distance = (newTarget->Location - Location).SizeSquared();
    if (Distance < 900000.0f && MuzzleFlash)
        MuzzleFlash->DistanceScale = 0.5f;
    out_fDetectionValue = newTarget->Velocity.Size();
    if (out_fDetectionValue < SensorThreshold && Distance > 640000.0f) {
        RemoveTarget(newTarget);
        return 1;
    }
    return 0;
}

// AEIFVTank::ProcessDetectHeat: overrides the virtual function in slot 181. Sees warm pawns and
// those that move.
UBOOL AEIFVTank::ProcessDetectHeat(AActor *newTarget, FLOAT &out_fDetectionValue)
{
    if (!newTarget->bIsPawn)
        return 1;
    out_fDetectionValue = newTarget->HeatIntensity;
    out_fDetectionValue /= (newTarget->Location - Location).SizeSquared() * (0.001f * 0.001f)
        + 1.0f;
    if (out_fDetectionValue < SensorThreshold && newTarget->Velocity.Size() < 0.1) {
        RemoveTarget(newTarget);
        return 1;
    }
    return 0;
}

// AEIFVTank::AdjustTrajectory: overrides the virtual function in slot 191. Turns turret and gun a
// step and plays or ends the sound of the motor.
void AEIFVTank::AdjustTrajectory(FLOAT DeltaTime, FRotator WantedRotation, UBOOL PlayScan)
{
    if (eState == STATE_Alert && !bDesperateFire) {
        GunAimPitch = CurrentRotation.Pitch;
        if (GunAimPitch > 32000)
            GunAimPitch -= 65536;
        LastKnownTargetYaw = CurrentRotation.Yaw;
        LastKnownTargetTime = appFrand() * 5.0f + 15.0f;
        PatrolTurretRotTime = 0;
        PatrolGunRotTime = 0;
    }
    if (eState != STATE_Patrol) {
        ClampWantedRotPitch(WantedRotation.Pitch);
        WantedRotation.Yaw = WrapAngle(WantedRotation.Yaw);
    }
    if (WantedRotation.Normalized() == CurrentRotation.Normalized()) {
        if (bRotationSoundPlaying) {
            bRotationSoundPlaying = 0;
            PlayActorSound(Sound_Rot_End, 0, 0, 0, 0, 0);
        }
        return;
    }
    INT Rate = (INT)(RotationVelocity * DeltaTime);
    WantedRotation.Yaw = InterpolateRotatorValue(Rate, CurrentRotation.Yaw, WantedRotation.Yaw);
    SetSensorRotation(WantedRotation);
    CurrentRotation = WantedRotation;
    if (CurrentRotation != PrevRotation) {
        FLOAT Distance = (GetSensorPosition() - getClosestPlayer(
            GetSensorPosition())->EPawn->Location).Size();
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio) {
            if (!Audio->IsPlaying(this, Sound_Rot_Loop)
                    && (m_bPlayIfSameZone || m_ListOfZoneInfo.Num()
                || Distance < AmbientPlayRadius) && PlayScan) {
                PlayActorSound(Sound_Rot_Loop, 0, 0, 0, 0, 0);
                bRotationSoundPlaying = 1;
            } else if (bRotationSoundPlaying && !m_bPlayIfSameZone && !m_ListOfZoneInfo.Num()
                && Distance > AmbientStopRadius) {
                bRotationSoundPlaying = 0;
                PlayActorSound(Sound_Rot_End, 0, 0, 0, 0, 0);
            }
        }
    } else if (bRotationSoundPlaying) {
        bRotationSoundPlaying = 0;
        PlayActorSound(Sound_Rot_End, 0, 0, 0, 0, 0);
    }
    PrevRotation = CurrentRotation;
}

// AEIFVTank::CheckLineTrace: overrides the virtual function in slot 195. The gun starts to turn
// before it fires its first bullet. It fires while the target stands in the line of fire.
void AEIFVTank::CheckLineTrace(const FLOAT &deltaTime)
{
    if (60.0f / BulletsPerMinute > fBulletElapsedTime)
        return;
    UMaterial *Material = 0;
    FName HitBone;
    FVector Start(0, 0, 0);
    FVector HitLocation;
    FVector HitNormal;
    AActor *Shooter = GetFireStart(Start);
    FVector Dir = GetSensorDirection();
    FVector End = Start + Dir * VisibilityMaxDistance;
    AActor *Hit = Shooter->TraceBoneCheck(HitBone, HitLocation, HitNormal, End, Start, &Material, 1,
        0);
    fGunIsReadyToFire += deltaTime;
    if (Hit == Target && fGunIsReadyToFire > 0.75f) {
        if (goCannon && goCannon->RotationComponent)
            goCannon->RotationComponent->bFixedRotationDir = 1;
        FVector ShotDir = GetVectorFrom(Dir.Rotation(), iFireModifierAngle);
        if (Hit) {
            End = Start + ShotDir * VisibilityMaxDistance;
            Hit = TraceBoneCheck(HitBone, HitLocation, HitNormal, End, Start, &Material, 1, 0);
        }
        fBulletElapsedTime = 0;
        iFiredBullets++;
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio && !Audio->IsPlaying(this, SoundBurstStart))
            XLevel->Engine->Audio->PlaySound(this, SoundBurstStart, 0, 0, 0, 60.0f, 1);
        FireEffect(ShotDir);
        if (Hit) {
            SpawnWallHit(Hit, HitLocation, HitNormal, -HitNormal, Material, 0);
            if (!Hit->bBSPGeometry)
                Hit->eventTakeDamage(BulletDamage, 0, HitLocation, HitNormal, Dir, 0,
                    HitBone.GetIndex());
        }
    } else {
        if (Hit != Target) {
            fGunIsReadyToFire = 0;
            if (goCannon && goCannon->RotationComponent)
                goCannon->RotationComponent->bFixedRotationDir = 0;
        } else {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio && !Audio->IsPlaying(this, SoundZoom))
                XLevel->Engine->Audio->PlaySound(this, SoundZoom, 0, 0, 0, 0, 0);
            if (goCannon && goCannon->RotationComponent)
                goCannon->RotationComponent->bFixedRotationDir = 1;
        }
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio && Audio->IsPlaying(this, SoundBurstStart))
            XLevel->Engine->Audio->PlaySound(this, SoundBurstEnd, 0, 0, 0, 0, 0);
    }
}

// AEIFVTank::FireEffect: overrides the virtual function in slot 196. The flash sits on the gun.
void AEIFVTank::FireEffect(const FVector &bulletDir)
{
    if (!MuzzleFlash) {
        MuzzleFlash = Cast<AEMuzzleFlash>(XLevel->SpawnActor(AEMuzzleFlash::StaticClass(),
            NAME_None,
            GDefaultVector, FRotator(0, 0, 0)));
        MuzzleFlash->SetDrawScale(2.0f);
        MuzzleFlash->eventSetupRelative(goCannon, MuzzleOffset,
            MuzzleMesh ? MuzzleMesh : MuzzleFlash->StaticMesh);
    }
    AEBaseTurret::FireEffect(bulletDir);
}

// AEIFVTank::UpdatePart: makes a part when it is not there yet and gives it its mesh and its place.
void AEIFVTank::UpdatePart(AEGameplayObject **part, const FsPartInfo &info,
    AEGameplayObject *partBase)
{
    if (partBase && info.PartMesh) {
        if (!*part)
            *part = Cast<AEGameplayObject>(XLevel->SpawnActor(AEGameplayObject::StaticClass(),
                NAME_None,
                GDefaultVector, FRotator(0, 0, 0)));
        (*part)->SetStaticMesh(info.PartMesh);
        (*part)->SetCollisionPrim(info.PartCollMesh);
        (*part)->ColFlagPlayer = 4;
        (*part)->ColFlagNPC = 4;
        (*part)->ColFlagCamera = 4;
        (*part)->ColFlagNPCShot = 3;
        (*part)->ColFlagNPCVision = 0;
        (*part)->bUseSimpleCol = 0;
        (*part)->bDamageable = 0;
        (*part)->SetBase(partBase);
        (*part)->SetRelativeLocation(info.PartTranslation);
        (*part)->SetRelativeRotation(info.PartRotation);
    }
}

// AEIFVTank::RefreshAllParts: overrides the virtual function in slot 168. Makes the turret and the
// gun. The gun can spin.
void AEIFVTank::RefreshAllParts()
{
    if (PatrolAngleStartAngle)
        RealPatrolAngleStartAngle = (INT)(65535.0f / (360.0f / PatrolAngleStartAngle));
    UpdatePart(&goHatch, HatchInfo, this);
    UpdatePart(&goCannon, CannonInfo, goHatch);
    if (goCannon && !goCannon->RotationComponent) {
        goCannon->SetPhysics(4, 0, FVector(0, 0, 1.0f), 0);
        goCannon->RotationComponent =
            ConstructObject<URotationComponent>(URotationComponent::StaticClass(),
                goCannon->GetOuter());
        goCannon->RotationComponent->bFixedRotationDir = 1;
        goCannon->RotationComponent->RotationRate.Roll = 150000;
    }
}

// AEIFVTank::SelectLinked: overrides the virtual function in slot 106. The parts belong to the
// tank.
void AEIFVTank::SelectLinked(TArray<AActor *> &LinkedActors)
{
    AEGameplayObject::SelectLinked(LinkedActors);
    LinkedActors.AddUniqueItem(goHatch);
    LinkedActors.AddUniqueItem(goCannon);
}
