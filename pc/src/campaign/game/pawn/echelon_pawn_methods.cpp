// echelon_pawn_methods.cpp -- methods of AEPawn: its mesh, its animation channels and its overlays
// Names without a script native of the same name are invented.

#include "../../actor/level_infos.h"
#include "../../engine/editor_globals.h"
#include "../../engine/engine.h"
#include "../../engine/weather.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../math/core_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../render/vertex_streams.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../ai/ai_controller.h"
#include "../mission/echelon_game_info.h"
#include "../objects/flash_light.h"
#include "echelon_pawn.h"

// AEPawn::SpawnSplashEmitter (0x27c220) -- spawns an emitter that points along Normal.
void AEPawn::SpawnSplashEmitter(UClass *EmitterClass, const FVector &Location, FVector &Normal)
{
    XLevel->SpawnActor(EmitterClass, NAME_None, Location, Normal.Rotation());
}

// AEPawn::StartOverlayAnim (0x27d130) -- sets the animation that plays over the others.
void AEPawn::StartOverlayAnim(FName AnimName, FLOAT GroundSpeed, FLOAT Ratio, FLOAT TargetRatio, FLOAT RatioSpeed,
                              FLOAT Position, bool bStopAtTarget)
{
    m_OverlayAnimName = AnimName;
    m_fOverlayAnimGroundSpeed = GroundSpeed;
    m_fActualOverlayAnimRatio = Ratio;
    m_fTargetOverlayAnimRatio = TargetRatio;
    m_fOverlayAnimRatioSpeed = RatioSpeed;
    m_fAnimPosition = Position;
    m_bOverlayAnimActive = 1;
    m_bStopOverlayAnimationAtTargetRatio = bStopAtTarget;
}

// AEPawn::IsBodyEffected (0x27d4f0)
UBOOL AEPawn::IsBodyEffected()
{
    for (INT i = 0; i < 5; i++) {
        if (BodyEffects[i].BodyEmitter && !BodyEffects[i].BodyEmitter->AutoDestroy)
            return 1;
    }
    return 0;
}

// AEPawn::RemoveMesh (0x27d780) -- virtual function 205.
void AEPawn::RemoveMesh()
{
    if (Mesh) {
        if (MeshInstance)
            MeshInstance->VirtualSlot65();
        BackupPhysics = Physics;
        SetPhysics(PHYS_None, 0, FVector(0, 0, 1), 0);
        if (MeshInstance)
            delete MeshInstance;
        MeshInstance = 0;
        Mesh = 0;
        ClearRenderData();
    }
}

// AEPawn::GetFeetLocation (0x27d820) -- virtual function 207.
void AEPawn::GetFeetLocation(FVector &Feet)
{
    Feet = FVector(Location.X, Location.Y, Location.Z - CollisionHeight);
}

// AEPawn::RestoreMesh (0x27d860) -- virtual function 206.
void AEPawn::RestoreMesh()
{
    if (!Mesh && DrawType == DT_Mesh) {
        Mesh = BackupMesh;
        if (Mesh)
            ClearRenderData();
        if (MeshInstance) {
            MeshInstance->VirtualSlot66();
            bRemoveJesusPose = 1;
        }
    }
}

// AEPawn::RemoveMeshOfNPC (0x27dbd0)
void AEPawn::RemoveMeshOfNPC()
{
    if (GRemoveUnusedMeshes && !GIsEditor && Mesh && MeshInstance && bIsNPCPawn && !bIsOtomo && !bIsMorgenholt
        && !(Base && Base->bIsPlayerPawn)) {
        DisableAIToggled(1);
        RemoveMesh();
    }
}

// AEPawn::RestoreMeshOfNPC (0x27dc30)
void AEPawn::RestoreMeshOfNPC()
{
    if (GRemoveUnusedMeshes && !GIsEditor && !MeshInstance && BackupMesh && bIsNPCPawn)
        RestoreMesh();
}

// AEPawn::PostLoad (0x27e0a0) -- keeps the mesh and replaces the basic pattern of old levels.
void AEPawn::PostLoad()
{
    AActor::PostLoad();
    if (!GSaveCacheIds)
        BackupMesh = Mesh;
    if (m_hLipSynchData)
        m_hLipSynchData = 0;

    UClass *BasePattern = StaticLoadClass(AActor::StaticClass(), 0, L"EchelonAI.BasePattern", 0, 1, 0);
    UClass *BaseCivilian = StaticLoadClass(AActor::StaticClass(), 0, L"EchelonAI.BaseCivilian", 0, 1, 0);
    if (GetBasicPatternClass() == BasePattern)
        SetBasicPatternClass(BaseCivilian);
}

