// pattern_checks.cpp -- AEPattern: tests of the members on which a scripted pattern jumps to a label

#include "../../actor/level_infos.h"
#include "../event_names.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "pattern.h"

// AEPattern::MultipleCheck (0x28c810) -- jumps to a label when up to four tests all hold. A test of kind 1 asks
// for the state of a member. A test of kind 2 compares two numbers.
void AEPattern::MultipleCheck(INT CT1, INT CT2, INT CT3, INT CT4, INT MS1, INT MS2, INT MS3, INT MS4, INT FS1,
    INT FS2, INT FS3, INT FS4, INT FV1, INT FV2, INT FV3, INT FV4, FName JumpLabel)
{
    static FName s_Unconscious(L"s_Unconscious", FNAME_Intrinsic);
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);

    if (CT1 == 1) {
        AEAIController *NPC = (AEAIController *)Members[MS1];
        if (NPC && NPC->EPawn && NPC->EPawn->bDisableAI && NPC->EPawn->IsReallyDisable())
            return;
        if (NPC && NPC->EPawn && !NPC->bPendingDelete) {
            switch (FS1) {
            case NPCState_Dead:
                if (NPC->EPawn->Health > 0)
                    return;
                break;
            case NPCState_Alive:
                if (NPC->EPawn->Health <= 0)
                    return;
                break;
            case NPCState_Unconscious:
                if (!NPC->EPawn->IsInState(s_Unconscious) && !NPC->IsInState(s_Unconscious)
                    && !NPC->EPawn->bPreUnconscious)
                    return;
                break;
            case NPCState_Grabbed:
                if (!NPC->EPawn->IsInState(s_Grabbed))
                    return;
                break;
            case NPCState_InAttack:
                if (!NPC->Pattern->bInAttack)
                    return;
                break;
            case NPCState_InSearch:
                if (!NPC->Pattern->bInSearch)
                    return;
                break;
            case NPCState_InChair:
                if (!NPC->bSitting)
                    return;
                break;
            case NPCState_InBed:
                if (!NPC->bSleeping)
                    return;
                break;
            case NPCState_Stressed:
                if (!NPC->Pattern->IsStressed())
                    return;
                break;
            }
        } else if (FS1 != NPCState_Dead) {
            return;
        }
    } else if (CT1 == 2) {
        if (FS1 != FV1)
            return;
    }

    if (CT2 == 1) {
        AEAIController *NPC = (AEAIController *)Members[MS2];
        if (NPC && NPC->EPawn && NPC->EPawn->bDisableAI && NPC->EPawn->IsReallyDisable())
            return;
        if (NPC && NPC->EPawn && !NPC->bPendingDelete) {
            switch (FS2) {
            case NPCState_Dead:
                if (NPC->EPawn->Health > 0)
                    return;
                break;
            case NPCState_Alive:
                if (NPC->EPawn->Health <= 0)
                    return;
                break;
            case NPCState_Unconscious:
                if (!NPC->EPawn->IsInState(s_Unconscious) && !NPC->IsInState(s_Unconscious)
                    && !NPC->EPawn->bPreUnconscious)
                    return;
                break;
            case NPCState_Grabbed:
                if (!NPC->EPawn->IsInState(s_Grabbed))
                    return;
                break;
            case NPCState_InAttack:
                if (!NPC->Pattern->bInAttack)
                    return;
                break;
            case NPCState_InSearch:
                if (!NPC->Pattern->bInSearch)
                    return;
                break;
            case NPCState_InChair:
                if (!NPC->bSitting)
                    return;
                break;
            case NPCState_InBed:
                if (!NPC->bSleeping)
                    return;
                break;
            case NPCState_Stressed:
                if (!NPC->Pattern->IsStressed())
                    return;
                break;
            }
        } else if (FS2 != NPCState_Dead) {
            return;
        }
    } else if (CT2 == 2) {
        if (FS2 != FV2)
            return;
    }

    if (CT3 == 1) {
        AEAIController *NPC = (AEAIController *)Members[MS3];
        if (NPC && NPC->EPawn && NPC->EPawn->bDisableAI && NPC->EPawn->IsReallyDisable())
            return;
        if (NPC && NPC->EPawn && !NPC->bPendingDelete) {
            switch (FS3) {
            case NPCState_Dead:
                if (NPC->EPawn->Health > 0)
                    return;
                break;
            case NPCState_Alive:
                if (NPC->EPawn->Health <= 0)
                    return;
                break;
            case NPCState_Unconscious:
                if (!NPC->EPawn->IsInState(s_Unconscious) && !NPC->IsInState(s_Unconscious)
                    && !NPC->EPawn->bPreUnconscious)
                    return;
                break;
            case NPCState_Grabbed:
                if (!NPC->EPawn->IsInState(s_Grabbed))
                    return;
                break;
            case NPCState_InAttack:
                if (!NPC->Pattern->bInAttack)
                    return;
                break;
            case NPCState_InSearch:
                if (!NPC->Pattern->bInSearch)
                    return;
                break;
            case NPCState_InChair:
                if (!NPC->bSitting)
                    return;
                break;
            case NPCState_InBed:
                if (!NPC->bSleeping)
                    return;
                break;
            case NPCState_Stressed:
                if (!NPC->Pattern->IsStressed())
                    return;
                break;
            }
        } else if (FS3 != NPCState_Dead) {
            return;
        }
    } else if (CT3 == 2) {
        if (FS3 != FV3)
            return;
    }

    if (CT4 == 1) {
        AEAIController *NPC = (AEAIController *)Members[MS4];
        if (NPC && NPC->EPawn && NPC->EPawn->bDisableAI && NPC->EPawn->IsReallyDisable())
            return;
        if (NPC && NPC->EPawn && !NPC->bPendingDelete) {
            switch (FS4) {
            case NPCState_Dead:
                if (NPC->EPawn->Health > 0)
                    return;
                break;
            case NPCState_Alive:
                if (NPC->EPawn->Health <= 0)
                    return;
                break;
            case NPCState_Unconscious:
                if (!NPC->EPawn->IsInState(s_Unconscious) && !NPC->IsInState(s_Unconscious)
                    && !NPC->EPawn->bPreUnconscious)
                    return;
                break;
            case NPCState_Grabbed:
                if (!NPC->EPawn->IsInState(s_Grabbed))
                    return;
                break;
            case NPCState_InAttack:
                if (!NPC->Pattern->bInAttack)
                    return;
                break;
            case NPCState_InSearch:
                if (!NPC->Pattern->bInSearch)
                    return;
                break;
            case NPCState_InChair:
                if (!NPC->bSitting)
                    return;
                break;
            case NPCState_InBed:
                if (!NPC->bSleeping)
                    return;
                break;
            case NPCState_Stressed:
                if (!NPC->Pattern->IsStressed())
                    return;
                break;
            }
        } else if (FS4 != NPCState_Dead) {
            return;
        }
    } else if (CT4 == 2) {
        if (FS4 != FV4)
            return;
    }

    if (CT1 || CT2 || CT3 || CT4) {
        if (GotoLabel(JumpLabel, 1, 1))
            ProcessState(0);
    }
}
