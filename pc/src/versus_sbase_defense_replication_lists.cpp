// versus_sbase_defense_replication_lists.cpp -- replication lists of the sprinkler, the pickup
// interaction, the laser beam, the computer objective, the guard and the interaction manager
#include "versus_sbase_defense_replication.h"

// The property is looked up once for the whole array; each element has an index of its own.
#define DOREP_OBJECT_ARRAY(Class, Field) \
    { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        for (DWORD Element = 0; Element < sizeof(Field) / sizeof(Field[0]); Element++) \
            if (NEQ((UObject *)Field[Element], (UObject *)((Class *)Recent)->Field[Element], Map, \
                    Channel)) \
                *Ptr++ = Property_##Field->RepIndex + Element; \
    }

// ASSprinkler::GetOptimizedRepList
INT *ASSprinkler::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(ASSprinkler, WaterEmitter);
    }
    return Ptr;
}

// ASPickupInteraction::GetOptimizedRepList
INT *ASPickupInteraction::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                              UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASInteractObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASPickupInteraction, bCanPickup);
    }
    return Ptr;
}

// ASLaserBeam::GetOptimizedRepList
INT *ASLaserBeam::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AEffects::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(AActor, bHidden);
        }
    }
    return Ptr;
}

// ASComputerObjectiveTrigger::GetOptimizedRepList
INT *ASComputerObjectiveTrigger::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                     INT *Ptr, UPackageMap *Map,
                                                     UActorChannel *Channel)
{
    Ptr = ASObjectiveTrigger::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bHidden);
        if (bNetInitial) {
            DOREP(ASComputerObjectiveTrigger, UseRelativeRotation);
            DOREP(ASComputerObjectiveTrigger, UseRelativeLocation);
            DOREP(ASComputerObjectiveTrigger, DominationCaptureTime);
        }
        if (bActive) {
            DOREP(ASComputerObjectiveTrigger, DeltaCaptureTime);
        }
        DOREP(AActor, bCollideActors);
        DOREP(AActor, bBlockPlayers);
        DOREP(ASComputerObjectiveTrigger, SkinState);
    }
    return Ptr;
}

// ASInteractionManager::GetOptimizedRepList
INT *ASInteractionManager::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                               UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP_OBJECT_ARRAY(ASInteractionManager, Interactions);
        DOREP(ASInteractionManager, NbObjects);
    }
    return Ptr;
}

// ASPAWNDEFENSE::GetOptimizedRepList
INT *ASPAWNDEFENSE::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                        UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASPAWNDEFENSE, bLaserOn);
        DOREP_OBJECT(ASPAWNDEFENSE, Torche);
        DOREP_OBJECT(ASPAWNDEFENSE, TorcheLaser);
        DOREP(ASPAWNDEFENSE, WeaponDummy);
    }
    return ASBasePawn::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
}
