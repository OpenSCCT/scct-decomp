// pattern.cpp -- AEPattern: the script that leads one or several characters
// The names, numbers and parameters of the script natives come from the retail script packages. A method that
// a native calls has the name of the native.

#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/app_text.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../camera/player_cam.h"
#include "../event_names.h"
#include "../mission/echelon_level_info.h"
#include "../mission/mission_manager.h"
#include "../mission/zone_info.h"
#include "../objects/action_component.h"
#include "../objects/changed_actor_manager.h"
#include "../objects/gameplay_object.h"
#include "../objects/laser_mic_volume.h"
#include "../pawn/ai_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"


// AEPattern::GotoPatternState (0x28cf10)
void AEPattern::GotoPatternState(FName State, FName JumpLabel, UBOOL bSafe, UBOOL bUnknown)
{
    if (bSafe && bPolling) {
        NextStateName = State;
        NextJumpLabel = JumpLabel;
        return;
    }
    bPolling = 0;
    NextStateName = NAME_None;
    NextJumpLabel = NAME_None;
    if (State != NAME_None)
        GotoState(State, bUnknown);
    if (JumpLabel != NAME_None && GotoLabel(JumpLabel, 1, 1))
        ProcessState(0);
}

// AEPattern::execLatentPlaySound (0x28d0c0) -- script native 1334.
void AEPattern::execLatentPlaySound(FFrame &Stack, void *const Result)
{
    P_GET_INT(iActor);
    P_GET_OBJECT(USound, Sound);
    P_GET_BYTE_OPTX(Slot, 0);
    P_GET_FLOAT_OPTX(Fade, 0.0f);
    P_GET_BYTE_OPTX(FadeType, 0);
    P_GET_FLOAT_OPTX(dbValue, 0.0f);
    P_GET_UBOOL_OPTX(Mask, 0);
    P_FINISH;

    static FName s_Malfunctioning(L"s_Malfunctioning", FNAME_Intrinsic);
    if (SoundActors[iActor]->bIsGamePlayObject && (((AEGameplayObject *)SoundActors[iActor])->HitPoints <= 0
        || SoundActors[iActor]->IsInState(s_Malfunctioning)))
        return;
    SoundActors[iActor]->PlayActorSound(Sound, Slot, Fade, FadeType, dbValue, Mask);
    GetStateFrame()->LatentAction = EPATTERN_PollWaitForSound;
    CurrentSpeech = Sound;
    CurrentCharacter = iActor;
}

// AEPattern::execProcessAI (0x28d2b0) -- script native 1416.
void AEPattern::execProcessAI(FFrame &Stack, void *const Result)
{
    P_FINISH;

    ProcessState(0);
}

// AEPattern::execWaitForGoal (0x28d2e0) -- script native 1410.
void AEPattern::execWaitForGoal(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Type);
    P_GET_INT_OPTX(CharacterIndex, 1);
    P_GET_NAME(Label);
    P_GET_NAME(GoalID);
    P_GET_UBOOL(bBlocking);
    P_GET_NAME(TransID);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[CharacterIndex];
    if (Member && Member->EPawn && Member->EPawn->Health > 0) {
        if (Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable()) {
            GetStateFrame()->LatentAction = EPATTERN_PollSleep;
            LatentFloat = 0.1f;
            return;
        }
        CurrentCharacter = CharacterIndex;
        CurrentJumpLabel = Label;
        CurrentGoalExpected = Type;
        CurrentGoalID = GoalID;
        CurrentTransKey = TransID;
        bPolling = 0;
        this->bBlocking = bBlocking;
        if (Member->EPawn && Member->EPawn->Health > 0)
            GetStateFrame()->LatentAction = EPATTERN_PollWaitForGoal;
        else
            GetStateFrame()->LatentAction = 0;
    } else {
        GetStateFrame()->LatentAction = EPATTERN_PollSleep;
        LatentFloat = 0.1f;
    }
}

// AEPattern::execWaitForBark (0x28d6f0) -- script native 2232.
void AEPattern::execWaitForBark(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(EventID);
    P_FINISH;

    WaitBarkID = EventID;
    GetStateFrame()->LatentAction = EPATTERN_PollWaitForBark;
}

// AEPattern::IsCurrentGoalDefault -- whether the goal list holds one goal or none
UBOOL AEPattern::IsCurrentGoalDefault()
{
    if (AI && AI->GoalList && AI->GoalList->pHead && AI->GoalList->pHead->Next)
        return 0;
    return 1;
}

// AEPattern::execIsCurrentGoalDefault (0x28dcb0) -- script native 2268.
void AEPattern::execIsCurrentGoalDefault(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsCurrentGoalDefault();
}

// AEPattern::execIsCurrentGoalFromScriptedPattern (0x28dd10) -- script native 3466.
void AEPattern::execIsCurrentGoalFromScriptedPattern(FFrame &Stack, void *const Result)
{
    P_FINISH;

    DWORD bResult = 0;
    if (AI && AI->GoalList && AI->GoalList->pHead)
        bResult = AI->GoalList->pHead->IsFromScriptedPattern();
    *(DWORD *)Result = bResult;
}

// AEPattern::execSwitchBehaviorIfNecessary (0x28dd90) -- script native 2258.
void AEPattern::execSwitchBehaviorIfNecessary(FFrame &Stack, void *const Result)
{
    P_GET_NAME(NewBehavior);
    P_FINISH;

    static FName NAME_BeginLabel(L"Begin", FNAME_Intrinsic);
    static FName NAME_ContinueLabel(L"ContinueBehavior", FNAME_Intrinsic);
}

// AEPattern::execIsDestinationReachable (0x28df70) -- script native 2339.
void AEPattern::execIsDestinationReachable(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(DestinationLocation);
    P_FINISH;

    DWORD bResult = 0;
    if (AI && AI->EPawn && AI->CurrentNavMesh) {
        INT Triangle;
        FVector Point;
        AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, DestinationLocation, Triangle, Point, -1, 1, 0, 0,
            0x1001);
        if (Triangle >= 0)
            bResult = 1;
    }
    *(DWORD *)Result = bResult;
}

// AEPattern::RemoveChangedActorPLUS (0x28e050)
void AEPattern::RemoveChangedActorPLUS(FEAIEvent aEAIEvent, UBOOL bRemoveFromChangedActors)
{
    if (aEAIEvent.bChangedActor && aEAIEvent.EventTarget && AI && AI->EPawn && AI->AIManager &&
        AI->AIManager->ChangedActorManager) {
        AI->AIManager->ChangedActorManager->AddToAcknowledgeList(AI->EPawn, aEAIEvent.EventTarget);
        AI->AIManager->AddToGroupAcknowledgeLists(AI->EPawn, aEAIEvent.EventTarget);
        if (bRemoveFromChangedActors)
            aEAIEvent.EventTarget->RemoveChangedActor(0);
    }
}

