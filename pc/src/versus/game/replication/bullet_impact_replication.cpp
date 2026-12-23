// bullet_impact_replication.cpp -- ASBulletImpact::GetOptimizedRepList
#include "../../build.h"
#include "impact_replication.h"

// ASBulletImpact::GetOptimizedRepList: the actor's list, then bHidden while this side is
// the authority.
INT *ASBulletImpact::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AProjector::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bHidden);
    }
    return Ptr;
}
