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
#include "../../engine/game_info_class.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../mission/echelon_level_info.h"
#include "../objects/base_door.h"
#include "../objects/dummy_actor.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"

// AEAIController::FindPatrol -- the number of a patrol of the level. Retail has it only put in line; the name is invented.
inline INT AEAIController::FindPatrol(FName PatrolID)
{
    for (INT i = 0; i < Level->Patrols.Num(); i++) {
        if (Level->Patrols(i).ID == PatrolID)
            return i;
    }
    return -1;
}

// AEAIController::WasJustRendered (0x29a650)
UBOOL AEAIController::WasJustRendered()
{
    if (Level->TimeSeconds - EPawn->LastRenderTime < 0.2f)
        return 1;
    return 0;
}

// AEAIController::IsInChangedActorsList (0x29a700)
UBOOL AEAIController::IsInChangedActorsList(AActor *Actor)
{
    if (Actor) {
        for (AActor *Changed = Level->ChangedActorsList; Changed; Changed = Changed->nextChangedActor) {
            if (Actor == Changed)
                return 1;
        }
    }
    return 0;
}

// AEAIController::GetVisibilityLevel (0x29a7d0) -- the letter for how well something is seen: z, e, Z, H or none.
INT AEAIController::GetVisibilityLevel(FLOAT Visibility)
{
    if (Visibility >= Level->Game->VisFullyThreshold)
        return 122;
    if (Visibility > Level->Game->VisMostlyThreshold)
        return 101;
    if (Visibility > Level->Game->VisPartiallyThreshold)
        return 90;
    if (Visibility > Level->Game->VisBarelyThreshold)
        return 72;
    return 3;
}

// AEAIController::GetDistanceFactor (0x29a850) -- how well something is seen over a distance.
FLOAT AEAIController::GetDistanceFactor(FLOAT Light, FLOAT Distance, FLOAT MaxDistance)
{
    FLOAT Near = MaxDistance * 0.35f;
    FLOAT Factor;
    if (Distance > Near) {
        Factor = (MaxDistance - Distance) / Near;
        FLOAT Brightness = Light * 0.0078125f;
        Factor *= Brightness;
    } else {
        Factor = (Near - Distance) / Near + 1.0f;
    }
    return Factor;
}

// AEAIController::GetCurrentSubPath (0x29a8d0)
FSubPath *AEAIController::GetCurrentSubPath()
{
    FSubPath *Path = 0;
    if (CurrentPatrolPoint.pPathPatrolInfo)
        Path = &CurrentPatrolPoint.pPathPatrolInfo->SubPaths[CurrentPatrolPoint.iSubPathIndex];
    return Path;
}

// AEAIController::GetThrowVelocity (0x29b930) -- the speed with which a thrown object goes from one place to another.
void AEAIController::GetThrowVelocity(FVector &Velocity, const FVector &From, const FVector &To, FLOAT Time)
{
    Velocity = (To - From) / Time - PhysicsVolume->Gravity * Time * 0.25f;
}

// AEAIController::GetBoundingBox (0x29ba10) -- the box of an actor, wider by the pawn.
void AEAIController::GetBoundingBox(FBox &Box, AActor *Actor)
{
    UPrimitive *Primitive = (UPrimitive *)Actor->CollisionPrimitive;
    if (!Primitive)
        Primitive = Actor->GetPrimitive(0);
    Box = Primitive->GetRenderBoundingBox(Actor);
    if (!Actor->bIsSoftBody)
        Box = Box.ExpandBy(EPawn->CollisionRadius);
}

// AEAIController::GetTangentPoints (0x29bb70) -- the points to the left and to the right at which a way passes
// another actor.
void AEAIController::GetTangentPoints(AActor *From, AActor *Around, FVector &Left, FVector &Right)
{
    FVector Way = Around->Location - From->Location;
    Way.Z = 0.0f;
    FLOAT Radius = From->CollisionRadius + Around->CollisionRadius + 10.0f;
    FLOAT Distance = Way.Size2D();
    Way.Normalize();
    FLOAT Length;
    if (Distance < Radius)
        Length = 1.0f;
    else
        Length = appSqrt(Distance * Distance - Radius * Radius);
    if (Distance == Radius)
        Length = 1.0f;
    FLOAT Cos = 1.0f / Distance * Length;
    FLOAT Sin = 1.0f / Distance * Radius;
    Left.X = (Way.X * Cos - Way.Y * Sin) * Length + From->Location.X;
    Left.Y = (Way.X * Sin + Way.Y * Cos) * Length + From->Location.Y;
    Left.Z = 0.0f;
    Right.X = (Way.Y * Sin + Way.X * Cos) * Length + From->Location.X;
    Right.Y = (Way.Y * Cos - Way.X * Sin) * Length + From->Location.Y;
    Right.Z = 0.0f;
}