// AEPattern::IsRelatedEvent (0x28e0f0) -- whether a new event belongs to the one that is being handled.
UBOOL AEPattern::IsRelatedEvent(const FEAIEvent &CurrentEvent, const FEAIEvent &IncomingEvent)
{
    if (CurrentEvent.EventType == AI_CHANGED_FLYING_OBJECT && IncomingEvent.EventType == AI_HEAR_OBJECT &&
        !IncomingEvent.bOrganic && CurrentEvent.EventActor == IncomingEvent.EventTarget &&
        CurrentEvent.ReceivedTime + 4.0f > IncomingEvent.ReceivedTime)
        return 1;
    if (CurrentEvent.EventTarget && CurrentEvent.EventType == AI_HIT_BY_OBJECT &&
        IncomingEvent.EventType == AI_HIT_BY_OBJECT && CurrentEvent.EventTarget->bIsDoor &&
        CurrentEvent.EventTarget == IncomingEvent.EventTarget)
        return 1;
    return 0;
}

// AEPattern::execIsStressed (0x28e160) -- script native 3054.
void AEPattern::execIsStressed(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsStressed();
}

// AEPattern::execCheckForDrawGun (0x28e1b0) -- script native 3471.
void AEPattern::execCheckForDrawGun(FFrame &Stack, void *const Result)
{
    P_FINISH;

    CheckForDrawGun(0);
}

// AEPattern::IsBodyReachableForRevive (0x28e7b0) -- whether a character can stand close enough to a body.
// GoToLocation gets the place to go to.
UBOOL AEPattern::IsBodyReachableForRevive(AActor *body, FVector &GoToLocation)
{
    if (!body || !AI || !AI->EPawn)
        return 0;

    UENavMesh *NavMesh = AI->CurrentNavMesh;
    FVector Location = body->Location + FVector(0.0f, 0.0f, 35.0f);
    INT Triangle = -1;
    FVector Point;
    NavMesh->FindTriangle(AI->CurrentSubNavMesh, Location, Triangle, Point, -1, 1, 0, 0, 0x1001);
    if (Triangle < 0) {
        NavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, body->Location, Triangle, &Point, 0x1001, -1, 0, 0);
        if (Point != GDefaultVector && (Point - body->Location).Size() < 70.0f) {
            GoToLocation = Point;
            GoToLocation.Z = Point.Z + 10.0f;
            return 1;
        }
        return 0;
    }
    GoToLocation = Location;
    return 1;
}

// AEPattern::execSetEnemy (0x28e930) -- script native 2338.
void AEPattern::execSetEnemy(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_NAME(EnemyTag);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    if (Member && !(Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())) {
        AActor *Enemy = FindActorByTag(EnemyTag);
        if (Enemy != Member->EPawn && Enemy && Enemy->bIsPawn) {
            for (INT i = 0; i < Member->EnemyInfo.Num(); i++) {
                if (Member->EnemyInfo(i).EPawn == Enemy)
                    return;
            }
            Member->AddEnemy(Enemy);
            Member->UpdateEnemy(Enemy, 0, 1, 0, 0);
            Member->SelectEnemy(Enemy, 1, 1);
        }
    }
}

// AEPattern::execFollowerLeader (0x28ec90) -- script native 2336.
void AEPattern::execFollowerLeader(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bStart);
    P_GET_INT(MemberFollower);
    P_GET_INT_OPTX(MemberLeader, -1);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[MemberFollower];
    if (Member && Member->Pattern &&
        !(Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())) {
        AEAIController *Leader = 0;
        if (MemberLeader != -1) {
            Leader = (AEAIController *)Members[MemberLeader];
            if (!Leader || Leader->EPawn && Leader->EPawn->bDisableAI && Leader->EPawn->IsReallyDisable())
                return;
        }
        if (Member->Pattern) {
            if (bStart) {
                if (!Member->Pattern->Leader && !Member->Pattern->Follower && !Member->Pattern->HelpRequester &&
                    !Member->Pattern->Helper && Leader->Pattern && !Leader->Pattern->Leader &&
                    !Leader->Pattern->Follower && !Leader->Pattern->HelpRequester && !Leader->Pattern->Helper) {
                    Member->Pattern->bTeamFromPattern = 1;
                    Leader->Pattern->bTeamFromPattern = 1;
                    Member->Pattern->Leader = (AEAIPawn *)Leader->EPawn;
                    Leader->Pattern->Follower = (AEAIPawn *)Member->EPawn;
                    Member->AIEvent.EventType = AI_GO_STATE_FOLLOWER_FROMSCRIPTEDPATTERN;
                    Member->AIManager->AIEventCallBack(Member, Member->AIEvent);
                }
            } else {
                Member->Pattern->bTeamFromPattern = 0;
                if (Member->Pattern->Leader)
                    Leader = Member->Pattern->Leader->AI;
                if (Leader && Leader->Pattern) {
                    Leader->Pattern->bTeamFromPattern = 0;
                    Leader->Pattern->Follower = 0;
                }
                Member->AIEvent.EventType = AI_STOP_FOLLOW;
                Member->AIManager->AIEventCallBack(Member, Member->AIEvent);
            }
        }
    }
}

// AEPattern::execSendAIEvent (0x28ef00) -- script native 2333.
void AEPattern::execSendAIEvent(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_BYTE(aAIEventType);
    P_GET_NAME(RefActorTag);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    if (Member && Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())
        return;
    AActor *RefActor = FindActorByTag(RefActorTag);
    if (Member && Member->EPawn && Member->AIManager) {
        INT Type = aAIEventType;
        Member->AIEvent.EventType = Type;
        Member->AIEvent.EventActor = RefActor;
        if (RefActor)
            Member->AIEvent.EventLocation = RefActor->Location;
        if (Type == 0xbb) {
            Member->UpdateEnemy(Member->Enemy, 0, 1, 0, 0);
            Member->AIEvent.EventTarget = Member->Enemy;
        }
        Member->AIManager->AIEventCallBack(Member, Member->AIEvent);
    }
}

// AEPattern::execSetDistanceFog (0x28f060) -- script native 2332.
void AEPattern::execSetDistanceFog(FFrame &Stack, void *const Result)
{
    P_GET_NAME(ZoneTag);
    P_GET_FLOAT(_fStartDist);
    P_GET_FLOAT(_fEndDist);
    P_GET_FLOAT(_fDensity);
    P_GET_FLOAT(_fTargetDelay);
    P_FINISH;

    AActor *Zone = FindActorByTag(ZoneTag);
    if (Zone && Zone->IsA(AEZoneInfo::StaticClass()))
        ((AEZoneInfo *)Zone)->eventSetDistanceFog(_fStartDist, _fEndDist, _fDensity, _fTargetDelay);
}

// AEPattern::execCheckAlertLevel (0x28f1b0) -- script native 2330.
void AEPattern::execCheckAlertLevel(FFrame &Stack, void *const Result)
{
    P_GET_INT(AlertLevel);
    P_GET_NAME(JumpLabel);
    P_FINISH;

    if (AlertLevel == Level->CurrentAlertLevel && GotoLabel(JumpLabel, 1, 1))
        ProcessState(0);
}

