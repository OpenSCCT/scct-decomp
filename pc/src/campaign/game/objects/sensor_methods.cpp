// sensor_methods.cpp -- AESensor: states of cameras and turrets
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../math/app_math.h"
#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "../ai/ai_manager.h"
#include "changed_actor_manager.h"
#include "../mission/echelon_level_info.h"
#include "gameplay_coll.h"
#include "sensor.h"

// AESensor::PostScriptDestroyed: overrides the virtual function in slot 61. The two parts go with
// the sensor.
void AESensor::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    if (HeadColl)
        XLevel->DestroyActor(HeadColl);
    if (BaseColl)
        XLevel->DestroyActor(BaseColl);
}

// AESensor::SetSensorRotation: overrides the virtual function in slot 184. Turns the head bone.
void AESensor::SetSensorRotation(const FRotator &NewRotation)
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
    Instance->SetBoneDirection(HeadBone, NewRotation, GDefaultVector, 1.0f, 1);
}

// AESensor::EnteredState: overrides the virtual function in slot 186. A sensor that is out of order
// cannot be seen in the electronic view. One that is destroyed raises the alarm.
void AESensor::EnteredState(const eSensorState &newState)
{
    eState = newState;
    switch (eState) {
    case STATE_Idle:
    case STATE_Patrol:
    case STATE_Alert:
        bEEVActive = 1;
        break;
    case STATE_Malfunctioning:
    case STATE_Deactivated:
        bEEVActive = 0;
        break;
    case STATE_Destructed:
        bEEVActive = 0;
        if (AIZone)
            AIZone->StartAlarm(0, Instigator, Location, 0, 0);
        break;
    }
}

// AESensor::GetSensorPosition: overrides the virtual function in slot 182. The place from which the
// sensor looks.
FVector AESensor::GetSensorPosition()
{
    FCoords Coords;
    GetBoneCoords(HeadBone, Coords, 1);
    return Coords.Origin + VisionOffset.TransformVectorBy(Coords.Inverse());
}

// AESensor::GetSensorDirection: overrides the virtual function in slot 183. The way in which the
// head points.
FVector AESensor::GetSensorDirection()
{
    FCoords Coords;
    GetBoneCoords(HeadBone, Coords, 1);
    return Coords.XAxis;
}

// AESensor::IsWithinRotationRange: overrides the virtual function in slot 189. Whether the sensor
// may turn so far from where it started.
UBOOL AESensor::IsWithinRotationRange(const FRotator &WantedRotation)
{
    FRotator Turn = WantedRotation - InitialRotation;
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

// AESensor::RotateIntoValidRange: overrides the virtual function in slot 190. The sensor patrols:
// it turns on and goes back at the end of its range, with a sound when a player is near.
void AESensor::RotateIntoValidRange(FLOAT DeltaTime)
{
    FRotator Wanted = CurrentRotation;
    FRotator Next = CurrentRotation;
    Next.Yaw = (INT)(RealRotationSpeed * DeltaTime + Next.Yaw);
    if (IsWithinRotationRange(Next))
        Wanted.Yaw = Next.Yaw;
    else {
        FLOAT Distance = (GetSensorPosition() - getClosestPlayer(
            GetSensorPosition())->EPawn->Location).Size();
        if (m_bPlayIfSameZone || m_ListOfZoneInfo.Num() || Distance < AmbientPlayRadius)
            PlayActorSound(SoundReverse, 0, 0, 0, 0, 0);
        RealRotationSpeed = -RealRotationSpeed;
        if (RealRotationSpeed > 0)
            Wanted.Yaw = InitialRotation.Yaw + (RealPatrolAngleStartAngle - RealPatrolAngle / 2);
        else
            Wanted.Yaw = InitialRotation.Yaw + (RealPatrolAngleStartAngle + RealPatrolAngle / 2);
    }
    Wanted.Pitch = InitialRotation.Pitch;
    AdjustTrajectory(DeltaTime, Wanted, 1);
}

// AESensor::CheckVisibilityCone: overrides the virtual function in slot 123. Whether a place lies
// near enough and in the cone that the sensor watches.
UBOOL AESensor::CheckVisibilityCone(FVector &Point)
{
    FVector Way;
    const FVector *Eye = &GetSensorPosition();
    Way.X = Point.X - Eye->X;
    Way.Y = Point.Y - Eye->Y;
    Way.Z = Point.Z - Eye->Z;
    if (Way.SizeSquared() > Square(VisibilityMaxDistance))
        return 0;
    Way.Normalize();
    if ((GetSensorDirection() | Way) < ConeAngleRadian)
        return 0;
    return 1;
}

// AESensor::SeePoint: overrides the virtual function in slot 125. Whether nothing stands between
// the sensor and a place, apart from the target and what is fixed on it.
UBOOL AESensor::SeePoint(FVector &Point, AActor *TargetActor)
{
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, this, Point, GetSensorPosition(), 0x80100, GDefaultVector);
    if (Hit.Actor && Hit.Actor != TargetActor) {
        for (AActor *Other = Hit.Actor; Other; Other = Other->Base) {
            if (Other == TargetActor)
                return 1;
        }
        return 0;
    }
    return 1;
}

