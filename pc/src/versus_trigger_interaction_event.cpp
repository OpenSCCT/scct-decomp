// versus_trigger_interaction_event.cpp -- the native of the trigger interactions
#include "versus_sbase_items_helpers.h"

// HandleEventInfo: triggers what the owner of the interaction is set to trigger.
void ASTriggerInteraction::execHandleEventInfo(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    ASBasicGamePlayObject *Object = Cast<ASBasicGamePlayObject>(Owner);
    switch (Object->TriggerMethode) {
    case TriggerToggle:
        eventTriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        break;
    case TriggerControl:
        if (bIsActive)
            eventUntriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        else
            eventTriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        bIsActive = !bIsActive;
        break;
    case UnTriggerOnly:
        eventUntriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        break;
    }
    if (Object->bTriggerOnceOnly)
        bUsable = 0;
}