// AEPattern::execAttacksNeverKill (0x28f250) -- script native 2329.
void AEPattern::execAttacksNeverKill(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bReset);
    P_FINISH;

    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    if (bReset)
        Info->SamsAttacksNeverKill = 0;
    else
        Info->SamsAttacksNeverKill = 1;
}

// AEPattern::execChangeSamMesh (0x28f2d0) -- script native 2328: does nothing.
void AEPattern::execChangeSamMesh(FFrame &Stack, void *const Result)
{
    P_GET_NAME(MeshName);
    P_FINISH;
}

// AEPattern::execFadeToBlack (0x28f320) -- script native 2320.
void AEPattern::execFadeToBlack(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bReverse);
    P_FINISH;

    APlayerController *Player = (APlayerController *)Members[0];
    if (Player->bIsPlayer) {
        if (Level->bMultiplayerMap) {
            for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++)
                Level->Game->pPlayerList(i)->VirtualSlot184(10, bReverse, 0);
        } else {
            Player->VirtualSlot184(10, bReverse, 0);
        }
    }
}

// AEPattern::execStopDisplayingSleep (0x28f3f0) -- script native 2275.
void AEPattern::execStopDisplayingSleep(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (Members[0]->bIsPlayer) {
        if (Level->bMultiplayerMap) {
            for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
                AEPlayerController *Player = (AEPlayerController *)Level->Game->pPlayerList(i);
                Player->MISSION->m_fCountdown = 0.0f;
                Player->VirtualSlot184(9, 0, 0);
            }
        } else {
            AEPlayerController *Player = (AEPlayerController *)Members[0];
            Player->MISSION->m_fCountdown = 0.0f;
            Player->VirtualSlot184(9, 0, 0);
        }
    }
}

// AEPattern::execGoToBaseAlert (0x28f4c0) -- script native 2274.
void AEPattern::execGoToBaseAlert(FFrame &Stack, void *const Result)
{
    P_GET_NAME(EAIZoneActorTag);
    P_FINISH;

    if (Level->CurrentAlertLevel != 3) {
        if (EAIZoneActorTag == NAME_None) {
            if (Level->EAIZones.Num() > 0 && Level->EAIZones(0)) {
                Level->CurrentAlertLevel = 3;
                Level->EAIZones(0)->StartAlarm(0, 0, Level->Game->pPlayerList(0)->Location, 1, 0);
                Level->VirtualSlot175(8, 0);
                if (((AEchelonLevelInfo *)Level)->LaserMicVolume)
                    ((AEchelonLevelInfo *)Level)->LaserMicVolume->Deactivated = 1;
            }
        } else {
            AEAIZone *Zone = (AEAIZone *)FindActorByTag(EAIZoneActorTag);
            if (Zone) {
                Level->CurrentAlertLevel = 3;
                Zone->StartAlarm(0, 0, Level->Game->pPlayerList(0)->Location, 1, 0);
                Level->VirtualSlot175(8, 0);
                if (((AEchelonLevelInfo *)Level)->LaserMicVolume)
                    ((AEchelonLevelInfo *)Level)->LaserMicVolume->Deactivated = 1;
            }
        }
    }
}

// AEPattern::execDisplaySleep (0x28f640) -- script native 2272.
void AEPattern::execDisplaySleep(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(SleepTime);
    P_FINISH;

    if (Members[0]->bIsPlayer) {
        if (Level->bMultiplayerMap) {
            for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
                AEPlayerController *Player = (AEPlayerController *)Level->Game->pPlayerList(i);
                Player->MISSION->m_fCountdown = SleepTime;
                Player->VirtualSlot184(9, 1, 0);
            }
        } else {
            AEPlayerController *Player = (AEPlayerController *)Members[0];
            Player->MISSION->m_fCountdown = SleepTime;
            Player->VirtualSlot184(9, 1, 0);
        }
    }
}

// AEPattern::execChangeNavigationMesh (0x28f730) -- script native 2269.
void AEPattern::execChangeNavigationMesh(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_NAME(NavMesh);
    P_GET_NAME(SubNavMesh);
    P_GET_NAME(RetreatHelperActorTag);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    if (Member && !(Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable()) &&
        Member->EPawn) {
        ANavMeshActor *Mesh = (ANavMeshActor *)FindActorByTag(NavMesh);
        if (Mesh) {
            Member->EPawn->PendingNavMesh = Mesh;
            Member->EPawn->PendingSubNavMesh = SubNavMesh;
            if (Member->EPawn->PendingSubNavMesh != Member->CurrentSubNavMesh) {
                Member->CurrentSubNavMesh = NAME_None;
                Member->AIEvent.EventType = AI_NAVMESH_CHANGED;
                Member->AIEvent.EventActor = FindActorByTag(RetreatHelperActorTag);
                Member->AIEvent.Label = SubNavMesh;
                Member->AIManager->AIEventCallBack(Member, Member->AIEvent);
            }
        }
    }
}

// AEPattern::execTriggerDynamicEvent (0x28f8a0) -- script native 2267.
void AEPattern::execTriggerDynamicEvent(FFrame &Stack, void *const Result)
{
    P_GET_NAME(DynamicEventID);
    P_FINISH;

    Level->TriggerDynamicEvent(DynamicEventID);
}

// AEPattern::execMultipleCheck (0x28f970) -- script native 2239.
void AEPattern::execMultipleCheck(FFrame &Stack, void *const Result)
{
    P_GET_INT(CT1);
    P_GET_INT(CT2);
    P_GET_INT(CT3);
    P_GET_INT(CT4);
    P_GET_INT(MS1);
    P_GET_INT(MS2);
    P_GET_INT(MS3);
    P_GET_INT(MS4);
    P_GET_INT(FS1);
    P_GET_INT(FS2);
    P_GET_INT(FS3);
    P_GET_INT(FS4);
    P_GET_INT(FV1);
    P_GET_INT(FV2);
    P_GET_INT(FV3);
    P_GET_INT(FV4);
    P_GET_NAME(JumpLabel);
    P_FINISH;

    MultipleCheck(CT1, CT2, CT3, CT4, MS1, MS2, MS3, MS4, FS1, FS2, FS3, FS4, FV1, FV2, FV3, FV4, JumpLabel);
}

// AEPattern::execShakeCamera (0x28fc50) -- script native 2236.
void AEPattern::execShakeCamera(FFrame &Stack, void *const Result)
{
    P_GET_INT(strength);
    P_GET_INT(speed);
    P_GET_INT(FadeOut);
    P_FINISH;

    AEPlayerController *Player = (AEPlayerController *)Members[0];
    if (Player->bIsPlayer)
        Player->m_camera->Shake(strength, speed, FadeOut, 0);
}