// AESensor::execEnteredState: script native. Tells the sensor that its state is another now.
void AESensor::execEnteredState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;
    EnteredState((eSensorState)NewState);
}

// AESensor::NoiseMotion: overrides the virtual function in slot 28. The head trembles about ten
// times a second.
void AESensor::NoiseMotion(FLOAT DeltaSeconds)
{
    if (!Mesh || !Mesh->IsA(USkeletalMesh::StaticClass()))
        return;
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    if (!Instance)
        return;
    if (iNoiseMotion & 0x20) {
        CameraShakeTime -= DeltaSeconds;
        if (CameraShakeTime < 0) {
            FLOAT YawNoise = appFrand() * 7000.0f - 3500.0f;
            FLOAT PitchNoise = appFrand() * 7000.0f - 3500.0f;
            CameraShakeTime = appFrand() * 0.1 + 0.1f;
            Instance->SetBoneDirection(HeadBone, FRotator((INT)(CurrentRotation.Pitch + PitchNoise),
                (INT)(CurrentRotation.Yaw + YawNoise), CurrentRotation.Roll), GDefaultVector, 1.0f,
                    1);
        }
    } else
        CameraShakeTime = 0;
}

// AESensor::PostBeginPlay: overrides the function of AEGameplayObject. Turns the degrees of the map
// into the units of a rotator, makes the two parts of the sensor and asks for the actors that
// change.
void AESensor::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();

    FRotator Neutral(0, 0, 0);
    if (NeutralRotation.PitchDegreeModifier)
        Neutral.Pitch = (INT)(65535.0f / (360.0f / NeutralRotation.PitchDegreeModifier));
    if (NeutralRotation.YawDegreeModifier)
        Neutral.Yaw = (INT)(65535.0f / (360.0f / NeutralRotation.YawDegreeModifier));
    if (NeutralRotation.RollDegreeModifier)
        Neutral.Roll = (INT)(65535.0f / (360.0f / NeutralRotation.RollDegreeModifier));
    InitialRotation = Rotation + Neutral;
    CurrentRotation = InitialRotation = InitialRotation.Normalized();
    SetSensorRotation(InitialRotation);
    if (PatrolSpeed)
        RealRotationSpeed = 65535 / PatrolSpeed;
    if (PatrolAngle)
        RealPatrolAngle = (INT)(65535.0f / (360.0f / PatrolAngle));
    ConeAngleRadian = appCos(DegreesToRadians(VisibilityConeAngle * 0.5f));
    VisionOffset *= DrawScale;

    HeadColl = CreateColl(SensorHeadMesh, this, HeadBone);
    if (HeadColl)
        HeadColl->SetDrawScale(DrawScale);
    BaseColl = CreateColl(SensorBaseMesh, this, BodyBone);
    if (BaseColl)
        BaseColl->SetDrawScale(DrawScale);

    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    if (Info && Info->LevelAIManager && Info->LevelAIManager->ChangedActorManager)
        Info->LevelAIManager->ChangedActorManager->Subscribe(this,
            (eScannedActorType)SensorDetectionType, SensorType == 0);
}

// AESensor::AdjustTrajectory: overrides the virtual function in slot 191. Turns the sensor towards
// a rotation and plays or ends the sound of the motor for the players near by.
void AESensor::AdjustTrajectory(FLOAT DeltaTime, FRotator WantedRotation, UBOOL PlayScan)
{
    if (WantedRotation.Normalized() == CurrentRotation.Normalized() && !PlayScan)
        return;

    INT Rate = (INT)(RotationVelocity * DeltaTime);
    ClampWantedRotPitch(WantedRotation.Pitch);
    WantedRotation.Pitch = InterpolateRotatorValue(Rate, CurrentRotation.Pitch,
        WantedRotation.Pitch);
    WantedRotation.Yaw = InterpolateRotatorValue(Rate, CurrentRotation.Yaw, WantedRotation.Yaw);
    SetSensorRotation(WantedRotation);
    CurrentRotation = WantedRotation;

    if (CurrentRotation == PrevRotation && !bFixedPosition) {
        if (bRotationSoundPlaying) {
            bRotationSoundPlaying = 0;
            PlayActorSound(Sound_Rot_End, 0, 0, 0, 0, 0);
        }
    } else {
        FLOAT Distance = (GetSensorPosition() - getClosestPlayer(
            GetSensorPosition())->EPawn->Location).Size();
        if (XLevel->Engine->Audio) {
            if (!bRotationSoundPlaying && (m_bPlayIfSameZone || m_ListOfZoneInfo.Num()
                || Distance < AmbientPlayRadius) && PlayScan) {
                if (PlayActorSound(Sound_Rot_Loop, 0, 0, 0, 0, 0))
                    bRotationSoundPlaying = 1;
            } else if (bRotationSoundPlaying) {
                INT Zone = Level->Game->pPlayerList(0)->Pawn->Region.ZoneNumber;
                INT OtherZone = Level->Game->pPlayerList.Num() > 1
                    ? Level->Game->pPlayerList(1)->Pawn->Region.ZoneNumber : Zone;
                UBOOL bHeard = 0;
                for (INT i = 0; i < m_ListOfZoneInfo.Num(); i++) {
                    if (m_ListOfZoneInfo(i) && (Zone == m_ListOfZoneInfo(i)->Region.ZoneNumber
                        || OtherZone == m_ListOfZoneInfo(i)->Region.ZoneNumber)) {
                        bHeard = 1;
                        break;
                    }
                }
                if (!bHeard && (!m_bPlayIfSameZone || Zone != Region.ZoneNumber
                    && OtherZone != Region.ZoneNumber)) {
                    PlayActorSound(Sound_Rot_End, 0, 0, 0, 0, 0);
                    bRotationSoundPlaying = 0;
                }
            }
        }
    }
    PrevRotation = CurrentRotation;
}

