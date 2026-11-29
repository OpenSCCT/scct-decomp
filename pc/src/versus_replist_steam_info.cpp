// versus_replist_steam_info.cpp -- ASTeamInfo::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replist_steam_info.h"

// ASTeamInfo::GetOptimizedRepList
INT *ASTeamInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ATeamInfo::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASTeamInfo, iNbObjectivesTaken);
        DOREP(ASTeamInfo, iNBGadgets);
        DOREP(ASTeamInfo, bDisallowedInv);
    }
    return Ptr;
}
