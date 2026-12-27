// replication_info_rep_list.cpp -- AReplicationInfo::GetOptimizedRepList
#include "../../actor/actor_script_classes.h"
#include "../../actor/replication_info.h"

// AReplicationInfo::GetOptimizedRepList
INT *AReplicationInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    if (!bSkipActorPropertyReplication)
        Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    return Ptr;
}
