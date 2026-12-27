// changed_actor_manager_methods.cpp -- AEChangedActorManager: what a guard does about the things
// that changed
#include "../../object/class.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../pawn/ai_pawn.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "changed_actor_manager.h"

// AEChangedActorManager::CheckAcknowledgeList: sends a guard to every guard on his list to wake him
// up, and to every switched light.
void AEChangedActorManager::CheckAcknowledgeList(AActor *CurrentUser)
{
    if (!CurrentUser || !CurrentUser->bIsNPCPawn)
        return;
    AEAIPawn *User = (AEAIPawn *)CurrentUser;
    if (!User->AI || !User->AI->Pattern)
        return;
    static FName s_Revive(L"s_Revive", FNAME_Intrinsic);
    static FName s_LightSwitched(L"s_LightSwitched", FNAME_Intrinsic);
    static FName Begin(L"Begin", FNAME_Intrinsic);
    UBOOL bAdded = 0;
    for (INT i = 0; i < User->AknowledgedChangedActors.Num(); i++) {
        AActor *Changed = User->AknowledgedChangedActors(i);
        if (Changed && Changed->bIsNPCPawn) {
            FEAIEvent Event;
            appMemzero(&Event, sizeof(Event));
            Event.EventType = AI_CHANGED_UNCONSCIOUS;
            Event.EventTarget = Changed;
            Event.bChangedActor = 1;
            Event.bShouldNotMakeReaction = 1;
            bAdded = 1;
            User->AI->Pattern->AddBehavior(s_Revive, Begin, Event, -1, 1);
        } else if (User->AknowledgedChangedActors(i)
                && User->AknowledgedChangedActors(i)->ChangeType == AI_CHANGED_LIGHT_SWITCHED) {
            FEAIEvent Event;
            appMemzero(&Event, sizeof(Event));
            Event.EventType = AI_CHANGED_LIGHT_SWITCHED;
            Event.EventTarget = Changed;
            Event.bChangedActor = 1;
            Event.bShouldNotMakeReaction = 1;
            bAdded = 1;
            User->AI->Pattern->AddBehavior(s_LightSwitched, Begin, Event, -1, 1);
        }
    }
    if (bAdded)
        User->AI->Pattern->GoToNextBehavior(0);
}
