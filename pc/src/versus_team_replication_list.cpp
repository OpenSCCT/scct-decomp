// versus_team_replication_list.cpp -- ATeamInfo::GetOptimizedRepList
#include "versus_build.h"
#include "versus_team_replication_info.h"

// AReplicationInfo::GetOptimizedRepList
inline INT *AReplicationInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                  INT *Ptr, UPackageMap *Map,
                                                  UActorChannel *Channel)
{
    if (!bSkipActorPropertyReplication)
        Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    return Ptr;
}

// ATeamInfo::GetOptimizedRepList
INT *ATeamInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AReplicationInfo::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        // guess: bit 2 of the actor flags at 0x2ec is bNetDirty
        if (unk_2ec_b0 & 4) {
            DOREP(ATeamInfo, Score);
            DOREP(ATeamInfo, HomeBase);
            DOREP(ATeamInfo, Size);
        }
        if (bNetInitial) {
            DOREP(ATeamInfo, TeamName);
            DOREP(ATeamInfo, TeamIndex);
            DOREP(ATeamInfo, TeamIcon);
            DOREP(ATeamInfo, TeamColor);
            DOREP(ATeamInfo, AltTeamColor);
        }
    }
    return Ptr;
}