// AESensor::ProcessAndOrderTargets: takes a new target in, unless the sensor has met the same
// change before, and moves it behind the stronger ones.
void AESensor::ProcessAndOrderTargets(AActor *newTarget)
{
    INT Index = ValidTargets.FindItemIndex(newTarget);
    if (Index == -1 && ValidTargets.Num() >= 10)
        return;
    for (INT i = 0; i < DetectedActors.Num(); i++) {
        if (DetectedActors(i).Actor == newTarget
                && DetectedActors(i).ChangeType == newTarget->ChangeType)
            return;
    }
    FLOAT Strength = -1.0f;
    switch (SensorType) {
    case 0:
        if (ProcessDetectMovement(newTarget, Strength))
            return;
        break;
    case 1:
        if (ProcessDetectHeat(newTarget, Strength))
            return;
        break;
    }
    if (Index != -1)
        ValidTargets.Remove(Index);
    ValidTargets.Insert(0);
    ValidTargets(0) = newTarget;
    for (INT j = 0; j < ValidTargets.Num(); j++) {
        if (!ValidTargets(j))
            ValidTargets.Remove(j--);
    }
    FLOAT OtherStrength = -1.0f;
    for (INT Last = ValidTargets.Num() - 1; Last >= 0; Last--) {
        UBOOL bMoved = 0;
        for (INT k = 0; k < Last; k++) {
            AActor *Other = ValidTargets(k + 1);
            switch (SensorType) {
            case 0:
                OtherStrength = Other->Velocity.Size();
                break;
            case 1:
                OtherStrength = Other->HeatIntensity
                    / ((Other->Location - Location).SizeSquared() * (0.001f * 0.001f) + 1.0f);
                break;
            }
            if (!(Strength > OtherStrength)) {
                ValidTargets.Remove(k);
                ValidTargets.InsertZeroed(k + 1);
                ValidTargets(k + 1) = newTarget;
                bMoved = 1;
            }
        }
        if (!bMoved)
            break;
    }
}

// AESensor::RemoveTarget: gives a target up. Without another one the sensor takes the default
// target.
void AESensor::RemoveTarget(AActor *newTarget)
{
    ValidTargets.RemoveItem(newTarget);
    if (!ValidTargets.Num())
        Target = GetDefaultTarget();
}

// AESensor::TargetNotVisible: overrides the virtual function in slot 188. Without a target the
// patrol goes on.
void AESensor::TargetNotVisible()
{
    RemoveTarget(Target);
    static FName s_Patrol(L"s_Patrol", FNAME_Intrinsic);
    if (!Target)
        eventGotoStateSafe(s_Patrol, NAME_None);
}

// AESensor::AIEventCallBack: overrides the virtual function in slot 127. An actor comes into sight
// or leaves it. The first of the targets is followed.
void AESensor::AIEventCallBack(const FEAIEvent &pAEAIEvent)
{
    switch (pAEAIEvent.EventType) {
    case AI_VALID:
        ProcessAndOrderTargets(pAEAIEvent.EventTarget);
        break;
    case AI_INVALID:
        RemoveTarget(pAEAIEvent.EventTarget);
        break;
    }
    if (ValidTargets.Num() && (!Target || Target != ValidTargets(0)))
        Target = ValidTargets(0);
}

// AESensor::ProcessDetectMovement: overrides the virtual function in slot 180. Measures how fast an
// actor moves. Returns whether it is too slow for the sensor.
UBOOL AESensor::ProcessDetectMovement(AActor *newTarget, FLOAT &out_fDetectionValue)
{
    out_fDetectionValue = newTarget->Velocity.Size();
    if (out_fDetectionValue < SensorThreshold) {
        RemoveTarget(newTarget);
        return 1;
    }
    return 0;
}

// AESensor::ProcessDetectHeat: overrides the virtual function in slot 181. Measures how much heat
// of an actor arrives. Returns whether it is too little for the sensor.
UBOOL AESensor::ProcessDetectHeat(AActor *newTarget, FLOAT &out_fDetectionValue)
{
    out_fDetectionValue = newTarget->HeatIntensity;
    out_fDetectionValue /= (newTarget->Location - Location).SizeSquared() * (0.001f * 0.001f)
        + 1.0f;
    if (out_fDetectionValue < SensorThreshold) {
        RemoveTarget(newTarget);
        return 1;
    }
    return 0;
}
