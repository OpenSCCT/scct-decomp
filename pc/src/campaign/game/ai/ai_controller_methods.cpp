// ai_controller_methods.cpp -- methods of AEAIController: enemies, doors, moving and looking
// Names without a script native of the same name are invented.

#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../objects/base_door.h"
#include "../objects/dummy_actor.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"

// AEAIController::GetThrowVelocity (0x29b930) -- the speed with which a thrown object goes from one place to another.
void AEAIController::GetThrowVelocity(FVector &Velocity, const FVector &From, const FVector &To, FLOAT Time)
{
    Velocity = (To - From) / Time - PhysicsVolume->Gravity * Time * 0.25f;
}

// AEAIController::SetMoveFlag (0x29bf40) -- the posture and the pace of a kind of movement.
void AEAIController::SetMoveFlag(INT MoveFlag)
{
    if (MoveFlag == MOVE_StandJog || MoveFlag == MOVE_CombatFastJog) {
        EPawn->bWantsToCrouch = 0;
        bDecreaseSpeed = 0;
    } else if (MoveFlag == MOVE_StandWalk) {
        EPawn->bWantsToCrouch = 0;
        bDecreaseSpeed = 1;
    } else if (MoveFlag == MOVE_CrouchJog) {
        EPawn->bWantsToCrouch = 1;
        bDecreaseSpeed = 0;
    } else if (MoveFlag == MOVE_CrouchWalk) {
        EPawn->bWantsToCrouch = 1;
        bDecreaseSpeed = 1;
    }
    LastMoveFlag = MoveFlag;
}

// AEAIController::AimTorso (0x29c090) -- turns the upper body of the pawn to one side.
void AEAIController::AimTorso(FLOAT Alpha, UBOOL bRight, UBOOL bSnap, FLOAT Time)
{
    if (EPawn->m_AnimSetA.m_AimRight != NAME_None && EPawn->m_AnimSetA.m_AimLeft != NAME_None) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)EPawn->MeshInstance;
        if (Alpha > 0.001f) {
            EPawn->PlayAnim(17, bRight ? EPawn->m_AnimSetA.m_AimRight : EPawn->m_AnimSetA.m_AimLeft, 0, 0, 1, 0, 0, 0);
            Instance->SetAnimFrame(17, 0.5f, 0);
            if (bSnap)
                Instance->SetBlendAlpha(17, Alpha);
            else
                Instance->AnimBlendToAlpha(17, Alpha, Time, 1);
        } else {
            Instance->SetBlendAlpha(17, 0);
        }
        m_fTorsoRotation = (bRight ? 1.0f : -1.0f) * Alpha * (PI / 2);
    }
}

// AEAIController::EndAim (0x29c2f0) -- fades the aiming channel out in a channel of its own.
void AEAIController::EndAim()
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)EPawn->MeshInstance;
    if (Instance && Instance->GetBlendAlpha(8) > 0.0f) {
        Instance->CopyChannel(8, 16);
        Instance->ApplyBlendParams(8, 0, 0, 0, NAME_None);
        Instance->SetAnimFrame(16, 0.5f, 0);
        Instance->AnimBlendToAlpha(16, 0, 0.2f, 1);
    }
}

// AEAIController::IsJustBelow (0x29c360) -- whether the pawn is close to a place and little above it.
UBOOL AEAIController::IsJustBelow(AActor *Actor, FVector Place)
{
    if (Actor && (EPawn->Location - Place).Size2D() < 200.0f && EPawn->Location.Z > Place.Z
        && EPawn->Location.Z - Place.Z < 120.0f)
        return 1;
    return 0;
}

// AEAIController::IsTriangleLocked (0x29c3f0) -- virtual function 176.
UBOOL AEAIController::IsTriangleLocked(INT TriangleIdx)
{
    if (LockedTriangle[0] == TriangleIdx || LockedTriangle[1] == TriangleIdx)
        return 1;
    return 0;
}

