// lift_door_replication_list.cpp -- which members of a lift door the server sends
#include "../../net/replication_helpers.h"
#include "../objects/splaced_actors.h"

// 0x186270: ASLift::GetOptimizedRepList: those of every mover.
INT *ASLift::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    return AMover::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}

// ASLiftDoor::GetOptimizedRepList
INT *ASLiftDoor::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AMover::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(AActor, Base);
        DOREP(AMover, BasePos);
    }
    return Ptr;
}
