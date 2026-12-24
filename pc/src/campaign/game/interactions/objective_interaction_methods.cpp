// objective_interaction_methods.cpp -- AEObjectiveInteraction: tells a pattern that it was used
#include "../../script/script_frame.h"
#include "../../actor/level_infos.h"
#include "objective_interaction.h"

// AEObjectiveInteraction::PostInteract: overrides the function of AEInteractObject.
void AEObjectiveInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    if (PatternID != NAME_None && JumpLabel != NAME_None)
        Level->sendPatternEvent(PatternID, JumpLabel);
}