// AEPattern::execGoal_Default (0x290010) -- script native 1440.
void AEPattern::execGoal_Default(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_BYTE(Type);
    P_GET_NAME(GoalID);
    P_GET_BYTE(Priority);
    P_GET_VECTOR_OPTX(Location, GDefaultVector);
    P_GET_NAME(FocusTag);
    P_GET_NAME(TargetTag);
    P_GET_NAME(Tag);
    P_GET_NAME(Anim);
    P_GET_UBOOL(Flag);
    P_GET_FLOAT(value);
    P_GET_BYTE(MoveFlag);
    P_GET_VECTOR_OPTX(Direction, GDefaultVector);
    P_GET_BYTE(WaitFlags);
    P_GET_FLOAT(fValueE);
    P_GET_FLOAT_OPTX(fValueF, -1.0f);
    P_FINISH;

    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    FVector Focus(0, 0, 0);
    if (Member) {
        if (Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())
            return;
        if (!Member->bNotResponsive) {
            AActor *Target = FindActorByTag(TargetTag);
            if (Target)
                Location = Target->Location;
            AActor *FocusActor = FindActorByTag(FocusTag);
            if (FocusActor)
                Focus = FocusActor->Location;
            UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
            Goal->eType = Type;
            Goal->Priority = Priority;
            Goal->GoalID = GoalID;
            Goal->Location = Location;
            Goal->Direction = Direction;
            Goal->Focus = Focus;
            Goal->Target = Target;
            Goal->Tag = Tag;
            Goal->Anim = Anim;
            Goal->bFlag = Flag;
            Goal->fValue = value;
            Goal->MoveFlag = MoveFlag;
            Goal->WaitFlag = WaitFlags;
            Goal->fValueE = fValueE;
            Goal->fValueF = fValueF;
            Member->AddGoal(Goal, 1);
            return;
        }
    }
    GetStateFrame()->LatentAction = EPATTERN_PollSleep;
    LatentFloat = 0.1f;
}

// AEPattern::execGotoPatternLabel (0x290c50) -- script native 1434.
void AEPattern::execGotoPatternLabel(FFrame &Stack, void *const Result)
{
    P_GET_NAME(JumpLabel);
    P_FINISH;

    GotoState(NAME_Pattern);
    if (GotoLabel(JumpLabel, 1, 1))
        ProcessState(0);
}

// AEPattern::execGotoPatternState (0x290f50) -- script native 1432.
void AEPattern::execGotoPatternState(FFrame &Stack, void *const Result)
{
    P_GET_NAME(State);
    P_GET_NAME(JumpLabel);
    P_GET_UBOOL(bSafe);
    P_FINISH;

    GotoPatternState(State, JumpLabel, bSafe, 0);
}

// AEPattern::execJump (0x291000) -- script native 1430.
void AEPattern::execJump(FFrame &Stack, void *const Result)
{
    P_GET_NAME(JumpLabel);
    P_FINISH;

    if (GotoLabel(JumpLabel, 1, 1))
        ProcessState(0);
}

// AEPattern::execCheckFlags (0x291070) -- script native 1429.
void AEPattern::execCheckFlags(FFrame &Stack, void *const Result)
{
    P_GET_INT(Variable);
    P_GET_UBOOL(bCheck);
    P_GET_NAME(JumpLabel);
    P_FINISH;

    if (Variable == bCheck)
        GotoLabel(JumpLabel, 1, 1);
}

// AEPattern::execCheckVariables (0x291130) -- script native 2271.
void AEPattern::execCheckVariables(FFrame &Stack, void *const Result)
{
    P_GET_INT(LeftOperand);
    P_GET_BYTE(Operator);
    P_GET_INT(RightOperand);
    P_GET_NAME(JumpLabel);
    P_FINISH;

    if (Operator == PEDOT_Equal) {
        if (LeftOperand != RightOperand)
            return;
    } else if (Operator == PEDOT_NotEqual) {
        if (LeftOperand == RightOperand)
            return;
    } else if (Operator == PEDOT_GreaterThen) {
        if (LeftOperand <= RightOperand)
            return;
    } else if (Operator == PEDOT_GreaterThenOrEqual) {
        if (LeftOperand < RightOperand)
            return;
    } else if (Operator == PEDOT_LessThen) {
        if (LeftOperand >= RightOperand)
            return;
    } else {
        if (LeftOperand > RightOperand)
            return;
    }
    GotoLabel(JumpLabel, 1, 1);
}

// AEPattern::execSetFlags (0x291250) -- script native 1428.
void AEPattern::execSetFlags(FFrame &Stack, void *const Result)
{
    P_GET_INT_REF(Variable);
    P_GET_UBOOL(value);
    P_FINISH;

    *Variable = value;
}

// AEPattern::execChangeVariableValue (0x2912f0) -- script native 2270.
void AEPattern::execChangeVariableValue(FFrame &Stack, void *const Result)
{
    P_GET_INT_REF(Variable);
    P_GET_INT(value);
    P_GET_BYTE(ModType);
    P_FINISH;

    if (ModType == PEDVMT_SetTo)
        *Variable = value;
    else if (ModType == PEDVMT_IncreaseBy)
        *Variable += value;
    else
        *Variable -= value;
}

// AEPattern::execDisableMessages (0x291470) -- script native 1427.
void AEPattern::execDisableMessages(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bDisableAIEvents);
    P_GET_UBOOL(bDisableTriggers);
    P_FINISH;

    bDisableMessages = bDisableAIEvents;
    bDisableEventTrigger = bDisableTriggers;
}

// AEPattern::execWaitForSound (0x2916b0) -- script native 1336.
void AEPattern::execWaitForSound(FFrame &Stack, void *const Result)
{
    P_GET_INT(CharacterIndex);
    P_GET_OBJECT(USound, Sound);
    P_FINISH;

    if (XLevel->Engine->Audio) {
        CurrentSpeech = Sound;
        CurrentCharacter = CharacterIndex;
        GetStateFrame()->LatentAction = EPATTERN_PollWaitForSound;
    }
}

// AEPattern::execGOAL_MoveTo (0x291930) -- script native 1442.
void AEPattern::execGOAL_MoveTo(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_INT(Priority);
    P_GET_VECTOR(Location);
    P_GET_BYTE(MoveFlag);
    P_GET_VECTOR_OPTX(Focus, GDefaultVector);
    P_GET_UBOOL(bForcedPath);
    P_GET_UBOOL(bBackward);
    P_GET_UBOOL(bUseCoverPath);
    P_GET_UBOOL(bShoot);
    P_GET_NAME(Anim);
    P_GET_FLOAT(speed);
    P_GET_NAME(BlenOverAnim);
    P_GET_UBOOL(bInfiniteBlendOver);
    P_GET_NAME(BlenOverBone);
    P_GET_UBOOL(bUseShortestEnemy);
    P_GET_UBOOL_OPTX(bStopAtGoal, 1);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    if (MoveFlag == MOVE_StandWalkSearch && IsStressed())
        MoveFlag = MOVE_StandWalkSearchStressed;
    Goal->GoalID = GoalID;
    Goal->eType = GOAL_MoveTo;
    Goal->Priority = Priority;
    Goal->Location = Location;
    Goal->MoveFlag = MoveFlag;
    Goal->bFlagB = bForcedPath;
    Goal->bFlagC = bBackward;
    Goal->Focus = Focus;
    Goal->bFlagD = bUseCoverPath;
    Goal->bFlagE = bShoot;
    Goal->Anim = Anim;
    Goal->fValue = speed;
    Goal->fValueD = -1.0f;
    Goal->AnimB = BlenOverAnim;
    Goal->bFlagF = bInfiniteBlendOver;
    Goal->Tag = BlenOverBone;
    Goal->FocusB = GDefaultVector;
    Goal->fValueB = 0.0f;
    Goal->bFlagH = bUseShortestEnemy;
    Goal->bFlagI = bStopAtGoal;
    AI->AddGoal(Goal, 0);
}

