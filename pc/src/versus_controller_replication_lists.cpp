// versus_controller_replication_lists.cpp -- GetOptimizedRepList of the controllers, movers,
// inventory items and zones
#include "versus_replication_helpers.h"

// AController::GetOptimizedRepList
INT *AController::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (bNetDirty && Role == ROLE_Authority) {
        DOREP_OBJECT(AController, PlayerReplicationInfo);
        DOREP(AController, Pawn);
        if (bNetOwner) {
            DOREP_OBJECT(AController, PawnClass);
        }
    }
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(AController, StartSpot);
    }
    return Ptr;
}

// APlayerController::GetOptimizedRepList
INT *APlayerController::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                            UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AController::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, Role);
        DOREP(AActor, RemoteRole);
    }
    if (bNetOwner && Role == ROLE_Authority && bNetDirty) {
        DOREP_OBJECT(APlayerController, GameReplicationInfo);
        DOREP(APlayerController, m_szGlobalID);
    }
    return Ptr;
}

// AMover::GetOptimizedRepList
INT *AMover::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                 UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        if (bNetInitial) {
            DOREP(AMover, BaseRot);
        }
        DOREP(AMover, SimOldPos);
        DOREP(AMover, SimInterpolate);
        DOREP(AMover, RealPosition);
        DOREP_OBJECT(AActor, AmbientSound);
    }
    DOREP(AActor, Velocity);
    return Ptr;
}

// AInventory::GetOptimizedRepList
INT *AInventory::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (bNetOwner && bNetDirty && Role == ROLE_Authority) {
        DOREP(AInventory, Charge);
    }
    return Ptr;
}

// AZoneInfo::GetOptimizedRepList
INT *AZoneInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (bNetDirty && Role == ROLE_Authority) {
        DOREP_OBJECT(AZoneInfo, SkyZone);
    }
    return Ptr;
}
