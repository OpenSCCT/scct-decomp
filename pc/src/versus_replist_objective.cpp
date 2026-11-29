// versus_replist_objective.cpp -- ASObjective::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replist_objective.h"

// ASObjective::GetOptimizedRepList
INT *ASObjective::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASObjective, ObjectiveTaken);
        DOREP(ASObjective, MinTriggerTime);
        DOREP(ASObjective, iSimulatedObjectiveIsBeingTookUntil);
    }
    return Ptr;
}