// AEPattern::execGOAL_Wait (0x291d30) -- script native 1443.
void AEPattern::execGOAL_Wait(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_INT(Priority);
    P_GET_BYTE(WaitFlag);
    P_GET_VECTOR_OPTX(Focus, GDefaultVector);
    P_GET_FLOAT(Timer);
    P_GET_NAME(LoopAnim);
    P_GET_OBJECT(AActor, Target);
    P_GET_FLOAT(BlendToAlpha);
    P_GET_UBOOL(bAimAtFocus);
    P_GET_NAME(OverlayBone);
    P_GET_UBOOL(bNoResetBlendChannel);
    P_GET_FLOAT_OPTX(fSpeedRatio, -1.0f);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->GoalID = GoalID;
    Goal->eType = GOAL_Wait;
    Goal->Priority = Priority;
    Goal->Target = Target;
    Goal->Focus = Focus;
    Goal->Anim = LoopAnim;
    Goal->fValue = Timer;
    Goal->WaitFlag = WaitFlag;
    Goal->MoveFlag = WaitFlag;
    Goal->fValueB = BlendToAlpha;
    Goal->bFlagC = bAimAtFocus;
    Goal->Tag = OverlayBone;
    Goal->bFlagG = bNoResetBlendChannel;
    Goal->fValueF = fSpeedRatio;
    AI->AddGoal(Goal, 0);
}

// AEPattern::execGOAL_Anim (0x292000) -- script native 1444.
void AEPattern::execGOAL_Anim(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_NAME(TransID);
    P_GET_INT_OPTX(Priority, 10);
    P_GET_NAME(Anim);
    P_GET_BYTE(WaitFlag);
    P_GET_OBJECT(AActor, Target);
    P_GET_VECTOR_OPTX(Focus, GDefaultVector);
    P_GET_UBOOL(bBackward);
    P_GET_FLOAT(ForwardDist);
    P_GET_VECTOR_OPTX(Location, AI->EPawn->Location);
    P_GET_VECTOR_OPTX(dir, GDefaultVector);
    P_GET_UBOOL_OPTX(bTween, 1);
    P_GET_NAME(OverlayBone);
    P_GET_INT_OPTX(DynEventIdx, -1);
    P_GET_UBOOL(bRootMotion);
    P_GET_UBOOL(bDummyAttach);
    P_GET_UBOOL(bMirrorAnim);
    P_GET_UBOOL(bLookAtDuringAnim);
    P_GET_UBOOL(bFastHurtAnim);
    P_GET_NAME(TagE);
    P_GET_FLOAT_OPTX(AnimRate, 1.0f);
    P_GET_FLOAT_OPTX(TweeningTime, 0.2f);
    P_GET_UBOOL(bAccelerateIfInAttack);
    P_GET_UBOOL(bErasable);
    P_GET_INT_OPTX(iNumCycles, 1);
    P_GET_UBOOL(bHeadFocus);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->GoalID = GoalID;
    Goal->TransKey = TransID;
    Goal->eType = GOAL_Anim;
    Goal->Priority = Priority;
    Goal->Location = Location;
    Goal->Direction = dir;
    Goal->Anim = Anim;
    Goal->WaitFlag = WaitFlag;
    Goal->Target = Target;
    Goal->Focus = Focus;
    Goal->bFlagB = bBackward;
    Goal->fValueB = ForwardDist;
    Goal->fValueC = AnimRate;
    Goal->bFlagC = bTween;
    Goal->TagC = OverlayBone;
    Goal->IndexB = DynEventIdx;
    Goal->bFlag = bRootMotion;
    Goal->bFlagE = bDummyAttach;
    Goal->bFlagA = bMirrorAnim;
    Goal->bFlagG = bLookAtDuringAnim;
    Goal->IndexC = iNumCycles;
    Goal->bFlagH = bFastHurtAnim;
    Goal->TagE = TagE;
    Goal->fValueE = TweeningTime;
    Goal->bFlagK = bAccelerateIfInAttack;
    Goal->bFlagL = bErasable;
    Goal->bFlagO = bHeadFocus;
    if (Goal->MoveFlag == MOVE_NotSpecified) {
        if (AI->EPawn->bWantsToCrouch || AI->EPawn->bIsCrouched)
            Goal->MoveFlag = MOVE_CrouchWalk;
        else
            Goal->MoveFlag = MOVE_StandWalk;
    }
    AI->AddGoal(Goal, 0);
}

// AEPattern::execGOAL_Shoot (0x292620) -- script native 2223.
void AEPattern::execGOAL_Shoot(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_INT(Priority);
    P_GET_OBJECT(AActor, Target);
    P_GET_BYTE(WaitFlag);
    P_GET_UBOOL(bForceFire);
    P_GET_NAME(Anim);
    P_GET_FLOAT(Timer);
    P_GET_VECTOR_OPTX(StrictFocus, GDefaultVector);
    P_GET_UBOOL(bSpecialFire);
    P_GET_UBOOL(bCoverFire);
    P_GET_UBOOL(bNoTween);
    P_GET_UBOOL(bForceGunUp);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->GoalID = GoalID;
    Goal->eType = GOAL_Shoot;
    Goal->Priority = Priority;
    Goal->Anim = Anim;
    Goal->WaitFlag = WaitFlag;
    Goal->MoveFlag = WaitFlag;
    Goal->Target = Target;
    Goal->bFlag = bForceFire;
    Goal->fValue = Timer;
    Goal->Focus = StrictFocus;
    Goal->bFlagB = bSpecialFire;
    Goal->bFlagE = bCoverFire;
    Goal->bFlagH = bForceGunUp;
    Goal->Index = bNoTween;
    AI->AddGoal(Goal, 0);
}

// AEPattern::execGOAL_UseMachinery (0x292910) -- script native 1447.
void AEPattern::execGOAL_UseMachinery(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_INT(Priority);
    P_GET_OBJECT(AActor, Target);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->GoalID = GoalID;
    Goal->eType = GOAL_UseMachinery;
    Goal->Priority = Priority;
    Goal->Target = Target;
    AI->AddGoal(Goal, 0);
}

// AEPattern::execUpdateBehavior (0x292c60) -- script native 2250.
void AEPattern::execUpdateBehavior(FFrame &Stack, void *const Result)
{
    P_GET_INT(BehaviorID);
    P_GET_STRUCT(FEAIEvent, NewEvent);
    P_FINISH;

    for (INT i = 0; i < BehaviorList.Num(); i++) {
        if (BehaviorList(i).BehaviorID == BehaviorID) {
            NewEvent.Label = BehaviorList(i).Label;
            NewEvent.StateName = BehaviorList(i).StateName;
            NewEvent.bOrganic = BehaviorList(i).bOrganic;
            NewEvent.Zone = BehaviorList(i).Zone;
            NewEvent.BehaviorID = BehaviorList(i).BehaviorID;
            NewEvent.OwnerID = BehaviorList(i).OwnerID;
            BehaviorList(i) = NewEvent;
            return;
        }
    }
}

