// versus_replistb_weapon_attaque.cpp -- ASWeaponAttaque::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replistb_weapon_attaque.h"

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
