// sensor_watch.cpp -- AESensor: the sensor watches, follows and reports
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

// FAKEMATCH: A - B. Retail has the difference in line, and the compiler calls operator- here.
static __forceinline FVector Difference(const FVector &A, const FVector &B)
{
    return FVector(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
}

// AESensor::Tick: overrides the virtual function in slot 44. The sensor patrols, or follows its target and
// raises the alarm when it has watched it long enough.
UBOOL AESensor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType) || eState == STATE_Deactivated || eState == STATE_Destructed)
        return 0;
    fDetectionElapsedTime += DeltaTime;
    switch (eState) {
    case STATE_Idle:
        if (FollowUponDetection && Target)
            eventGotoStateSafe(L"s_Alert", NAME_None);
        break;
    case STATE_Patrol:
        if (bFixedPosition)
            AdjustTrajectory(DeltaTime, InitialRotation, 1);
        else
            RotateIntoValidRange(DeltaTime);
        if (FollowUponDetection && Target) {
            FVector Way = Difference(Target->Location, GetSensorPosition());
            if (IsWithinRotationRange(Way.Rotation())) {
                eventGotoStateSafe(L"s_Alert", NAME_None);
                return 0;
            }
        }
        break;
    case STATE_Alert:
        if (FollowUponDetection && Target) {
            if (Target->bIsPlayerPawn || Target->bIsNPCPawn && SensorDetectionType == 3 || Target->ChangeType
                || Target == GetDefaultTarget()) {
                if (SensorType == DETECT_Heat && Target->HeatIntensity == 0)
                    goto NotSeen;
                FLOAT Height = eventGetHeightFactor() * Target->CollisionHeight;
                FVector Place = Target->ToWorld(FVector(0, 0, 1.0f) * Height);
                FVector Way = Place - GetSensorPosition();
                FRotator Wanted = Way.Rotation();
                if (!IsWithinRotationRange(Wanted)) {
                    TargetNotVisible();
                    return 0;
                }
                AdjustTrajectory(DeltaTime, Wanted, 0);
                if (fDetectionElapsedTime >= AlarmDetectionDelay) {
                    fDetectionElapsedTime = 0;
                    SendPattern(GOEV_Detection);
                    if (AIZone)
                        AIZone->StartAlarm(0, 0, Target->Location, 0, Target);
                    if (Target->bIsPawn && !Target->bIsPlayerPawn && ProcessDetectedPawn())
                        goto NotSeen;
                }
                break;
            } else
                ValidTargets.RemoveItem(Target);
        }
        TargetNotVisible();
        return 0;
NotSeen:
        TargetNotVisible();
        return 0;
    case STATE_WarmUp: {
        FRotator Wanted = GetSensorDirection().Rotation();
        fGrower += 0.02f;
        Wanted.Yaw = (INT)(RealRotationSpeed * DeltaTime + Wanted.Yaw);
        Wanted.Pitch = (INT)(appCos(fGrower) * 5000.0);
        AdjustTrajectory(DeltaTime, Wanted, 1);
        break;
    }
    }
    return 1;
}