// AEPattern::SendAIMessage -- gives the event to the manager as if the character had noticed it
void AEPattern::SendAIMessage(AActor *npc, FEAIEvent AIEvent)
{
    if (npc && npc->bIsNPCPawn && ((APawn *)npc)->Controller) {
        AEAIController *Receiver = (AEAIController *)((APawn *)npc)->Controller;
        Receiver->AIManager->AIEventCallBack(Receiver, AIEvent);
    }
}

// AEPattern::execSendAIMessage (0x292da0) -- script native 2262.
void AEPattern::execSendAIMessage(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, npc);
    P_GET_STRUCT(FEAIEvent, AIEvent);
    P_FINISH;

    SendAIMessage(npc, AIEvent);
}

// AEPattern::execIsEventOrganic (0x292e60) -- script native 2179.
void AEPattern::execIsEventOrganic(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FEAIEvent, aiType);
    P_FINISH;

    DWORD bResult = 0;
    if (aiType.EventType == AI_HEAR_LITTLE_VOICE || aiType.EventType == AI_HEAR_VOICE ||
        aiType.EventType == AI_HEAR_SHOUT || aiType.EventType == AI_HEAR_WHISTLE ||
        aiType.EventType == AI_HEAR_QUIET_FOOTSTEP || aiType.EventType == AI_HEAR_HEAVY_FOOTSTEP ||
        aiType.EventType == AI_SEE_ENEMY_BARELY || aiType.EventType == AI_SEE_ENEMY_SHADOW ||
        aiType.EventType == AI_SEE_ENEMY_MIRROR || aiType.EventType == AI_SEE_ENEMY_PARTIALLY ||
        aiType.EventType == AI_SEE_ENEMY_MOSTLY)
        bResult = 1;
    else if (aiType.EventType == AI_HEAR_OBJECT && aiType.iValue == AI_HEAR_RICOCHET)
        bResult = 1;
    *(DWORD *)Result = bResult;
}

// AEPattern::execRemoveChangedActorPLUS (0x292f40) -- script native 3469.
void AEPattern::execRemoveChangedActorPLUS(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FEAIEvent, aEAIEvent);
    P_GET_UBOOL_OPTX(bRemoveFromChangedActors, 1);
    P_FINISH;

    RemoveChangedActorPLUS(aEAIEvent, bRemoveFromChangedActors);
}

// AEPattern::execIsRelatedEvent (0x292fe0) -- script native 3470.
void AEPattern::execIsRelatedEvent(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FEAIEvent, CurrentEvent);
    P_GET_STRUCT(FEAIEvent, IncomingEvent);
    P_FINISH;

    *(DWORD *)Result = IsRelatedEvent(CurrentEvent, IncomingEvent);
}

// AEPattern::execIsBodyReachableForRevive (0x2932d0) -- script native 3487.
void AEPattern::execIsBodyReachableForRevive(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, body);
    P_GET_VECTOR_REF(GoToLocation);
    P_FINISH;

    *(DWORD *)Result = IsBodyReachableForRevive(body, *GoToLocation);
}

// AEPattern::execEndMission (0x293750) -- script native 2238.
void AEPattern::execEndMission(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bMissionComplete);
    P_GET_INT(iFailureType);
    P_FINISH;

    AEPlayerController *Player = (AEPlayerController *)Members[0];
    if (Player->bIsPlayer) {
        if (Level->bMultiplayerMap)
            ((AEPlayerController *)Level->Game->pPlayerList(0))->eventEndMissionCoop(bMissionComplete, iFailureType);
        else
            Player->eventEndMission(bMissionComplete, iFailureType);
    }
}

// AEPattern::execCheckNPCState (0x293810) -- script native 2235.
void AEPattern::execCheckNPCState(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_NAME(JumpLabel);
    P_GET_BYTE(NPCState);
    P_FINISH;

    CheckNPCState(MemberIndex, JumpLabel, (eNPCState)NPCState);
}

// AEPattern::execSetStaticBlend (0x2938c0) -- script native 1446.
void AEPattern::execSetStaticBlend(FFrame &Stack, void *const Result)
{
    static FName s_BSpine1(L"B Spine1", FNAME_Intrinsic);

    P_GET_NAME(Anim);
    P_GET_FLOAT(Alpha);
    P_GET_NAME_OPTX(RootBone, s_BSpine1);
    P_FINISH;

    if (AI && AI->EPawn) {
        if (Alpha != 0.0f) {
            AI->EPawn->BlendAnimOverCurrent(Anim, Alpha, RootBone, 1.0f, 0.5f, 18, 0, 0.1f, 0, -1.0f);
        } else if (AI->EPawn->Mesh) {
            USkeletalMeshInstance *Instance =
                Cast<USkeletalMeshInstance>(AI->EPawn->Mesh->MeshGetInstance(AI->EPawn));
            Instance->AnimBlendToAlpha(18, 0.0f, 0.5f, 1);
        }
    }
}

// AEPattern::execSendUnrealEvent (0x293a30) -- script native 1436.
void AEPattern::execSendUnrealEvent(FFrame &Stack, void *const Result)
{
    P_GET_NAME(EventName);
    P_GET_NAME(EventID);
    P_FINISH;

    eventTriggerEvent(EventName, this, 0, EventID);
}

// AEPattern::execResetGoals (0x293ae0) -- script native 1426.
void AEPattern::execResetGoals(FFrame &Stack, void *const Result)
{
    P_GET_INT(CharacterIndex);
    P_GET_NAME(GoalID);
    P_GET_UBOOL_OPTX(bKeepReactions, 1);
    P_GET_UBOOL(bKeepLowerPriority);
    P_GET_INT_OPTX(MinPriority, 1410065408);
    P_FINISH;

    ResetGoals(CharacterIndex, bKeepReactions, GoalID, bKeepLowerPriority, MinPriority);
}

// AEPattern::ResetBehaviors
void AEPattern::ResetBehaviors()
{
    BehaviorList.ArrayNum = 0;
}

// AEPattern::execResetBehaviors (0x295500) -- script native 2246.
void AEPattern::execResetBehaviors(FFrame &Stack, void *const Result)
{
    P_FINISH;

    ResetBehaviors();
}

// AEPattern::GetTopBehaviorID -- the number of the current behaviour, or -1
INT AEPattern::GetTopBehaviorID()
{
    INT BehaviorID = -1;
    if (BehaviorList.Num() > 0)
        BehaviorID = BehaviorList(0).BehaviorID;
    return BehaviorID;
}

// AEPattern::execGetTopBehaviorID (0x295540) -- script native 2254.
void AEPattern::execGetTopBehaviorID(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(INT *)Result = GetTopBehaviorID();
}

