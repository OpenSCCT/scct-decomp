// pattern_behaviors.cpp -- AEPattern: events for other patterns and the list of behaviors
// Names without a script native of the same name are invented.

#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../navigation/nav_mesh.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../event_names.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/ai_pawn.h"
#include "../player/coop_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"

// AEPattern::RemoveTransitionGoals (0x28cfb0) -- removes the goals that a scripted pattern gave to a character.
void AEPattern::RemoveTransitionGoals(INT MemberIndex, FName TransKey)
{
    AEAIController *NPC = (AEAIController *)Members[MemberIndex];
    if (NPC && NPC->GoalList)
        NPC->GoalList->ResetScriptedPatternGoals(TransKey);
}

// AEPattern::EndMission (0x28fc10) -- tells the player that the mission is over.
void AEPattern::EndMission(UBOOL bMissionComplete, INT iFailureType)
{
    if (Members[0]->bIsPlayer) {
        if (Level->bMultiplayerMap)
            ((AECoopPlayerController *)Level->Game->pPlayerList(0))->eventEndMission(bMissionComplete, iFailureType);
        else
            ((AEPlayerController *)Members[0])->eventEndMission(bMissionComplete, iFailureType);
    }
}

// AEPattern::PlaySpeech (0x291510) -- lets a character speak, after a beep when one is due.
void AEPattern::PlaySpeech(AEPawn *Speaker, USound *Speech, INT Slot)
{
    CurrentSpeech = Speech;
    if (PlayBeep) {
        Members[0]->PlayActorSound(((AEPlayerController *)Members[0])->BeepComm, 3, 0, 0, 0, 0);
        PlayBeep = 0;
        if (Speech->bHasLipSync)
            Speaker->StartLipSynch(Speech, Slot);
        else
            XLevel->Engine->Audio->AddSoundRequest(Speaker, Speech, Slot, 0.3f, 0, 0);
    } else {
        if (Speech->bHasLipSync)
            Speaker->StartLipSynch(Speech, Slot);
        else
            XLevel->Engine->Audio->PlaySound(Speaker, Speech, Slot, 0, 0, 0, 0);
    }
}

// AEPattern::SendPatternEvent (0x296ae0) -- sends the pattern with that id to a label, unless all its members are out.
void AEPattern::SendPatternEvent(FName PatternID, FName JumpLabel, AController *Player)
{
    AEchelonLevelInfo *LevelInfo = (AEchelonLevelInfo *)Level;
    for (INT i = 0; i < LevelInfo->Patterns.Num(); i++) {
        FPatternInfo &Info = LevelInfo->Patterns(i);
        AEPattern *Pattern = (AEPattern *)Info.ScriptedPattern;
        if (Info.P_Id == PatternID && Pattern && !Pattern->bDisableEventTrigger) {
            if (!Pattern->bNoStop) {
                INT Total = 0;
                INT Disabled = 0;
                for (INT j = 1; j < 10; j++) {
                    if (Pattern->Members[j] && ((AEAIController *)Pattern->Members[j])->EPawn) {
                        Total++;
                        if (((AEAIController *)Pattern->Members[j])->EPawn->bDisableAI && ((AEAIController *)Pattern->Members[j])->EPawn->IsReallyDisable()
                            && !((AEAIController *)Pattern->Members[j])->EPawn->bGhost)
                            Disabled++;
                    }
                }
                if (Total > 0 && Disabled == Total)
                    return;
            }
            if (Player && Player->bIsPlayer)
                Pattern->Members[0] = Player;
            Pattern->EventJump(JumpLabel);
            return;
        }
    }
}

// AEPattern::InsertBehavior (0x2970b0)
void AEPattern::InsertBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent)
{
    if (bInsertAfterCurrent && BehaviorList.Num()) {
        INT Index = 1;
        for (INT i = 1; i < BehaviorList.Num(); i++) {
            if (BehaviorList(0).StateName != BehaviorList(i).StateName)
                break;
            Index = i + 1;
        }
        BehaviorList.Insert(Index);
        BehaviorList(Index) = AIEvent;
        return;
    }
    BehaviorList.Insert(0);
    BehaviorList(0) = AIEvent;
}

// AEPattern::InsertReviveBehavior (0x297450) -- puts the help for another character on the list, the nearest one first.
void AEPattern::InsertReviveBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent)
{
    INT i;
    for (i = 0; i < BehaviorList.Num(); i++) {
        if (BehaviorList(i).EventType == AI_HEAR_WHISPER || BehaviorList(i).EventType == AI_HEAR_SCREAM
            || (BehaviorList(i).EventType == AI_HEAR_OBJECT
                && BehaviorList(i).EventTarget == AIEvent.EventTarget)) {
            BehaviorList.Remove(i);
            i--;
        }
    }
    for (i = 0; i < BehaviorList.Num(); i++) {
        if (BehaviorList(i).StateName == Revive && BehaviorList(i).EventTarget == AIEvent.EventTarget)
            return;
    }
    if (BehaviorList.Num() > 0) {
        if (BehaviorList(0).StateName == Revive) {
            FVector Way = AIEvent.EventTarget->Location - AI->EPawn->Location;
            FLOAT FirstDistance = (BehaviorList(0).EventTarget->Location - AI->EPawn->Location).Size();
            if (Way.Size() < FirstDistance) {
                BehaviorList.Insert(0);
                BehaviorList(0) = AIEvent;
            } else {
                AIEvent.Follower = 0;
                BehaviorList.Insert(1);
                BehaviorList(1) = AIEvent;
            }
            return;
        }
        if (BehaviorList(0).StateName == Search && BehaviorList(0).bOrganic)
            bInsertAfterCurrent = 1;
    }
    InsertBehavior(AIEvent, bInsertAfterCurrent);
}

