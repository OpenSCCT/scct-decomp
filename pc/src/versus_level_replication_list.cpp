// versus_level_replication_list.cpp -- ALevelInfo::GetOptimizedRepList
#include "versus_build.h"
#include "versus_level_replication_info.h"

// ALevelInfo::GetOptimizedRepList
INT *ALevelInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AZoneInfo::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        // guess: bit 2 of the actor flags at 0x2ec is bNetDirty
        if (unk_2ec_b0 & 4) {
            DOREP(ALevelInfo, Pauser);
            DOREP(ALevelInfo, TimeDilation);
            DOREP(ALevelInfo, NbPointsAttack);
            DOREP(ALevelInfo, NbPointsDefense);
        }
        DOREP(ALevelInfo, GEActivationMask);
    }
    return Ptr;
}