// AEPattern::execNPCInert (0x295590) -- script native 2259.
void AEPattern::execNPCInert(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArrayNoInit<FEAIEvent> &Behaviors = BehaviorList;
    Behaviors.ArrayNum = 0;
    ResetPattern();
}

// AEPattern::execSetStress (0x2955d0) -- script native 2180.
void AEPattern::execSetStress(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->EPawn && !AI->EPawn->bCannotStress) {
        Stress_ReactionStep = Max<INT>(4, Stress_ReactionStep);
        CheckForDrawGun(0);
    }
}

// AEPattern::execAddNote (0x2958b0) -- script native 2331.
void AEPattern::execAddNote(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(section);
    P_GET_STR(Key);
    P_FINISH;

    AEPlayerController *Player = Members[0]->bIsPlayer ? (AEPlayerController *)Members[0] : 0;
    if (Player && Player->MISSION)
        Player->MISSION->AddNote(Package, section, Key);
}

// AEPattern::execTeleport (0x295a80) -- script native 2265.
void AEPattern::execTeleport(FFrame &Stack, void *const Result)
{
    P_GET_INT(MemberIndex);
    P_GET_NAME(TeleportToActorTag);
    P_GET_UBOOL(bDisableIt);
    P_GET_UBOOL(bGhostIt);
    P_GET_NAME(EAIZoneActorTag);
    P_FINISH;

    Teleport(MemberIndex, TeleportToActorTag, bDisableIt, bGhostIt, EAIZoneActorTag);
}

// AEPattern::execAddObjectiveToMission (0x295c00) -- script native 3333.
void AEPattern::execAddObjectiveToMission(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(section);
    P_GET_STR(Key);
    P_GET_STR(ID);
    P_GET_BYTE(Type);
    P_GET_INT(ratingpt);
    P_GET_BYTE_OPTX(rule, 0);
    P_GET_FLOAT_OPTX(TimeLimit, 0.0f);
    P_GET_INT_OPTX(ObjectivePriority, 0);
    P_GET_STR_OPTX(detailkey, L"");
    P_FINISH;

    AEPlayerController *Player = (AEPlayerController *)Members[0];
    if (Player->bIsPlayer) {
        Player->MISSION->ObjectiveAdd(Package, section, Key, ID, (ePSObjectiveType)Type, ratingpt,
            (ePSObjectiveRule)rule, TimeLimit, ObjectivePriority, detailkey);
    }
}

// AEPattern::EventJump (0x296070) -- goes to a label at once, or after the current conversation.
void AEPattern::EventJump(FName JumpLabel)
{
    if (CurrConvType == 0) {
        if (GotoLabel(JumpLabel, 1, 1)) {
            StopPolling();
            ProcessState(0);
        }
    } else {
        BackupLabels.AddItem(JumpLabel);
    }
}

// AEPattern::execGOAL_Throw (0x2960c0) -- script native 1445.
void AEPattern::execGOAL_Throw(FFrame &Stack, void *const Result)
{
    P_GET_NAME(GoalID);
    P_GET_INT(Priority);
    P_GET_STR(ObjectType);
    P_GET_NAME(Anim);
    P_GET_VECTOR(Target);
    P_GET_FLOAT_OPTX(ReleasePercentage, 1.0f);
    P_GET_FLOAT_OPTX(ExplodeTime, 2.0f);
    P_GET_UBOOL_OPTX(bIsUnderThrow, 1);
    P_GET_UBOOL_OPTX(bIsLeftThrow, 1);
    P_GET_UBOOL(bAlreadyExists);
    P_GET_OBJECT(AActor, Object);
    P_FINISH;

    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->GoalID = GoalID;
    Goal->eType = GOAL_ThrowGrenade;
    Goal->Priority = Priority;
    Goal->Tag = FName(*ObjectType, FNAME_Add);
    Goal->Anim = Anim;
    Goal->Focus = Target;
    Goal->fValue = ReleasePercentage;
    Goal->fValueB = ExplodeTime;
    Goal->bFlagB = bIsUnderThrow;
    Goal->bFlagC = bIsLeftThrow;
    Goal->bFlagD = bAlreadyExists;
    Goal->Target = Object;
    AI->AddGoal(Goal, 0);
}

// AEPattern::execPopUpMessage (0x2964f0) -- script native 3472.
void AEPattern::execPopUpMessage(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(section);
    P_GET_STR(Key);
    P_GET_UBOOL_OPTX(bTraining, 1);
    P_GET_UBOOL_OPTX(bPropagate, 0);
    P_FINISH;

    const TCHAR *Message = Localize(*section, *Key, *Package, 0, 0, 1);
    AEPlayerController *Player = (AEPlayerController *)Members[0];
    if (Player->bIsPlayer) {
        if (Level->bMultiplayerMap) {
            if (bTraining) {
                UBOOL bHighRes = 0;
                for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
                    if (((AEPlayerController *)Level->Game->pPlayerList(i))->IsUsingHighResObject())
                        bHighRes = 1;
                }
                for (INT j = 0; j < Level->Game->pPlayerList.Num(); j++)
                    Level->Game->pPlayerList(j)->VirtualSlot184(21, (INT)Message, bHighRes);
            } else {
                for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
                    if (bPropagate) {
                        Player = (AEPlayerController *)Level->Game->pPlayerList(i);
                        Player->MISSION->SetMessage(Message);
                        Player->VirtualSlot184(23, (INT)Message, 0);
                    } else if (Player == Level->Game->pPlayerList(i)) {
                        Player->MISSION->SetMessage(Message);
                        Player->VirtualSlot184(23, (INT)Message, 0);
                        break;
                    }
                }
            }
        } else if (bTraining) {
            Player->VirtualSlot184(21, (INT)Message, 0);
        } else {
            Player->MISSION->SetMessage(Message);
            Player->VirtualSlot184(23, (INT)Message, 0);
        }
    }
}

// AEPattern::execEnd (0x296bc0) -- script native 1433.
void AEPattern::execEnd(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (BackupLabels.Num() > 0 && !CurrConvType) {
        FName Label = BackupLabels(0);
        BackupLabels.Remove(0);
        EventJump(Label);
        return;
    }
    TArrayNoInit<FName> &Labels = BackupLabels;
    Labels.ArrayNum = 0;
    if (bIsRunning)
        eventClose(0);
    Stack.Code = 0;
}

// AEPattern::execEventJump (0x296ce0) -- script native 1431.
void AEPattern::execEventJump(FFrame &Stack, void *const Result)
{
    P_GET_NAME(JumpLabel);
    P_FINISH;

    EventJump(JumpLabel);
}

// AEPattern::execSendPreAttackPatternEvent (0x296d80) -- script native 2226.
void AEPattern::execSendPreAttackPatternEvent(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (!bPreAttackDone) {
        bPreAttackDone = 1;
        if (AI && AI->EPawn) {
            AI->EPawn->DropAttachedItems(1);
            AI->EPawn->StopAllSoundsActor(1, 0, 0);
        }
        if (AI->EPawn->PreAttackT.PatternID != NAME_None && AI->EPawn->PreAttackT.JumpLabel != NAME_None)
            SendPatternEvent(AI->EPawn->PreAttackT.PatternID, AI->EPawn->PreAttackT.JumpLabel, 0);
    }
}

