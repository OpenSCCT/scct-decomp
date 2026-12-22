// versus_replication_info_rep_list.cpp -- AReplicationInfo::GetOptimizedRepList
#include "versus_actor_script_classes.h"

// Engine.ReplicationInfo: 0x2f8 bytes
class AReplicationInfo : public AInfo {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// AReplicationInfo::GetOptimizedRepList
INT *AReplicationInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    if (!bSkipActorPropertyReplication)
        Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    return Ptr;
}
