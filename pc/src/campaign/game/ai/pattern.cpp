// pattern.cpp -- AEPattern: the script that leads one or several characters
// The names, numbers and parameters of the script natives come from the retail script packages. A method that
// a native calls has the name of the native.

#include "../../script/script_params.h"
#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../camera/player_cam.h"
#include "../event_names.h"
#include "../mission/echelon_level_info.h"
#include "../mission/mission_manager.h"
#include "../mission/zone_info.h"
#include "../pawn/ai_pawn.h"
#include "../objects/changed_actor_manager.h"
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

// AEPattern::execProcessAI (0x28d2b0) -- script native 1416.
void AEPattern::execProcessAI(FFrame &Stack, void *const Result)
{
    P_FINISH;

    ProcessState(0);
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
    if (body && AI && AI->EPawn) {
        UENavMesh *NavMesh = AI->CurrentNavMesh;
        FVector Location = body->Location + FVector(0.0f, 0.0f, 35.0f);
        INT Triangle = -1;
        FVector Point;
        NavMesh->FindTriangle(AI->CurrentSubNavMesh, Location, Triangle, Point, -1, 1, 0, 0, 0x1001);
        if (Triangle < 0) {
            NavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, body->Location, Triangle, Point, 0x1001, -1, 0, 0);
            if (Point != GDefaultVector && (Point - body->Location).Size() < 70.0f) {
                GoToLocation = Point;
                GoToLocation.Z += 10.0f;
                return 1;
            }
        } else {
            GoToLocation = Location;
            return 1;
        }
    }
    return 0;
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

// AEPattern::EventJump (0x296070) -- goes to a label at once, or after the current conversation.
void AEPattern::EventJump(FName JumpLabel)
{
    if (CurrConvType == 0) {
        if (GotoLabel(JumpLabel, 1, 1)) {
            VirtualSlot170();
            ProcessState(0);
        }
    } else {
        BackupLabels.AddItem(JumpLabel);
    }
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

// AEPattern::execSendOtherGroupMemberInPostSearch (0x29a1a0) -- script native 1441.
void AEPattern::execSendOtherGroupMemberInPostSearch(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->EPawn && AI->AIManager && AI->Pattern) {
        TArray<AEAIPawn *> Members;
        AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
        for (INT i = 0; i < Members.Num(); i++) {
            AEAIPawn *Member = Members(i);
            if (Member && Member->AI && Member->AI->Pattern &&
                AI->Pattern->CurrentNPCChokeZone == Member->AI->Pattern->CurrentNPCChokeZone &&
                Member->AI->Pattern->IsInState(FName(L"s_Default", FNAME_Add)))
                Member->AI->Pattern->SendPostSearchPatternEvent();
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
