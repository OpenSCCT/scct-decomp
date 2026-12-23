// sticky_cam_replication.cpp -- ASStickyCam::GetOptimizedRepList
#include "../../build.h"
#include "cam_network_replication.h"

// ASStickyCam::GetOptimizedRepList
INT *ASStickyCam::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASOrientableObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASStickyCam, Smoke_NbDoses);
    }
    return Ptr;
}
