// versus_sbase_frag_grenade.h -- the fragmentation grenade of SBase and what its explosion spawns
//
// Member names, types and offsets are those the retail script packages record for the class.
#ifndef VERSUS_SBASE_FRAG_GRENADE_H
#define VERSUS_SBASE_FRAG_GRENADE_H
#include "versus_sbase_devices_layout.h"

// SBase.SFragLaunchEmitter; only a pointer to one is kept.
class ASFragLaunchEmitter : public AEmitter {
};

// SBase.SGrenadeExplosion; only its class is used.
class ASGrenadeExplosion : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SProjFrag: 0x36c bytes
class ASProjFrag : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);

    FLOAT fDistForBlast;
    INT Damage;
    INT Range;
    INT ShakeRange;
    ASFragLaunchEmitter *FragLaunchEmitter;
    BITFIELD bExploding : 1;
};
typedef char SizeOfASProjFrag[sizeof(ASProjFrag) == 0x36c ? 1 : -1];

#endif
