// pattern_methods.cpp -- methods of AEPattern: its members, its goals and its conversation
// Names without a script native of the same name are invented.

#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "../camera/player_cam.h"
#include "../event_names.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/ai_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "bark_manager.h"
#include "goal.h"
#include "pattern.h"

// AEPattern::AllowSpeech (0x28cef0)
void AEPattern::AllowSpeech()
{
    FallbackLocked = 0;
    bSpeechOK = 1;
}

// AEPattern::ResetLastGoal (0x28cfe0) -- forgets the last goal of a member that is not disabled.
void AEPattern::ResetLastGoal(INT MemberIndex)
{
    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    if (Member) {
        if (Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())
            return;
        Member->LastGoalType = GOAL_Wait;
        Member->LastGoalStatus = -1;
        Member->LastGoalID = NAME_None;
        Member->LastTransKey = NAME_None;
    }
}

// AEPattern::Start (0x28d040)
void AEPattern::Start()
{
    GotoState(NAME_Pattern);
    GotoLabel(NAME_PEDBegin, 0, 0);
    ProcessState(0);
    bIsRunning = 1;
}

// AEPattern::execPollWaitForSound (0x291750) -- latent function 1333, ends when the current speech has ended.
void AEPattern::execPollWaitForSound(FFrame &Stack, void *const Result)
{
    UEngine *Engine = XLevel->Engine;
    if (Engine) {
        UAudioSubsystem *Audio = Engine->Audio;
        if (Audio && CurrentCharacter >= 0 && CurrentCharacter < 8
            && !Audio->IsPlaying(SoundActors[CurrentCharacter], CurrentSpeech))
            GetStateFrame()->LatentAction = 0;
    }
}

// AEPattern::execPollWaitToSpeak (0x28d080) -- latent function, ends when speech is allowed.
void AEPattern::execPollWaitToSpeak(FFrame &Stack, void *const Result)
{
    if (bSpeechOK) {
        GetStateFrame()->LatentAction = 0;
        if (CurrConvType == 1 && !NeverPlayBeep)
            PlayBeep = 1;
    }
}

// AEPattern::execPollWaitForBark (0x28d750) -- latent function 2234, ends when the bark is no longer in the list.
void AEPattern::execPollWaitForBark(FFrame &Stack, void *const Result)
{
    if (!AI)
        GetStateFrame()->LatentAction = 0;
    if (!AI->AIManager->BarkManager->IsBarkInList(AI->EPawn, (AIEventType)WaitBarkID))
        GetStateFrame()->LatentAction = 0;
}

// AEPattern::execPollFallback (0x2987b0) -- latent function 1696, speaks the text that replaces an interrupted one.
void AEPattern::execPollFallback(FFrame &Stack, void *const Result)
{
    if (!FallbackLocked)
        Speak(FallbackString, FallbackSound, FallbackMember, FallbackEvent, 0.0f, 0);
}

// AEPattern::GetStressLevel (0x28e1f0) -- the stress step without its variants, from 0 to 3.
INT AEPattern::GetStressLevel()
{
    INT StressLevel = 0;
    switch (Stress_ReactionStep) {
    case S_Casual:
        StressLevel = 0;
        break;
    case S_NormalA:
    case S_NormalB:
        StressLevel = 1;
        break;
    case S_Repetition:
        StressLevel = 2;
        break;
    case S_HighStressA:
    case S_HighStressB:
        StressLevel = 3;
        break;
    }
    return StressLevel;
}

// AEPattern::StopPolling (0x28f950) -- virtual function 170.
void AEPattern::StopPolling()
{
    GetStateFrame()->LatentAction = 0;
    bPolling = 0;
}

// AEPattern::CheckNPCState (0x28fd20) -- goes on at a label when a member is in a state.
void AEPattern::CheckNPCState(INT MemberIndex, FName JumpLabel, eNPCState NPCState)
{
    AEAIController *Member = (AEAIController *)Members[MemberIndex];
    if (Member && Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())
        return;
    static FName s_Unconscious(L"s_Unconscious", FNAME_Intrinsic);
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    static FName s_Default(L"s_Default", FNAME_Intrinsic);
    static FName s_Electrocuted(L"s_Electrocuted", FNAME_Intrinsic);
    static FName s_Stunned(L"s_Stunned", FNAME_Intrinsic);
    static FName s_Carried(L"s_Carried", FNAME_Intrinsic);
    if (Member && Member->EPawn && !Member->bPendingDelete) {
        switch (NPCState) {
        case NPCState_Dead:
            if (Member->EPawn->Health <= 0) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Alive:
            if (Member->EPawn->Health > 0) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Unconscious:
            if (Member->EPawn->IsInState(s_Unconscious) || Member->IsInState(s_Unconscious)
                || Member->EPawn->bPreUnconscious
                || Member->EPawn->IsInState(s_Carried) && Member->EPawn->Health > 0) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Grabbed:
            if (Member->EPawn->IsInState(s_Grabbed)) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_InAttack:
            if (Member->Pattern->bInAttack) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_InSearch:
            if (Member->Pattern->bInSearch) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_InChair:
            if (Member->bSitting) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_InBed:
            if (Member->bSleeping) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Stressed:
            if (Member->Pattern->IsStressed()) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Moving:
            if (Member->EPawn->Velocity != GDefaultVector) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        case NPCState_Default:
            if (Member->EPawn->IsInState(s_Default)) {
                if (GotoLabel(JumpLabel, 1, 1))
                    ProcessState(0);
            }
            break;
        }
    } else if (NPCState == NPCState_Dead) {
        if (GotoLabel(JumpLabel, 1, 1))
            ProcessState(0);
    }
}

// AEPattern::ResetGoals (0x2913d0)
void AEPattern::ResetGoals(INT CharacterIndex, UBOOL bKeepReactions, FName GoalID, UBOOL bKeepLowerPriority,
                           INT MinPriority)
{
    AEAIController *Member = (AEAIController *)Members[CharacterIndex];
    if (Member) {
        if (Member->EPawn && Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable())
            return;
        if (Member->Pattern && !bDefault && (Member->Pattern->bInAttack || Member->Pattern->bInSearch))
            return;
    }
    if (GoalID == NAME_None)
        ResetLastGoal(CharacterIndex);
    if (Member) {
        if (Member->GoalList)
            Member->GoalList->ResetList(bKeepReactions, GoalID, bKeepLowerPriority, MinPriority);
        Member->bInTransition = 0;
    }
}

// AEPattern::HasBehaviorFor (0x292c20)
UBOOL AEPattern::HasBehaviorFor(AActor *Target)
{
    for (INT i = 0; i < BehaviorList.Num(); i++) {
        if (BehaviorList(i).EventTarget == Target)
            return 1;
    }
    return 0;
}

// AEPattern::RaiseStress (0x293070) -- to high stress, with a drawn gun.
void AEPattern::RaiseStress()
{
    if (AI && AI->EPawn && !AI->EPawn->bCannotStress) {
        Stress_ReactionStep = Max<INT>(S_HighStressA, Stress_ReactionStep);
        CheckForDrawGun(0);
    }
}

// AEPattern::EventJump (0x296070)
void AEPattern::EventJump(FName JumpLabel)
{
    if (!CurrConvType) {
        if (GotoLabel(JumpLabel, 1, 1)) {
            StopPolling();
            ProcessState(0);
        }
    } else {
        BackupLabels.AddItem(JumpLabel);
    }
}