// AEPattern::AddCurrentBehaviorToTop (0x2976f0)
void AEPattern::AddCurrentBehaviorToTop(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID)
{
    AIEvent.StateName = StateName;
    AIEvent.Label = Label;
    AIEvent.OwnerID = OwnerID;
    if (AI->CurrentNavMesh) {
        INT Triangle;
        FVector Point;
        AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, AIEvent.EventLocation, Triangle, Point, -1, 1, 0, 0,
            0x1001);
        if (Triangle < 0)
            AI->CurrentNavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, AIEvent.EventLocation, Triangle,
                *(FVector *)0, 0x1001, -1, 0, 0);
        AIEvent.Zone = AI->CurrentNavMesh->FindZoneOfTriangle(Triangle, -1);
    } else {
        AIEvent.Zone = -1;
    }
    FEAIEvent Event = AIEvent;
    BehaviorList.Insert(0);
    BehaviorList(0) = Event;
}

// AEPattern::RetrieveStack (0x2989a0) -- takes over the behaviours of another character.
void AEPattern::RetrieveStack(AEAIPawn *destPawn, UBOOL bIgnoreCurrentEvent)
{
    static FName ContinueBehavior(L"ContinueBehavior", FNAME_Intrinsic);

    if ((AI && AI->EPawn == destPawn) || !destPawn || !destPawn->AI || !destPawn->AI->Pattern)
        return;
    if (destPawn->AI->Pattern->BehaviorList.Num() > 0) {
        destPawn->AI->Pattern->BehaviorList(0) = destPawn->AI->Pattern->StateEvent;
        destPawn->AI->Pattern->BehaviorList(0).Label = ContinueBehavior;
        destPawn->AI->Pattern->BehaviorList(0).bFinished = 0;
    }
    for (INT i = 0; i < destPawn->AI->Pattern->BehaviorList.Num(); i++) {
        if (destPawn->AI->Pattern->BehaviorList(i).StateName != StateDoor
            && destPawn->AI->Pattern->BehaviorList(i).StateName != StateLadder) {
            FEAIEvent Event = destPawn->AI->Pattern->BehaviorList(i);
            BehaviorList.AddItem(Event);
            if (bIgnoreCurrentEvent && i == 0)
                StateEvent = BehaviorList(0);
            if (Event.EventTarget && Event.bChangedActor && !Event.bFinished)
                Event.EventTarget->AddChangedActor((AIEventType)Event.EventType);
        }
    }
}

// AEPattern::InsertHelpBehavior (0x298e30) -- puts a call for help on the list, with the walk to the helper before it.
void AEPattern::InsertHelpBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent)
{
    static FName Begin(L"Begin", FNAME_Intrinsic);

    AActor *Body = AIEvent.Follower;
    AIEvent.Follower = 0;
    AIEvent.EventType = AIEvent.EventTypeB;
    if (AIEvent.EventType == AI_FOUND_DEAD_BODY)
        AIEvent.StateName = DeadBodyHelper;
    INT i;
    UBOOL bInserted = 0;
    if (AIEvent.StateName == DeadBodyHelper) {
        INT Index = -1;
        for (i = 0; i < BehaviorList.Num(); i++) {
            if ((BehaviorList(i).StateName == Search && BehaviorList(i).bOrganic)
                || BehaviorList(i).StateName == Revive)
                Index = i;
        }
        if (Index >= 0) {
            Index++;
            AIEvent.Follower = 0;
            BehaviorList.Insert(Index);
            BehaviorList(Index) = AIEvent;
            bInserted = 1;
        }
    }
    if (!bInserted)
        InsertBehavior(AIEvent, bInsertAfterCurrent);

    AI->AIManager->BehaviorID++;
    AIEvent.BehaviorID = AI->AIManager->BehaviorID;
    AIEvent.StateName = InitLeading;
    AIEvent.Label = Begin;
    AIEvent.Follower = Body;
    BehaviorList.Insert(0);
    BehaviorList(0) = AIEvent;
    for (i = 0; i < BehaviorList.Num(); i++) {
        if (BehaviorList(i).bChangedActor)
            Body->AknowledgedChangedActors.AddUniqueItem(BehaviorList(i).EventTarget);
    }
}

// AEPattern::AddAndGoToNextBehavior (0x299640)
void AEPattern::AddAndGoToNextBehavior(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID)
{
    static FName ContinueBehavior(L"ContinueBehavior", FNAME_Intrinsic);
    if (BehaviorList.Num() > 0) {
        StateEvent.Label = ContinueBehavior;
        BehaviorList(0) = StateEvent;
    }
    AddBehavior(StateName, Label, AIEvent, OwnerID, 0);
    GoToNextBehavior(1);
}
