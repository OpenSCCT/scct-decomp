// versus_sbase_replication_lists.cpp -- replication lists of the SBase triggers, interactions,
// weapons and gadgets
#include "versus_sbase_replication.h"

// ASBombTargetObjectiveTrigger::GetOptimizedRepList
INT *ASBombTargetObjectiveTrigger::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                       INT *Ptr, UPackageMap *Map,
                                                       UActorChannel *Channel)
{
    Ptr = ASObjectiveTrigger::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bHidden);
        DOREP_OBJECT(AActor, AmbientSound);
        DOREP(ASBombTargetObjectiveTrigger, bSkinState);
    }
    return Ptr;
}

// ASBombTargetInteraction::GetOptimizedRepList
INT *ASBombTargetInteraction::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                  INT *Ptr, UPackageMap *Map,
                                                  UActorChannel *Channel)
{
    Ptr = ASInteractObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASBombTargetInteraction, bRemove);
    }
    return Ptr;
}

// ASComputerInteraction::GetOptimizedRepList
INT *ASComputerInteraction::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                INT *Ptr, UPackageMap *Map,
                                                UActorChannel *Channel)
{
    Ptr = ASInteractObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(ASComputerInteraction, ObjectiveTrigger);
    }
    return Ptr;
}

// ASGoggleBeam::GetOptimizedRepList
INT *ASGoggleBeam::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                       UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(AActor, bHidden);
        }
    }
    return Ptr;
}

// ASWeapon::GetOptimizedRepList
INT *ASWeapon::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                   UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AInventory::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(AActor, bEMFIsOn);
            DOREP(AActor, EMFOpacity);
            DOREP(AActor, EMFIntensity);
            DOREP(AActor, HeatIntensity);
            if (bNetOwner) {
                DOREP_OBJECT(ASWeapon, Controller);
            }
        }
    }
    return Ptr;
}

// ASGadget::GetOptimizedRepList
INT *ASGadget::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                   UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AInventory::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (bNetOwner && bNetDirty && Role == ROLE_Authority) {
            DOREP(ASGadget, IsAPadUpGadget);
            if (!bSkipActorPropertyReplication || bNetInitial) {
                DOREP_OBJECT(ASGadget, MyGadget);
            }
        }
    }
    return Ptr;
}
