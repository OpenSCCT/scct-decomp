// pattern_events.cpp -- AEPattern: its list of behaviours, and events for other characters
// Names without a script native of the same name are invented.

#include "../../actor/level_infos.h"
#include "../../object/class.h"
#include "../event_names.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "pattern.h"

// AEPattern::SendEventTo (0x28df30) -- hands an event to the controller of a character.
void AEPattern::SendEventTo(AEAIPawn *Target, FEAIEvent Event)
{
    if (Target && Target->bIsNPCPawn) {
        AEAIController *TargetAI = (AEAIController *)Target->Controller;
        if (TargetAI)
            TargetAI->AIManager->AIEventCallBack(TargetAI, Event);
    }
}

// AEPattern::RemoveOldBehaviors (0x296ed0) -- takes finished behaviours off the list, and the first one when it is
// about an actor that is no longer among the changed ones.
void AEPattern::RemoveOldBehaviors(UBOOL bRemoveFinished, UBOOL bRemoveChangedActor)
{
    for (INT i = 0; i < BehaviorList.Num(); i++) {
        FEAIEvent &Event = BehaviorList(i);
        if (bRemoveFinished && Event.bFinished) {
            BehaviorList.Remove(i);
            i--;
        } else {
            Event.bFinished = 0;
            if (Event.BehaviorID != CurrentBehaviorID && bRemoveChangedActor && i == 0 && Event.bChangedActor
                && Event.EventType && Event.StateName != Search
                && !AI->IsInChangedActorsList(Event.EventTarget)) {
                BehaviorList.Remove(0);
                i = -1;
            }
        }
    }
}

// AEPattern::ReportLostSpeaker (0x297e80) -- when one of the speakers of a conversation can no longer take part,
// tells the others and stops the pattern.
UBOOL AEPattern::ReportLostSpeaker(AEPawn *Speaker)
{
    TArray<AEAIController *> Others;
    AEAIPawn *Lost = 0;
    static FName s_KeyPadInteract(L"s_KeyPadInteract", FNAME_Intrinsic);

    INT i;
    for (i = 0; i < SpeakersMember.Num(); i++) {
        AEAIPawn *Member = (AEAIPawn *)SpeakersMember(i);
        if (Member->AI && (!Member->AI->bNotResponsive || Member->AI->GetStateName() == s_KeyPadInteract)
            && Member->Health > 0)
            Others.AddItem(Member->AI);
        else
            Lost = Member;
    }
    if (Lost) {
        for (i = 0; i < Others.Num(); i++) {
            Others(i)->AIEvent.EventType = AI_INTERRUPTED_CONV;
            Others(i)->AIEvent.EventTarget = Lost;
            Others(i)->AIEvent.EventLocation = Lost->Location;
            Others(i)->AIManager->AIEventCallBack(Others(i), Others(i)->AIEvent);
        }
        eventStopPattern();
        return 1;
    }
    return 0;
}