// AEAIController::GetOutState (0x29c420) -- sends the pattern to the label for a door or a ladder.
void AEAIController::GetOutState(INT iUnknown, ePatternState eState)
{
    static FName GO_STATE_DOOR(L"GO_STATE_DOOR", FNAME_Intrinsic);
    static FName GO_OUT_STATE_DOOR(L"GO_OUT_STATE_DOOR", FNAME_Intrinsic);
    static FName GO_STATE_LADDER(L"GO_STATE_LADDER", FNAME_Intrinsic);
    static FName GO_OUT_STATE_LADDER(L"GO_OUT_STATE_LADDER", FNAME_Intrinsic);
    if (iUnknown) {
        if (Pattern) {
            FName Label = GO_STATE_DOOR;
            if (eState)
                Label = GO_STATE_LADDER;
            Pattern->StopPolling();
            Pattern->NewEvent = Pattern->ResettedEvent;
            Pattern->GotoLabel(Label, 0, 0);
        }
    } else {
        if (Pattern) {
            FName Label = GO_OUT_STATE_DOOR;
            if (eState)
                Label = GO_OUT_STATE_LADDER;
            Pattern->StopPolling();
            Pattern->NewEvent = Pattern->ResettedEvent;
            Pattern->GotoLabel(Label, 0, 0);
        }
    }
}

// AEAIController::IsIdle (0x29cb90) -- whether the character has nothing to do but its default goal.
UBOOL AEAIController::IsIdle()
{
    if (Pattern && !(!Pattern->bInSearch && !Pattern->bInAttack && GoalList && GoalList->pHead
        && !GoalList->pHead->Priority && WasJustRendered()))
        return 0;
    return 1;
}

// AEAIController::LockTriangle (0x29e320)
void AEAIController::LockTriangle(INT TriangleIdx)
{
    if (CurrentNavMesh) {
        if (CurrentNavMesh->Triangles.Num() > Max(LockedTriangle[0], LockedTriangle[1])) {
            CurrentNavMesh->Triangles(LockedTriangle[0]).Flags |= TriangleIdx;
            CurrentNavMesh->Triangles(LockedTriangle[1]).Flags |= TriangleIdx;
        }
    }
}

// AEAIController::SelectEnemy (0x29e490) -- makes another enemy the current one, at most once a second.
void AEAIController::SelectEnemy(AActor *Enemy, UBOOL a, UBOOL b)
{
    if (EnemyInfo.Num() >= 2) {
        UBOOL bValid = 1;
        if (Enemy->bIsNPCPawn && (!((AEPawn *)Enemy)->Controller || ((AEAIController *)((AEPawn *)Enemy)->Controller)->bNotResponsive))
            bValid = 0;
        AActor *OldEnemy = this->Enemy;
        if (Enemy != OldEnemy && ((AEPawn *)Enemy)->Health > 0.0f && bValid
            && Level->TimeSeconds - LastEnemyChangedTime > 1.0f) {
            if (OldEnemy)
                LastEnemyChangedTime = Level->TimeSeconds;
            this->Enemy = (AEPawn *)Enemy;
            for (INT i = 0; i < EnemyInfo.Num(); i++) {
                if (EnemyInfo(i).EPawn == Enemy) {
                    iEnemy = i;
                    break;
                }
            }
            if (OldEnemy && b) {
                AIEvent.EventType = 0x93;
                AIEvent.EventTarget = Enemy;
                AIEvent.EventLocation = Enemy->Location;
                AIEvent.bValue = a;
                AIManager->AIEventCallBack(this, AIEvent);
            }
        }
    }
}

// AEAIController::UpdateEnemyPlace (0x29eac0) -- notes where an enemy was seen, unless something newer is known.
UBOOL AEAIController::UpdateEnemyPlace(AEPawn *EnemyPawn, FVector Place, FLOAT Time)
{
    for (INT i = 0; i < EnemyInfo.Num(); i++) {
        if (EnemyInfo(i).EPawn == EnemyPawn) {
            if (!Enemy)
                SelectEnemy(EnemyPawn, 0, 1);
            if (Time >= EnemyInfo(i).LastKnownEnemyTime) {
                EnemyInfo(i).LastKnownEnemyTime = Time;
                EnemyInfo(i).LastKnownEnemyLocation = Place;
                return 1;
            }
        }
    }
    return 0;
}

// AEAIController::GetAngleFactor (0x29ed20) -- computes the angle to a place but does not use it.
FLOAT AEAIController::GetAngleFactor(FVector Place, INT EnemyIndex, INT Unused1, INT Unused2)
{
    if (EnemyIndex >= 0 && EnemyInfo(EnemyIndex).LastEnemyVisualEvent < 0x7a) {
        FVector EyeLocation, EyeDirection;
        EPawn->GetEyeInfo(EyeLocation, EyeDirection);
        FVector Direction = (Place - EyeLocation).SafeNormal();
        appAcos(EyeDirection | Direction);
    }
    return 1.0f;
}

