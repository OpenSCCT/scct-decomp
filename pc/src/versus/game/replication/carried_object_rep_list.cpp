// carried_object_rep_list.cpp -- GetOptimizedRepList of carried objects and rotating movers
#include "../../net/replication_helpers.h"
#include "../../actor/placed_actors.h"
#include "../../actor/mover.h"

inline UBOOL NEQ(BITFIELD A, BITFIELD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// ACarriedObject::GetOptimizedRepList
INT *ACarriedObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ACarriedObject, bHome);
        DOREP(ACarriedObject, bHeld);
        DOREP_OBJECT(ACarriedObject, HolderPRI);
    }
    return Ptr;
}

// AMoverRotating::GetOptimizedRepList
INT *AMoverRotating::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AMover::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AMoverRotating, SimOldRotPitch);
        DOREP(AMoverRotating, SimOldRotYaw);
        DOREP(AMoverRotating, SimOldRotRoll);
        DOREP(AMoverRotating, RealRotation);
    }
    return Ptr;
}
