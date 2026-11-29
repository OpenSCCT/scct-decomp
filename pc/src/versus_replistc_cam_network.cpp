// versus_replistc_cam_network.cpp -- ASCamNetwork::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replistc_cam_network.h"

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
