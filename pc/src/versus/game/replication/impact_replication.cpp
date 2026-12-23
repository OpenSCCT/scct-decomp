// impact_replication.cpp -- the replication lists of a bullet impact and of the other impact effects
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

// ASImpactEffectBase::GetOptimizedRepList: the actor's list, then bHidden while this side is
// the authority.
INT *ASImpactEffectBase::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bHidden);
    }
    return Ptr;
}
