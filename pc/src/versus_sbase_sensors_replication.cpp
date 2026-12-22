// versus_sbase_sensors_replication.cpp -- replication lists of the sound trigger, the ammunition
// stock and the script objects a player can use
#include "versus_sbase_sensors_layout.h"

// Actor.uc's EDrawType: only the value the list tests.
enum { DT_StaticMesh = 8 };

// ASAmbientSoundTrigger::GetOptimizedRepList
INT *ASAmbientSoundTrigger::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(AActor, AmbientSound);
    }
    return Ptr;
}

// ASAmmoStock::GetOptimizedRepList
INT *ASAmmoStock::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    if (bNetInitial && Role == ROLE_Authority) {
        DOREP(AActor, bIgnoreEchelonLighting);
        DOREP(AActor, bIgnoreDynamicEchelonLighting);
        DOREP(AActor, bSpecialLit);
    }
    return Ptr;
}

// ASBasicGamePlayObject::GetOptimizedRepList
INT *ASBasicGamePlayObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        if (bNetInitial) {
            DOREP(AActor, AmbientGlow);
        }
        DOREP(ASBasicGamePlayObject, bSecondaryObjective);
        DOREP_OBJECT(ASBasicGamePlayObject, InteractionObj);
        if (DrawType == DT_StaticMesh) {
            DOREP_OBJECT(AActor, StaticMesh);
        }
    }
    return Ptr;
}

// ASGamePlayObject::GetOptimizedRepList
INT *ASGamePlayObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        if (bPickable) {
            DOREP_OBJECT(AActor, Base);
        }
    }
    return Ptr;
}