// AEAIController::ChooseSide (0x29bcd0) -- which of two points lies better on the way.
FVector AEAIController::ChooseSide(const FVector &From, const FVector &To, const FVector &Left, const FVector &Right,
    UBOOL bUseVelocity)
{
    FVector Way;
    FVector ToLeft;
    FVector ToRight;
    Way = To - From;
    Way.Z = 0.0f;
    Way = Way.SafeNormal();
    ToLeft = Left - From;
    ToRight = Right - From;
    ToLeft = ToLeft.SafeNormal();
    ToRight = ToRight.SafeNormal();
    FLOAT LeftDot = ToLeft | Way;
    FLOAT RightDot = ToRight | Way;
    if (bUseVelocity) {
        FLOAT LeftSpeed = ToLeft | EPawn->Velocity.SafeNormal();
        FLOAT RightSpeed = ToRight | EPawn->Velocity.SafeNormal();
        if (LeftSpeed * 0.75f + LeftDot * 0.25f > RightSpeed * 0.75f + RightDot * 0.25f) {
            bLastIsLeft = 0;
            return Left;
        }
        bLastIsLeft = 1;
        return Right;
    }
    if (LeftDot > RightDot)
        return Left;
    return Right;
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

// AEAIController::FindTriangle (0x29bff0) -- the triangle at a place, or the nearest one.
INT AEAIController::FindTriangle(FName AreaName, const FVector &Place, FVector *Nearest)
{
    INT Triangle = -1;
    CurrentNavMesh->FindTriangle(AreaName, Place, Triangle, *Nearest, -1, 1, 0, 0, 0x1001);
    if (Triangle < 0)
        CurrentNavMesh->FindNearestTriangle(AreaName, Place, Triangle, Nearest, 0, -1, 0, 1);
    return Triangle;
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
        m_fTorsoRotation = (bRight ? 1.0f : -1.0f) * Alpha * (3.14159265358 / 2);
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

// AEAIController::GetStressName (0x29c660)
FName AEAIController::GetStressName()
{
    static FName Normal(L"Normal", FNAME_Intrinsic);
    static FName Aware(L"Aware", FNAME_Intrinsic);
    static FName Alert(L"Alert", FNAME_Intrinsic);
    return Normal;
}

// AEAIController::GetCommonEnd (0x29c710) -- the end that several lines have in common.
UBOOL AEAIController::GetCommonEnd(const FVector *Lines, const INT &Count, FVector &Common)
{
    FVector End;
    if (Lines[0] == Lines[2] || Lines[0] == Lines[3])
        End = Lines[0];
    else if (Lines[1] == Lines[2] || Lines[1] == Lines[3])
        End = Lines[1];
    else
        return 0;
    for (INT i = 2; i <= Count; i++) {
        if (!(Lines[i * 2] == End) && !(Lines[i * 2 + 1] == End))
            return 0;
    }
    Common = End;
    return 1;
}

// AEAIController::IsIdle (0x29cb90) -- whether the character has nothing to do but its default goal.
UBOOL AEAIController::IsIdle()
{
    if (Pattern && !(!Pattern->bInSearch && !Pattern->bInAttack && GoalList && GoalList->pHead
        && !GoalList->pHead->Priority && WasJustRendered()))
        return 0;
    return 1;
}

// AEAIController::AmIOnMyNavMesh (0x29d2c0) -- whether a location, or the pawn's own one, lies on the navigation mesh.
UBOOL AEAIController::AmIOnMyNavMesh(UBOOL bDoNotConsiderSubNavMesh, UBOOL bAcceptSlightlyOff, FVector checkLocation)
{
    INT Triangle = -1;
    if (CurrentNavMesh && EPawn) {
        FVector Place;
        FVector Point;
        if (checkLocation == GDefaultVector) {
            Place = EPawn->Location;
            Place.Z += 35.0f;
        } else {
            Place = checkLocation;
        }
        if (bDoNotConsiderSubNavMesh)
            CurrentNavMesh->FindTriangle(NAME_None, Place, Triangle, Point, -1, 1, 0, 0, 0x1001);
        else
            CurrentNavMesh->FindTriangle(CurrentSubNavMesh, Place, Triangle, Point, -1, 1, 0, 0, 0x1001);
        if (Triangle >= 0)
            return 1;
        if (bAcceptSlightlyOff) {
            if (bDoNotConsiderSubNavMesh)
                CurrentNavMesh->FindNearestTriangle(NAME_None, Place, Triangle, &Point, 0x1001, -1, 0, 0);
            else
                CurrentNavMesh->FindNearestTriangle(CurrentSubNavMesh, Place, Triangle, &Point, 0x1001, -1, 0, 0);
            if (checkLocation == GDefaultVector)
                Place = EPawn->Location;
            if (Point != GDefaultVector) {
                checkLocation.X = Point.X - Place.X;
                checkLocation.Y = Point.Y - Place.Y;
                checkLocation.Z = Point.Z - Place.Z;
                if (checkLocation.Size() < 70.0f)
                    return 1;
            }
        }
    }
    return 0;
}

// AEAIController::execAddMemoryEvent (0x29e0d0) -- script native 1803, does nothing.
void AEAIController::execAddMemoryEvent(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(EventType);
    P_FINISH;
}

// AEAIController::UpdateCurrentNavIndex (0x29e120) -- the triangle on which the pawn stands, or the nearest one.
void AEAIController::UpdateCurrentNavIndex()
{
    INT Triangle = -1;
    if (CurrentNavMesh) {
        FVector Point;
        CurrentNavMesh->FindTriangle(CurrentSubNavMesh, EPawn->Location, Triangle, Point, -1, 1, 0, 0, 0x1001);
        if (Triangle < 0)
            CurrentNavMesh->FindNearestTriangle(CurrentSubNavMesh, EPawn->Location, CurrentNavIndex, 0, 0x1001, -1, 0, 0);
        else
            CurrentNavIndex = Triangle;
    }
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

// AEAIController::UnLockTriangle (0x29e380)
void AEAIController::UnLockTriangle()
{
    if (CurrentNavMesh) {
        if (CurrentNavMesh->Triangles.Num() > Max(LockedTriangle[0], LockedTriangle[1]) && CurrentSpecialInfo
            && LockedTriangle[0] != -1) {
            CurrentNavMesh->Triangles(LockedTriangle[0]).Flags &= ~CurrentSpecialInfo;
            CurrentNavMesh->Triangles(LockedTriangle[1]).Flags &= ~CurrentSpecialInfo;
            CurrentSpecialInfo = 0;
            LockedTriangle[0] = -1;
            LockedTriangle[1] = -1;
        }
    }
}

// AEAIController::HasTriangleFlags (0x29e410) -- whether a triangle of the mesh carries all of some flags.
UBOOL AEAIController::HasTriangleFlags(INT TriangleIdx, INT Flags)
{
    if (CurrentNavMesh && CurrentNavMesh->Triangles.Num() > TriangleIdx)
        return (CurrentNavMesh->Triangles(TriangleIdx).Flags & Flags) == Flags;
    return 0;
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

// AEAIController::GetSpeedFactor (0x29ec20) -- how much its speed makes an actor easier to see.
FLOAT AEAIController::GetSpeedFactor(AActor *Actor)
{
    FLOAT Factor = 1.0f;
    if (Actor) {
        FLOAT Speed;
        if (Actor->bIsPlayerPawn) {
            AEPlayerController *Player = (AEPlayerController *)((APawn *)Actor)->Controller;
            Speed = 0.0f;
            for (INT i = 0; i < 10; i++)
                Speed += Player->VelocityAvg[i];
            Speed *= 0.1f;
        } else {
            Speed = Actor->Velocity.Size();
        }
        if (Speed > 75.0f) {
            if (Speed >= 420.0f) {
                Factor = 2.0f;
            } else {
                Speed = (Speed - 75.0f) / 345.0f;
                if (1.0f <= Speed)
                    Speed = 1.0f;
                Factor = Speed + 1.0f;
            }
        }
    }
    return Factor;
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

// AEAIController::GetVisibility (0x29eea0) -- how well a place is seen from another one.
INT AEAIController::GetVisibility(const FVector &From, const FVector &Place)
{
    FLOAT MaxDistance = EPawn->StressInfos[0].MaxVisionDistance;
    FLOAT Distance = (Place - From).Size();
    FLOAT Light = XLevel->GetLuminosity(Place, 0, 0);
    if (Light < 10.0f)
        return 3;
    FLOAT Factor = GetDistanceFactor(Light, Distance, MaxDistance);
    return GetVisibilityLevel(GetFogFactor(Distance) * Factor * Light);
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

// AEAIController::GetPatrolInfo (0x29f240)
UEPatrolInfo *AEAIController::GetPatrolInfo(UEGoal *Goal, INT Index)
{
    return Level->Patrols(Goal->Index).Info(Index);
}

// AEAIController::GetDefaultFocus (0x29f670) -- a place in front of the character.
FVector AEAIController::GetDefaultFocus(UBOOL bAtFeet)
{
    FVector EyeLocation;
    FVector EyeDirection;
    FLOAT Distance = 400.0f;
    if (!bAtFeet)
        Distance = 500.0f;
    EPawn->GetEyeInfo(EyeLocation, EyeDirection, 0);
    FVector Focus;
    Focus = EPawn->Location + EPawn->Rotation.Vector() * Distance;
    if (bAtFeet)
        Focus.Z = EPawn->Location.Z - EPawn->CollisionHeight;
    else
        Focus.Z = EyeLocation.Z;
    return Focus;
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

// AEAIController::NoteEnemyDead (0x29fdf0) -- tells the manager that an enemy is dead and which one is left.
void AEAIController::NoteEnemyDead(UBOOL bUnused)
{
    if (Pattern && Pattern->bInAttack) {
        AIEvent.EventTarget = Enemy;
        AIEvent.EventType = AI_ENEMY_DEAD;
        AIEvent.iValue = iEnemy;
        if (EnemyInfo.Num() >= 2) {
            AIEvent.EventTarget = 0;
            for (INT i = 0; i < EnemyInfo.Num(); i++) {
                if (EnemyInfo(i).EPawn->Health > 0 && !IsEnemyUnconscious(i)) {
                    for (INT j = 0; j < EnemyInfo.Num(); j++) {
                        FEnemyInformation &Info = EnemyInfo(j);
                        if (Info.EPawn->Health > 0 && Info.LastKnownEnemyTime > 0.0f
                            && !IsEnemyUnconscious(j)) {
                            AIEvent.EventType = AI_COOP_DEAD;
                            AIEvent.EventTarget = EnemyInfo(j).EPawn;
                            AIEvent.iValue = j;
                            break;
                        }
                    }
                    break;
                }
            }
        }
        AIManager->AIEventCallBack(this, AIEvent);
    }
}

// AEAIController::GetEyeFocus (0x2a0cd0)
void AEAIController::GetEyeFocus(FVector &Focus)
{
    Focus = GetDefaultFocus(0);
}

// AEAIController::CanSetOffFeetIK (0x2a10f0)
UBOOL AEAIController::CanSetOffFeetIK()
{
    if (EPawn)
        return EPawn->eventCheckForSettingOffFeetIK();
    return 1;
}

// AEAIController::UnlockDoor (0x2a26b0)
void AEAIController::UnlockDoor(UBOOL bUnknown)
{
    if (CurrentSpecialInfo & 0x400) {
        if (bUnknown && IsJustBelow(CurrentZoneDoor, CurrentDoorMiddle))
            return;
        baseDoor = 0;
        if (DoorToBeClosed) {
            vCloseDoorMiddle = CurrentDoorMiddle;
            DoorCloseTriangle[0] = LockedTriangle[0];
            DoorCloseTriangle[1] = LockedTriangle[1];
            bShouldCloseDoor = 1;
            CloseDoorTimer = 0.2f;
        }
        CurrentZoneDoor = 0;
        CurrentDoorMiddle = GDefaultVector;
        UnLockTriangle();
        bNeedCheckForDoor = 1;
        iDestTriangleNeedingDoor = -1;
    }
}

// AEAIController::IsWaitingForDoor (0x2a27a0)
UBOOL AEAIController::IsWaitingForDoor()
{
    if (bProcessDoor && bWillUseDoor && IsJustBelow(baseDoor, vDoorMiddle)) {
        if (HasTriangleFlags(DoorTriangle[0], 0x400) || HasTriangleFlags(DoorTriangle[1], 0x400)) {
            if ((LockedTriangle[0] != DoorTriangle[0] || LockedTriangle[1] != DoorTriangle[1])
                && (LockedTriangle[1] != DoorTriangle[0] || LockedTriangle[0] != DoorTriangle[1]))
                return 1;
        }
    }
    return 0;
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

// AEAIController::IsDoorBlocked (0x2a28e0) -- whether something keeps the character from walking through a door.
UBOOL AEAIController::IsDoorBlocked(AEBaseDoor *Door)
{
    if (Door) {
        if (Door->Physics == PHYS_Trailer)
            return 1;
        if (Level->TimeSeconds - Door->LastTimePlayerEncroach < 1.0f) {
            if (Door->eStatus == DST_Closing) {
                if (Door->EncroachedPawn) {
                    INT Side = Door->GetLocationSide(Door->EncroachedPawn->Location, 0);
                    if (Door->GetLocationSide(vDoorSideLocation, 1) != Side)
                        return 1;
                }
            } else if (Door->eStatus == DST_Opening) {
                if (CurrentNavMesh->Triangles(CurrentNavIndex).Flags & 4) {
                    const FVector &Place = EPawn->Location;
                    FVector Way(CurrentDoorMiddle.X - Place.X, CurrentDoorMiddle.Y - Place.Y,
                        CurrentDoorMiddle.Z - Place.Z);
                    if (Way.Size2D() < 40.0f)
                        return 1;
                }
            }
        }
    }
    return 0;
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

// AEAIController::CanStandHere (0x2a40f0) -- whether the current triangle allows to stand upright.
UBOOL AEAIController::CanStandHere()
{
    if (CurrentNavIndex >= 0 && CurrentNavMesh->Triangles(CurrentNavIndex).bCrouchOnly)
        return 0;
    return 1;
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

// AEAIController::NoteEnemyLost (0x2a60d0) -- a change of an enemy's visibility reaches the manager.
void AEAIController::NoteEnemyLost(BYTE VisualEvent, INT EnemyIndex)
{
    EnemyInfo(EnemyIndex).LastEnemyVisualEvent = VisualEvent;
    if (!EnemyInfo(EnemyIndex).bEnemySeen) {
        UpdateEnemyInfo(EnemyIndex, 0, 0, 0, 0);
        return;
    }
    UpdateEnemyInfo(EnemyIndex, 0, 0, 0, 0);
    if (EnemyInfo(EnemyIndex).EPawn == Enemy) {
        ResetShooting();
        AIEvent.EventType = AI_LOST_ENEMY;
        AIEvent.EventTarget = EnemyInfo(EnemyIndex).EPawn;
        AIEvent.EventLocation = EnemyInfo(EnemyIndex).EPawn->Location;
        AIManager->AIEventCallBack(this, AIEvent);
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

// AEAIController::ChooseSubPath (0x2a6380) -- draws one of the ways from a point of a patrol to the next.
INT AEAIController::ChooseSubPath(UEGoal *Goal)
{
    INT Index = Goal->bFlagC ? Goal->IndexB + 1 : Goal->IndexB;
    UEPatrolInfo *Info = Level->Patrols(Goal->Index).Info(Index);
    INT Chosen = -1;
    while (Chosen == -1) {
        for (INT i = 0; i < 3; i++) {
            if (Info->SubPaths[i].Percent > 0 && appRand() % 100 <= Info->SubPaths[i].Percent) {
                Chosen = i;
                break;
            }
        }
    }
    Goal->IndexD = Chosen;
    return Chosen;
}

// AEAIController::StopMoving (0x2a71d0) -- ends the movement of the pawn and its animations.
void AEAIController::StopMoving(UBOOL bStopPawn)
{
    EPawn->CurrentYawDiff = 0.0f;
    EPawn->MovementRatio = 0.0f;
    if (EPawn->Mesh) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(EPawn->Mesh->MeshGetInstance(EPawn));
        if (Instance) {
            Instance->AnimBlendToAlpha(4, 0.0f, 0.2f, 1);
            Instance->AnimBlendToAlpha(5, 0.0f, 0.2f, 1);
            Instance->AnimBlendToAlpha(6, 0.0f, 0.2f, 1);
            Instance->AnimBlendToAlpha(7, 0.0f, 0.2f, 1);
        }
    }
    if (bStopPawn && (EPawn->Acceleration != GDefaultVector || EPawn->Velocity != GDefaultVector)) {
        eventStoppedMoving();
        EPawn->Acceleration = GDefaultVector;
        EPawn->Velocity = GDefaultVector;
        EPawn->GroundSpeed = 0.0f;
    }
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

// AEAIController::RemoveCloseController (0x2af610)
void AEAIController::RemoveCloseController(AEAIController *Other)
{
    for (INT i = 0; i < aoCloseControllers.Num(); i++) {
        if (aoCloseControllers(i) == Other) {
            aoCloseControllers.Remove(i);
            return;
        }
    }
}

// AEAIController::CollectFocusPoints (0x2b29a0) -- lists the points of the level that a character may look at.
void AEAIController::CollectFocusPoints()
{
    bFirstTime = 1;
    FocusPointList.Reset();
    for (INT i = 0; i < Level->InfoPoints.Num(); i++) {
        AEInfoPoint *Point = Level->InfoPoints(i);
        if (Point->bIsFocusPoint) {
            FFocusPoint Focus;
            Focus.infopoint = Point;
            Focus.bStillValidForPatrol = 1;
            Focus.bValidForNextFocus = 1;
            FocusPointList.AddItem(Focus);
        }
    }
    bListFilled = 1;
}
