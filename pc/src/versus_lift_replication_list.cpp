// versus_lift_replication_list.cpp -- which members of a lift the server sends
#include "versus_replication_helpers.h"

// SBase.SLift
class ASLift : public AMover {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// 0x186270: ASLift::GetOptimizedRepList: those of every mover.
INT *ASLift::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    return AMover::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}
