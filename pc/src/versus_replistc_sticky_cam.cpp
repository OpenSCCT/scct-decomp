// versus_replistc_sticky_cam.cpp -- ASStickyCam::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replistc_cam_network.h"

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
