// versus_sbase_devices_replication_lists.cpp -- replication lists of the laser trigger, the
// trigger light, the animated mesh and the drop zone interaction of SBase
#include "versus_sbase_devices_replication.h"

// ASLaserTrigger::GetOptimizedRepList
INT *ASLaserTrigger::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(AActor, bHidden);
            if (bNetInitial) {
                DOREP(ASLaserTrigger, LaserLength);
                DOREP(ASLaserTrigger, bHideLaserInNormalVision);
            }
            DOREP(ASLaserTrigger, bLaserHidden);
            DOREP(ASLaserTrigger, bIsBroken);
        }
    }
    return Ptr;
}

// ASAnimatedMesh::GetOptimizedRepList
INT *ASAnimatedMesh::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(AActor, bHidden);
    }
    return Ptr;
}

// ASTriggerLight::GetOptimizedRepList
INT *ASTriggerLight::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(AActor, bEMFIsOn);
            DOREP(AActor, EMFOpacity);
            DOREP(AActor, EMFIntensity);
            DOREP(AActor, HeatIntensity);
            if (bForceReplicationForCurrentLightType) {
                static UProperty *Property_LightType = FindObjectFast<UProperty>(
                    AActor::StaticClass(), NAME_None, NAME_None, NAME_LightType, 0);
                *Ptr++ = Property_LightType->RepIndex;
                bForceReplicationForCurrentLightType = 0;
            }
        }
    }
    return Ptr;
}

// ASFlagDropZoneInteraction::GetOptimizedRepList
INT *ASFlagDropZoneInteraction::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                    INT *Ptr, UPackageMap *Map,
                                                    UActorChannel *Channel)
{
    Ptr = ASInteractObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP_OBJECT(ASFlagDropZoneInteraction, MyOwner);
        }
    }
    return Ptr;
}
