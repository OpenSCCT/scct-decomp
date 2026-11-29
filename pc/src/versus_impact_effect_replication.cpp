// versus_impact_effect_replication.cpp -- ASImpactEffectBase::GetOptimizedRepList
#include "versus_build.h"
#include "versus_impact_replication.h"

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
