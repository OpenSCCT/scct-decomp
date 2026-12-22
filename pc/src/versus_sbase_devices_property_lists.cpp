// versus_sbase_devices_property_lists.cpp -- replication lists of the spy mine, the surveillance
// camera, the torch and the grenades of SBase
#include "versus_sbase_devices_list_helpers.h"

// ASMinePiegeSpy::GetOptimizedRepList
INT *ASMinePiegeSpy::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASMinePiegeSpy, bLaserHidden);
    }
    return Ptr;
}

// ASCamera::GetOptimizedRepList; the base class's list is left out.
INT *ASCamera::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                   UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(AActor, bEMFIsOn);
        DOREP(AActor, EMFOpacity);
        DOREP(AActor, EMFIntensity);
        DOREP(AActor, HeatIntensity);
        DOREP(ASCamera, RotationVelocity);
        DOREP(ASCamera, CameraDesiredRotation);
        DOREP(ASCamera, LightState);
        if (bNetInitial) {
            DOREP(AActor, Location);
            DOREP(AActor, bIgnoreEchelonLighting);
            DOREP(AActor, bIgnoreDynamicEchelonLighting);
            DOREP(AActor, bSpecialLit);
        }
    }
    return Ptr;
}

// ASGadTorche::GetOptimizedRepList
INT *ASGadTorche::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASGadget::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASGadTorche, bInUse);
    }
    return Ptr;
}

// ASProjGrenade::GetOptimizedRepList
INT *ASProjGrenade::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                        UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASProjGrenade, QuickLaunch);
    }
    return Ptr;
}
