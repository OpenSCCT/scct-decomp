// weapon_attaque_replication.cpp -- ASWeaponAttaque::GetOptimizedRepList
#include "../../build.h"
#include "replistb_weapon_attaque.h"

// ASWeaponAttaque::GetOptimizedRepList
INT *ASWeaponAttaque::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                          UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASWeapon::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASWeaponAttaque, MuzzleCount);
        DOREP(ASWeaponAttaque, bLaserOn);
    }
    return Ptr;
}
