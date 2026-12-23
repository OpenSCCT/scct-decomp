// cam_network_replication.cpp -- ASCamNetwork::GetOptimizedRepList
#include "../../build.h"
#include "replistc_cam_network.h"

// ASCamNetwork::GetOptimizedRepList
INT *ASCamNetwork::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                       UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASStickyCam::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASCamNetwork, aUsedByPawn);
        DOREP(ASCamNetwork, MuzzleCount);
    }
    return Ptr;
}
