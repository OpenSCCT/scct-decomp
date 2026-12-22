// versus_lift_door_replication_list.cpp -- which members of a lift door the server sends
#include "versus_replication_helpers.h"

// SBase.SLiftDoor
class ASLiftDoor : public AMover {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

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
