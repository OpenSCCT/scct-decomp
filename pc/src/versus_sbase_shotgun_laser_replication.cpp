// versus_sbase_shotgun_laser_replication.cpp -- replication lists of the shotgun another player holds
// and of the beam of a mine laser
#include "versus_sbase_defense_replication.h"
#include "versus_sbase_presence_tick.h"

// ASWeaponDefenseDummy_Shotgun::GetOptimizedRepList
INT *ASWeaponDefenseDummy_Shotgun::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire,
                                                       INT *Ptr, UPackageMap *Map,
                                                       UActorChannel *Channel)
{
    Ptr = ASWeaponDefenseDummy::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASWeaponDefenseDummy_Shotgun, MinProjDistance);
        DOREP(ASWeaponDefenseDummy_Shotgun, MaxProjDistance);
    }
    return Ptr;
}

// ASLaserBeam_MineLaser::GetOptimizedRepList
INT *ASLaserBeam_MineLaser::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                                UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASLaserBeam::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority)
        DOREP(ASLaserBeam_MineLaser, fTailleFaisceau);
    return Ptr;
}