// AEAIController::GetFogFactor (0x29edd0) -- how much the fog of the zone leaves of what is so far away.
FLOAT AEAIController::GetFogFactor(FLOAT Distance)
{
    FLOAT Factor = 1.0f;
    AZoneInfo *Zone = (AZoneInfo *)XLevel->Model->Zones[EPawn->Region.ZoneNumber].ZoneActor;
    if (Zone && Zone->bDistanceFog) {
        FLOAT Fog;
        if (Distance < Zone->DistanceFogStart)
            Fog = 0.0f;
        else if (Distance > Zone->DistanceFogEnd)
            Fog = Zone->DistanceFogDensity;
        else
            Fog = (Distance - Zone->DistanceFogStart) * Zone->DistanceFogDensity
                / (Zone->DistanceFogEnd - Zone->DistanceFogStart);
        Factor = 1.0f - Fog / 255.0f;
    }
    return Factor;
}

// AEAIController::ClearGoalActor (0x29ef90)
void AEAIController::ClearGoalActor()
{
    if (EPawn && EPawn->m_pDummy && m_bGoalUsesDummyActor) {
        EPawn->m_pDummy->eventClearLocation();
        m_bGoalUsesDummyActor = 0;
    }
}

// AEAIController::ShouldStopAtPoint (0x29f120) -- whether the character stops at the next point of its patrol.
UBOOL AEAIController::ShouldStopAtPoint(const FsPatrol *Patrol, UEGoal *Goal)
{
    UEPatrolInfo *Info = CurrentPatrolPoint.pPatrolInfo;
    if (Info->Point->Location != Goal->FocusB) {
        INT Random = appRand();
        Goal->FocusB = Info->Point->Location;
        if ((Info->bSelectRandomly || Info->Cycle[0]) && Info->Anim[0] != NAME_None
            && Random % 100 < Info->AnimPercent)
            Goal->bFlagG = 1;
        else
            Goal->bFlagG = 0;
    }

    if ((CurrentPatrolPoint.bReverse && !Goal->IndexB) || (!CurrentPatrolPoint.bReverse && Goal->IndexB == Patrol->Info.Num() - 1)
        || (!Info->bNoStop
            && (Info->SleepTime != 0.0f || Info->PatternName != NAME_None || Info->JumpLabel != NAME_None
                || Goal->bFlagG)))
        return 1;
    return 0;
}

// AEAIController::ResetFocusPoints (0x29f800)
void AEAIController::ResetFocusPoints(UBOOL bPatrol)
{
    bFirstTime = 1;
    for (INT i = 0; i < FocusPointList.Num(); i++) {
        if (bPatrol)
            FocusPointList(i).bStillValidForPatrol = 1;
        FocusPointList(i).bValidForNextFocus = 1;
        FocusPointList(i).fDistance = 0;
        FocusPointList(i).fDot = 0;
    }
}

// AEAIController::CanSetOffFeetIK (0x2a10f0)
UBOOL AEAIController::CanSetOffFeetIK()
{
    if (EPawn)
        return EPawn->eventCheckForSettingOffFeetIK();
    return 1;
}

// AEAIController::LeaveDoor (0x2a2850)
void AEAIController::LeaveDoor()
{
    if (baseDoor) {
        OpenDoorType = 0;
        bUseDoorOpener = 0;
        DoorInteract = baseDoor->GetInteraction(EPawn);
        AEBaseDoor *Door = baseDoor;
        if (ShouldCloseDoor(Door)) {
            DoorToBeClosed = Door;
            vCloseDoorMiddle = GDefaultVector;
        } else {
            bShouldCloseDoor = 0;
            DoorToBeClosed = 0;
        }
    }
}

// AEAIController::GetTouchedInertNPC (0x2a3090) -- the owner of the first inert character that the pawn touches.
AActor *AEAIController::GetTouchedInertNPC()
{
    if (!EPawn)
        return 0;
    for (INT i = 0; i < EPawn->Touching.Num(); i++) {
        if (EPawn->Touching(i)) {
            static FName s_NpcInert(L"s_NpcInert", FNAME_Intrinsic);
            if (EPawn->Touching(i)->IsInState(s_NpcInert))
                return EPawn->Touching(i)->Owner;
        }
    }
    return 0;
}

// AEAIController::AddShotResult (0x2a3340) -- notes in the ring of the last ten shots whether one hit.
void AEAIController::AddShotResult(UBOOL bHit)
{
    abHitHistory[iCurrentHistoryIndex] = bHit;
    INT Num = bHit ? iNbHitHistory + 1 : iNbHitHistory - 1;
    iNbHitHistory = Num;
    if (Num > 10)
        Num = 10;
    else if (Num <= 0)
        Num = 0;
    iNbHitHistory = Num;
    iCurrentHistoryIndex = (iCurrentHistoryIndex + 1) % 10;
}

