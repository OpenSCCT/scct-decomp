// versus_replistb_mission.cpp -- ASMission::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replistb_mission.h"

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
