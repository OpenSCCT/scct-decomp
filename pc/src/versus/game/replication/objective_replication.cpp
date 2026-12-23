// objective_replication.cpp -- ASObjective::GetOptimizedRepList
#include "../../build.h"
#include "replist_objective.h"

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
