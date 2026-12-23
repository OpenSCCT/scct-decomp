// weapon_attaque_replication.h -- SWeaponAttaque members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_WEAPON_ATTAQUE_REPLICATION_H
#define VERSUS_GAME_REPLICATION_WEAPON_ATTAQUE_REPLICATION_H

#include "../../actor/player_replication_info.h"

// SWeapon: the function at RVA 0x19ee70, which SWeaponAttaque's replication list calls
// directly, passes the registered SWeapon class object to its own property lookups. Its
// members are not separated from ASWeaponAttaque's unknown range below, and its own base
// class is not established: AActor stands for it.
class ASWeapon : public AActor {
public:
    virtual ~ASWeapon();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
};

// SWeaponAttaque (registered class object at retail 0x10c9c348). Member names are the
// hardcoded property names GetOptimizedRepList passes to the property lookup; offsets and
// widths are the ones it compares. The class size is not established here.
class ASWeaponAttaque : public ASWeapon {
public:
    virtual ~ASWeaponAttaque();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2f8[0x398 - 0x2f8];
    INT      MuzzleCount;
    BYTE     unk_39c[4];
    BITFIELD bLaserOn : 1;
};

#endif