// AEPattern::execAddCurrentBehaviorToTop (0x298b50) -- script native 2256.
void AEPattern::execAddCurrentBehaviorToTop(FFrame &Stack, void *const Result)
{
    P_GET_NAME(StateName);
    P_GET_NAME(Label);
    P_GET_STRUCT_OPTX(FEAIEvent, AIEvent, StateEvent);
    P_GET_INT_OPTX(OwnerID, -1);
    P_FINISH;

    AddCurrentBehaviorToTop(StateName, Label, AIEvent, OwnerID);
}

// AEPattern::execSpeech (0x298ca0) -- script native 1407.
void AEPattern::execSpeech(FFrame &Stack, void *const Result)
{
    P_GET_STR(Text);
    P_GET_OBJECT(USound, SoundData);
    P_GET_INT(CharacterIndex);
    P_GET_BYTE(Event);
    P_GET_BYTE(Type);
    P_GET_FLOAT(progression);
    P_GET_UBOOL(bGameOver);
    P_FINISH;

    Speak(Text, SoundData, CharacterIndex, Event, progression, bGameOver);
}

// AEPattern::AddBehavior (0x299180) -- puts an event with its state and label on the list of behaviours. The help for
// another character comes first.
void AEPattern::AddBehavior(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID, UBOOL bInsertAfterCurrent)
{
    static FName StartSecondBranch(L"StartSecondBranch", FNAME_Intrinsic);
    static FName Begin(L"Begin", FNAME_Intrinsic);

    if (!AI)
        return;
    AIEvent.bFinished = 0;
    if (AI->CurrentNavMesh) {
        INT Triangle;
        FVector Point;
        AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, AIEvent.EventLocation, Triangle, Point, -1, 1, 0, 0,
            0x1001);
        if (Triangle < 0)
            AI->CurrentNavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, AIEvent.EventLocation, Triangle,
                0, 0x1001, -1, 0, 0);
        AIEvent.Zone = AI->CurrentNavMesh->FindZoneOfTriangle(Triangle, -1);
    } else {
        AIEvent.Zone = -1;
    }

    INT i;
    if (Label == StartSecondBranch && BehaviorList.Num() > 1) {
        for (i = 0; i < BehaviorList.Num(); i++) {
            if (AIEvent.Zone == BehaviorList(i).Zone)
                return;
        }
    }

    AI->AIManager->BehaviorID++;
    AIEvent.BehaviorID = AI->AIManager->BehaviorID;
    AIEvent.StateName = StateName;
    AIEvent.Label = Label;
    AIEvent.OwnerID = OwnerID;
    if (StateName != StateDoor && StateName != StateLadder) {
        RemoveOldBehaviors(1, 0);
    } else {
        for (i = 0; i < BehaviorList.Num(); i++) {
            FEAIEvent &Behavior = BehaviorList(i);
            Behavior.bFinished = 0;
        }
    }

    if (AIEvent.EventType == AI_HELP_REQUEST)
        InsertHelpBehavior(AIEvent, bInsertAfterCurrent);
    else if (AIEvent.StateName == Search)
        InsertSearchBehavior(AIEvent, bInsertAfterCurrent);
    else if (AIEvent.StateName == Revive)
        InsertReviveBehavior(AIEvent, bInsertAfterCurrent);
    else
        InsertBehavior(AIEvent, bInsertAfterCurrent);

    INT Index = 0;
    while (Index < BehaviorList.Num()) {
        if (BehaviorList(Index).StateName == StateProvideHelp) {
            FEAIEvent Event = BehaviorList(Index);
            BehaviorList.Remove(Index);
            BehaviorList.Insert(0);
            BehaviorList(0) = Event;
            return;
        }
        Index++;
    }
}

// AEPattern::execAddBehavior (0x299510) -- script native 2247.
void AEPattern::execAddBehavior(FFrame &Stack, void *const Result)
{
    P_GET_NAME(StateName);
    P_GET_NAME(Label);
    P_GET_STRUCT_OPTX(FEAIEvent, AIEvent, StateEvent);
    P_GET_INT_OPTX(OwnerID, -1);
    P_GET_UBOOL(bInsertAfterCurrent);
    P_FINISH;

    AddBehavior(StateName, Label, AIEvent, OwnerID, bInsertAfterCurrent);
}

// AEPattern::execSendPreSearchPatternEvent (0x299e90) -- script native 2225.
void AEPattern::execSendPreSearchPatternEvent(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (!bPreSearchDone) {
        bPreSearchDone = 1;
        if (AI && AI->EPawn) {
            AI->EPawn->DropAttachedItems(0);
            AI->EPawn->StopAllSoundsActor(1, 0, 0);
        }
        if (AI->EPawn->PreSearchT.PatternID != NAME_None && AI->EPawn->PreSearchT.JumpLabel != NAME_None)
            SendPatternEvent(AI->EPawn->PreSearchT.PatternID, AI->EPawn->PreSearchT.JumpLabel, 0);
        static FName s_Begin(L"Begin", FNAME_Intrinsic);
        for (INT i = 0; i < AI->EPawn->PreSearchA.Num(); i++) {
            AEGameplayObject *Object = (AEGameplayObject *)AI->EPawn->PreSearchA(i).ObjectRef;
            if (Object->ActionComponent && Object->ActionComponent->NbTriggerLeft &&
                !Object->ActionComponent->Locked) {
                NewEvent = ResettedEvent;
                NewEvent.EventTarget = Object;
                AddAndGoToNextBehavior(StateAction, s_Begin, NewEvent, -1);
            }
        }
    }
}

// AEPattern::execAddAndGoToNextBehavior (0x29a2d0) -- script native 2248.
void AEPattern::execAddAndGoToNextBehavior(FFrame &Stack, void *const Result)
{
    P_GET_NAME(StateName);
    P_GET_NAME(Label);
    P_GET_STRUCT_OPTX(FEAIEvent, AIEvent, StateEvent);
    P_GET_INT_OPTX(OwnerID, -1);
    P_FINISH;

    AddAndGoToNextBehavior(StateName, Label, AIEvent, OwnerID);
}

// AEPattern::execCleanUpAndGoToNextBehavior (0x29a3d0) -- script native 2263.
void AEPattern::execCleanUpAndGoToNextBehavior(FFrame &Stack, void *const Result)
{
    P_GET_NAME(StateName);
    P_GET_NAME(Label);
    P_GET_STRUCT_OPTX(FEAIEvent, AIEvent, StateEvent);
    P_FINISH;

    TArrayNoInit<FEAIEvent> &Behaviors = BehaviorList;
    Behaviors.ArrayNum = 0;
    AIEvent.bFinished = 0;
    AIEvent.bChangedActor = 0;
    StateEvent.bFinished = 1;
    StateEvent.bFinishedBecauseCleanUp = 1;
    AddAndGoToNextBehavior(StateName, Label, AIEvent, -1);
}
