// versus_sbase_motion_sensor_replication.cpp -- replication list of the motion sensor
#include "versus_sbase_sensors_layout.h"

// Actor.uc's EDrawType: only the values the list tests.
enum { DT_Mesh = 2, DT_StaticMesh = 8 };

// ASVolumetricSensor::GetOptimizedRepList
INT *ASVolumetricSensor::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASVolumetricSensor, bLightState);
        if (bNetInitial) {
            DOREP(AActor, bIgnoreEchelonLighting);
            DOREP(AActor, bIgnoreDynamicEchelonLighting);
            DOREP(AActor, bSpecialLit);
            DOREP_OBJECT(AActor, AmbientSound);
            DOREP(AActor, Rotation);
            DOREP(AActor, Location);
            DOREP(AActor, DrawScale);
            DOREP(AActor, bEMFIsOn);
            DOREP(AActor, EMFOpacity);
            DOREP(AActor, EMFIntensity);
            DOREP(AActor, HeatIntensity);
            if (DrawType == DT_Mesh) {
                DOREP_OBJECT(AActor, Mesh);
            } else if (DrawType == DT_StaticMesh && DrawType != DT_Mesh) {
                // The second test never fails here. Retail calls the comparison below instead of
                // having it in line, which takes one more condition around it than the mesh has.
                DOREP_OBJECT(AActor, StaticMesh);
            }
        }
    }
    return Ptr;
}