// AEPawn::LookAt (0x27e210)
void AEPawn::LookAt(eLookAtType Type, const FVector &viewDir, const FVector &originalDir, FLOAT minHoriAngle,
                    FLOAT maxHoriAngle, FLOAT minVertAngle, FLOAT maxVertAngle)
{
    if (bIsPlayerPawn && eGame->bNoSamLookAt)
        return;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance) {
            switch (Type) {
            case 0:
            case 2:
                Instance->AimAt(1, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            case 1:
                Instance->AimAt(4, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            case 3:
                Instance->AimAt(0x200, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            }
        }
    }
}

// AEPawn::AimAt (0x27e2e0)
void AEPawn::AimAt(eAimAtType Type, const FVector &viewDir, const FVector &originalDir, FLOAT minHoriAngle,
                   FLOAT maxHoriAngle, FLOAT minVertAngle, FLOAT maxVertAngle)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance) {
            switch (Type) {
            case 0:
                Instance->AimAt(0x10, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            case 1:
                Instance->AimAt(2, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            case 2:
                Instance->AimAt(8, viewDir, originalDir, minHoriAngle, maxHoriAngle, minVertAngle, maxVertAngle);
                break;
            }
        }
    }
}

// AEPawn::PlayZoneSound (0x27f030) -- plays the sound of the pawn's zone and tells how long it lasts.
FLOAT AEPawn::PlayZoneSound(BYTE Slot, INT Unknown1, INT Unknown2)
{
    AZoneInfo *Zone = (AZoneInfo *)XLevel->Model->Zones[Region.ZoneNumber].ZoneActor;
    if (Zone && Zone->LocalizedSound) {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio)
            Audio->PlaySound(this, Zone->LocalizedSound, Slot, 0, 0, 0, 0);
        return Zone->LocalizedSound->GetDuration();
    }
    return -1.0f;
}

// AEPawn::SeePoint (0x27f6e0) -- whether nothing but the target stands between the eyes and a point.
UBOOL AEPawn::SeePoint(FVector &Point, AActor *TargetActor)
{
    FCheckResult Hit(1.0f);
    if (bNoSeeing)
        return 0;
    FVector EyeLocation, EyeDirection;
    GetEyeInfo(EyeLocation, EyeDirection, 0);
    XLevel->SingleLineCheck(Hit, this, Point, EyeLocation, 0x80100, GDefaultVector, TargetActor);
    if (Hit.Actor && Hit.Actor != TargetActor)
        return 0;
    return 1;
}

// AEPawn::RotateTowardsRotator (0x27f9a0)
UBOOL AEPawn::RotateTowardsRotator(const FRotator &Target, INT turnSpeed, FLOAT Damping)
{
    if (turnSpeed == 0)
        turnSpeed = YawTurnSpeed;
    FRotator NewRotation = Target;
    NewRotation.Yaw = InterpolateRotatorValue(turnSpeed * Level->m_dT, Rotation.Yaw, Target.Yaw);
    if (Damping > 0.0f)
        NewRotation = InterpolateRotator(Damping, NewRotation, Rotation);
    NewRotation.Pitch = Rotation.Pitch;
    NewRotation.Roll = Rotation.Roll;
    SetRotation(NewRotation);
    if (Damping > 0.0f) {
        if (Abs((Rotation.Yaw & 0xffff) - (Target.Yaw & 0xffff)) < 5)
            return 1;
    } else if ((Target.Yaw & 0xffff) == (Rotation.Yaw & 0xffff)) {
        return 1;
    }
    return 0;
}

// AEPawn::InterpolateYaw (0x27fac0) -- turns Current toward Target and stores the result in NewRotation.
UBOOL AEPawn::InterpolateYaw(const FRotator &Current, const FRotator &Target, FRotator &NewRotation, INT turnSpeed,
                             FLOAT Damping)
{
    if (turnSpeed == 0)
        turnSpeed = YawTurnSpeed;
    FRotator Result = Target;
    Result.Yaw = InterpolateRotatorValue(turnSpeed * Level->m_dT, Current.Yaw, Target.Yaw);
    if (Damping > 0.0f)
        Result = InterpolateRotator(Damping, Result, Current);
    Result.Pitch = Current.Pitch;
    Result.Roll = Current.Roll;
    NewRotation = Result;
    if (Damping > 0.0f) {
        if (Abs((NewRotation.Yaw & 0xffff) - (Target.Yaw & 0xffff)) < 5)
            return 1;
    } else if ((NewRotation.Yaw & 0xffff) == (Target.Yaw & 0xffff)) {
        return 1;
    }
    return 0;
}

