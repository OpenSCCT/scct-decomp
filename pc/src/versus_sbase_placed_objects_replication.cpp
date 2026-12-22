// versus_sbase_placed_objects_replication.cpp -- replication lists of small SBase actors: the
// puddle, the fixed spotlight, the lightning generator, the zone marker, the blood stain and the
// laser mine
#include "versus_sbase_placed_objects_layout.h"

// ASFlaque::GetOptimizedRepList
INT *ASFlaque::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                   UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASFlaque, variation);
    }
    return Ptr;
}

// ASProjoFixe::GetOptimizedRepList
INT *ASProjoFixe::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASOrientableObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASProjoFixe, bInUse);
    }
    return Ptr;
}

// ASFlashGen::GetOptimizedRepList
INT *ASFlashGen::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASFlashGen, bFlashClientSVP);
    }
    return Ptr;
}

// ASGPOControl::GetOptimizedRepList
INT *ASGPOControl::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                       UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority && bNetInitial) {
        DOREP(ASGPOControl, ZoneDescription);
    }
    return Ptr;
}

// ASBloodSplat::GetOptimizedRepList
INT *ASBloodSplat::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                       UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority && bNetInitial) {
        DOREP(AActor, Rotation);
    }
    return Ptr;
}

// ASMineLaser::GetOptimizedRepList
INT *ASMineLaser::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(AActor, AmbientSound);
    }
    return Ptr;
}