// AEAIController::FadeOutAim (0x2a5a90)
void AEAIController::FadeOutAim(UBOOL bKeepChannel)
{
    if (EPawn->Mesh) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(EPawn->Mesh->MeshGetInstance(EPawn));
        if (!bKeepChannel)
            Instance->ApplyBlendParams(18, 0.0f, 0.2f, 0.2f, NAME_None);
        Instance->AnimBlendToAlpha(7, 0.0f, 0.2f, 1);
    }
}

// AEAIController::GetGoalFocus (0x2a61d0) -- where to look on the way to a goal.
FVector AEAIController::GetGoalFocus(UEGoal *Goal)
{
    if (Goal->WaitFlag == MOVE_NotSpecified) {
        if (EPawn->bWantsToCrouch || EPawn->bIsCrouched)
            Goal->WaitFlag = MOVE_CrouchWalk;
        else
            Goal->WaitFlag = MOVE_StandWalk;
    }
    if (Goal->WaitFlag == MOVE_CrouchWalk || Goal->WaitFlag == MOVE_CrouchJog)
        EPawn->bWantsToCrouch = 1;
    else
        EPawn->bWantsToCrouch = 0;
    FVector Focus;
    if (Goal->Focus == GDefaultVector)
        Focus = GetDefaultFocus(bFlashlight);
    else
        Focus = Goal->Focus;
    return Focus;
}

// AEAIController::GetFocusInFrontOf (0x2a62b0)
FVector AEAIController::GetFocusInFrontOf(AActor *Actor)
{
    FVector Focus;
    if (Actor)
        Focus = EPawn->Location + FVector(0, 0, EPawn->CollisionHeight) + Actor->Rotation.Vector() * 200.0f;
    else
        Focus = GetDefaultFocus(0);
    return Focus;
}

// AEAIController::GunIsInGeometry (0x2a9cf0)
UBOOL AEAIController::GunIsInGeometry()
{
    FCheckResult Hit;
    if (EPawn->CurrentWeapon) {
        ULevel *Level = XLevel;
        Level->SingleLineCheck(Hit, EPawn, EPawn->CurrentWeapon->GetFireStart(), EPawn->CurrentWeapon->Location,
                                0x20000, GDefaultVector, EPawn->CurrentWeapon);
        if (Hit.Actor) {
            if (Hit.Actor->bIsGamePlayObject)
                Hit.Actor->eventTakeDamage(2000, EPawn, GDefaultVector, GDefaultVector, GDefaultVector, 0, 0);
            return 1;
        }
    }
    return 0;
}

// AEAIController::AddEnemyTriangles (0x2ac3b0) -- adds the triangle of the enemy's last known place and its neighbors.
void AEAIController::AddEnemyTriangles(INT Unused, TArray<INT> &TriangleList)
{
    FVector Place = EnemyInfo(iEnemy).LastKnownEnemyLocation;
    FVector Nearest;
    INT Triangle = FindTriangle(NAME_None, Place, &Nearest);
    if (Triangle >= 0) {
        TriangleList.AddItem(Triangle);
        if (CurrentNavMesh->Triangles(Triangle).Neighbors[0] >= 0)
            TriangleList.AddItem(CurrentNavMesh->Triangles(Triangle).Neighbors[0]);
        if (CurrentNavMesh->Triangles(Triangle).Neighbors[1] >= 0)
            TriangleList.AddItem(CurrentNavMesh->Triangles(Triangle).Neighbors[1]);
        if (CurrentNavMesh->Triangles(Triangle).Neighbors[2] >= 0)
            TriangleList.AddItem(CurrentNavMesh->Triangles(Triangle).Neighbors[2]);
    }
}

// AEAIController::GetWholePath (0x2acda0) -- the forced path, and behind a door the rest of the path before it.
void AEAIController::GetWholePath(TArray<INT> &Path)
{
    UBOOL bFound = 0;
    Path = ForcedPath;
    if (bIsPathToDoor) {
        if (ForcedPath.Num()) {
            INT Last = ForcedPath(ForcedPath.Num() - 1);
            for (INT i = 0; i < BackupPath.Num(); i++) {
                if (bFound)
                    Path.AddItem(BackupPath(i));
                else if (BackupPath(i) == Last)
                    bFound = 1;
            }
        } else {
            Path = BackupPath;
        }
    }
}
