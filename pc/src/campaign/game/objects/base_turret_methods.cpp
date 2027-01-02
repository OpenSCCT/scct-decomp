// base_turret_methods.cpp -- AEBaseTurret: a sensor with a gun
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../pawn/echelon_pawn.h"
#include "base_turret.h"
#include "muzzle_flash.h"
#include "tracer.h"
#include "wall_hit.h"

// AEBaseTurret::PostScriptDestroyed: overrides the virtual function in slot 61. The flash goes with
// the turret.
void AEBaseTurret::PostScriptDestroyed()
{
    AESensor::PostScriptDestroyed();
    if (MuzzleFlash)
        XLevel->DestroyActor(MuzzleFlash);
}

// AEBaseTurret::ProcessDetectedPawn: overrides the virtual function in slot 185. A dead target is
// of no more interest.
UBOOL AEBaseTurret::ProcessDetectedPawn()
{
    if (Target->bIsPawn && ((APawn *)Target)->Health <= 0)
        return 1;
    return 0;
}

// AEBaseTurret::Tick: overrides the virtual function in slot 44. The turret fires in the alert
// state. The noise of a burst ends when it leaves that state.
UBOOL AEBaseTurret::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AESensor::Tick(DeltaTime, TickType))
        return 0;
    fBulletElapsedTime += DeltaTime;
    switch (eState) {
    case STATE_Patrol:
        if (FixedTarget) {
            Target = FixedTarget;
            eventGotoStateSafe(L"s_Alert", NAME_None);
        }
        break;
    case STATE_Alert:
        if (ShootUponDetection && fDetectionElapsedTime >= ShootDetectionDelay)
            CheckLineTrace(DeltaTime);
        break;
    }
    if (eState != STATE_Alert) {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio && Audio->IsPlaying(this, SoundBurstStart))
            XLevel->Engine->Audio->PlaySound(this, SoundBurstEnd, 0, 0, 0, 0, 0);
    }
    return 1;
}

// AEBaseTurret::CheckLineTrace: fires the next bullet when it is time and the target stands in the
// line of fire. Bullets come in bursts.
void AEBaseTurret::CheckLineTrace(const FLOAT &deltaTime)
{
    fBurstDelay -= deltaTime;
    if (fBurstDelay > 0 || 60.0f / BulletsPerMinute > fBulletElapsedTime)
        return;
    FName HitBone;
    UMaterial *Material = 0;
    FVector Start(0, 0, 0);
    FVector HitLocation;
    FVector HitNormal;
    AActor *Shooter = GetFireStart(Start);
    FVector Dir = GetSensorDirection();
    FVector End = Start + Dir * VisibilityMaxDistance;
    AActor *Hit = Shooter->TraceBoneCheck(HitBone, HitLocation, HitNormal, End, Start, &Material, 1,
        0);
    FLOAT Chance = appFrand();
    if (Hit == Target || Hit && Chance > 0.5f) {
        FVector ShotDir = GetVectorFrom(Dir.Rotation(), iFireModifierAngle);
        End = Start + ShotDir * VisibilityMaxDistance;
        Hit = TraceBoneCheck(HitBone, HitLocation, HitNormal, End, Start, &Material, 1, 0);
        fBulletElapsedTime = 0;
        iFiredBullets++;
        Chance = appFrand();
        if (fBurstOdds != 0 && Chance < fBurstOdds) {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio)
                Audio->PlaySound(this, SoundBurstEnd, 0, 0, 0, 0, 0);
            fBurstDelay = appFrand() * fBurstDelayRange;
        } else {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio && !Audio->IsPlaying(this, SoundBurstStart))
                XLevel->Engine->Audio->PlaySound(this, SoundBurstStart, 0, 0, 0, 60.0f, 1);
        }
        FireEffect(ShotDir);
        if (Hit) {
            SpawnWallHit(Hit, HitLocation, HitNormal, -HitNormal, Material, 0);
            if (!Hit->bBSPGeometry)
                Hit->eventTakeDamage(BulletDamage, 0, HitLocation, HitNormal, Dir, 0,
                    HitBone.GetIndex());
        }
    }
}

// AEBaseTurret::SpawnWallHit: makes the mark of a bullet, turned by chance.
void AEBaseTurret::SpawnWallHit(const AActor *hitActor, const FVector &hitLocation,
    const FVector &hitNormal,
    const FVector &hitDir, UMaterial *material, UBOOL bSilent)
{
    BulletMaterial = material;
    FRotator Turn = hitNormal.Rotation();
    Turn.Roll = (INT)(appFrand() * 65536.0f);
    AEWallHit *WallHit = Cast<AEWallHit>(XLevel->SpawnActor(AEWallHit::StaticClass(), NAME_None,
        hitLocation + hitNormal, Turn, 0, 0, 0, this));
    WallHit->Setup(hitActor, material, hitDir, 1);
}

// AEBaseTurret::FireEffect: shows the flash and now and then a tracer.
void AEBaseTurret::FireEffect(const FVector &bulletDir)
{
    if (!MuzzleFlash) {
        MuzzleFlash = Cast<AEMuzzleFlash>(XLevel->SpawnActor(AEMuzzleFlash::StaticClass(),
            NAME_None,
            GDefaultVector, FRotator(0, 0, 0)));
        MuzzleFlash->eventSetupRelative(this, MuzzleOffset, MuzzleFlash->StaticMesh);
        MuzzleFlash->SetDrawScale(0.5f);
        MuzzleFlash->SetDrawScale3D(FVector(2.0f, 1.0f, 1.0f));
        AttachToBone(MuzzleFlash, HeadBone);
    }
    MuzzleFlash->eventFlash(0);
    if (iTracerPerNbBullets && iFiredBullets % iTracerPerNbBullets == 0) {
        FVector Start;
        GetFireStart(Start);
        AActor *Tracer = XLevel->SpawnActor(AETracer::StaticClass(), NAME_None, Start,
            bulletDir.Rotation());
        Tracer->Velocity = bulletDir * 5000.0f;
    }
}
