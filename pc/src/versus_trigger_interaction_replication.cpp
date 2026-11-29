// versus_trigger_interaction_replication.cpp -- ASTriggerInteraction::GetOptimizedRepList
#include "versus_build.h"
#include "versus_trigger_interaction_replication.h"

// ASTriggerInteraction::GetOptimizedRepList
INT *ASTriggerInteraction::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                               INT *Ptr, UPackageMap *Map,
                                               UActorChannel *Channel)
{
    Ptr = ASInteractObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASTriggerInteraction, bMaintain);
        DOREP(ASTriggerInteraction, bHackable);
        DOREP(ASTriggerInteraction, MinTriggerTime);
        DOREP(ASTriggerInteraction, OwnerInterrupteur);
    }
    return Ptr;
}
