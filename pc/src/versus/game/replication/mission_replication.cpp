// mission_replication.cpp -- ASMission::GetOptimizedRepList
#include "../../build.h"
#include "replistb_mission.h"

// ASMission::GetOptimizedRepList
INT *ASMission::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASObjective::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASMission, ObjectivesLeft);
        DOREP(ASMission, TotalObjectivesLeft);
    }
    return Ptr;
}
