// versus_interact_object_replication.cpp -- ASInteractObject::GetOptimizedRepList
#include "versus_build.h"
#include "versus_interact_object_replication.h"

// ASInteractObject::GetOptimizedRepList
INT *ASInteractObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASInteractObject, bInUse);
        DOREP(ASInteractObject, bUsable);
        DOREP(ASInteractObject, bPresenceDetected);
        DOREP(ASInteractObject, bInteractInFront);
        DOREP(ASInteractObject, bInteractInFrontWithCollisions);
        DOREP(ASInteractObject, iLastUsedTime);
        DOREP(ASInteractObject, iReusableTime);
        if (bNetInitial) {
            DOREP(ASInteractObject, ItRadius);
            DOREP(ASInteractObject, ItHeight);
        }
    }
    return Ptr;
}