// AEPawn::FadeOutBlendChannels (0x27fd00) -- fades out the two channels of the last blend.
void AEPawn::FadeOutBlendChannels(UBOOL bUpper)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance) {
            INT First = 11;
            INT Second = 12;
            if (!bUpper) {
                First = 13;
                Second = 14;
            }
            Instance->AnimBlendToAlpha(First, 0.0f, 0.2f, 1);
            Instance->AnimBlendToAlpha(Second, 0.0f, 0.2f, 1);
        }
    }
}

// AEPawn::ApplyWeather (0x281680) -- the weather of the level starts to change the materials of the pawn.
void AEPawn::ApplyWeather(FWeatherState *_ws)
{
    if (Level->Weather)
        Level->Weather->StartMaterTransit(this);
}

// AEPawn::FadeAll (0x2836e0)
void AEPawn::FadeAll(FLOAT in_alpha, FLOAT in_time)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->AnimBlendToAlpha(1, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(2, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(3, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(4, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(5, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(6, in_alpha, in_time, 1);
    Instance->AnimBlendToAlpha(9, in_alpha, in_time, 1);
}

// AEPawn::FadeChannel (0x283b70)
void AEPawn::FadeChannel(INT Channel, FLOAT Alpha, FLOAT Time)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->AnimBlendToAlpha(Channel, Alpha, Time, 1);
}

// AEPawn::BlendHead (0x283fc0) -- blends the two channels of the head to other weights.
void AEPawn::BlendHead(FLOAT Alpha1, FLOAT Time1, FLOAT Alpha2, FLOAT Time2)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->ApplyBlendParams(11, Instance->GetBlendAlpha(11), 0, 1.0f, HeadBoneName);
    Instance->ApplyBlendParams(12, Instance->GetBlendAlpha(12), 0, 1.0f, HeadBoneName);
    Instance->AnimBlendToAlpha(11, Alpha1, Time1, 1);
    Instance->AnimBlendToAlpha(12, Alpha2, Time2, 1);
}

// AEPawn::UpdateWaiting (0x2849a0) -- goes back to the crouched wait half a minute after the last one.
void AEPawn::UpdateWaiting(UBOOL bUnknown, UBOOL bRelax)
{
    if (eventIsWaiting() && IsAnimating(0)) {
        if (WeaponStance && bRelax)
            IdleTime = 0.0f;
    } else if (bRelax) {
        IdleTime = Level->TimeSeconds - 30.0f;
        LoopAnimOnly(AWaitCrouch, 1.0f, 0, 0, 0, 0);
    }
}

// AEPawn::ForceRelax (0x284a50)
void AEPawn::ForceRelax(FLOAT inalpha, FLOAT InTime)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (bIsCrouched)
        RelaxTimer = XLevel->TimeSeconds - ToRelaxTimeCr - 1.0;
    else
        RelaxTimer = XLevel->TimeSeconds - ToRelaxTimeSt - 1.0;
    Instance->AnimBlendToAlpha(9, inalpha, InTime, 1);
    bForcedRelaxPose = 1;
    LastForceRelaxTimeStamp = XLevel->TimeSeconds;
}

// AEPawn::AreFeetApart (0x284b40)
bool AEPawn::AreFeetApart()
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (Instance)
        return Instance->AreFeetApart() ? true : false;
    return false;
}

// AEPawn::CanRelax (0x284b80) -- whether the pawn has stood long enough to take the relaxed pose.
UBOOL AEPawn::CanRelax()
{
    if (bIsCrouched) {
        if (XLevel->TimeSeconds - RelaxTimer > ToRelaxTimeCr && !WeaponStance && !AreFeetApart())
            return 1;
    } else {
        if (XLevel->TimeSeconds - RelaxTimer > ToRelaxTimeSt && !WeaponStance && !AreFeetApart())
            return 1;
    }
    return 0;
}

// AEPawn::HasNoFlag2000 (0x285270)
UBOOL AEPawn::HasNoFlag2000()
{
    Mesh->MeshGetInstance(this);
    return !(Cast<USkeletalMeshInstance>(MeshInstance)->GetFlags2000() & 0x2000);
}

// AEPawn::ToggleLight (0x28ac70) -- turns the flashlight on or off.
void AEPawn::ToggleLight(UBOOL bOn)
{
    if (bOn)
        ShowFlashlight(bOn);
    if (Flashlight)
        Flashlight->ToggleLight(bOn);
}

// AEPawn::SetActorLightInformation (0x28b450) -- keeps the lights and the ambient colour that light the pawn.
void AEPawn::SetActorLightInformation(TArray<AActor *> &ActorLights, FColor &AmbientColor)
{
    RelevantAmbientColor = AmbientColor;
    RelevantLights.ArrayNum = 0;
    for (INT i = 0; i < ActorLights.Num(); i++)
        RelevantLights.AddItem(ActorLights(i));
}
