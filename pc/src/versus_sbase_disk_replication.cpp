// versus_sbase_disk_replication.cpp -- the replication list of the disks of a mission
#include "versus_sbase_disk.h"

// ASDisk::GetOptimizedRepList
INT *ASDisk::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASObjectiveTrigger::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP_OBJECT(AActor, Base);
            DOREP(AActor, bHidden);
            DOREP(ASObjectiveTrigger, bTriggering);
        }
    }
    return Ptr;
}
