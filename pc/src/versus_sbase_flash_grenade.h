// versus_sbase_flash_grenade.h -- the flash grenade of SBase and the flash it spawns
//
// Member names, types and offsets are those the retail script packages record for the class.
#ifndef VERSUS_SBASE_FLASH_GRENADE_H
#define VERSUS_SBASE_FLASH_GRENADE_H
#include "versus_sbase_devices_layout.h"

// SBase.SSmokeLaunchEmitter; only a pointer to one is kept.
class ASSmokeLaunchEmitter : public AEmitter {
};

// SBase.SFlashBang; only its class is used.
class ASFlashBang : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SProjFlashBang: 0x35c bytes
class ASProjFlashBang : public ASProjGrenade {
public:
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);
    virtual void HitWall(const FVector &HitNormal, AActor *Wall);

    ASSmokeLaunchEmitter *SmokeLaunchEmitter;
    INT Range;
};
typedef char SizeOfASProjFlashBang[sizeof(ASProjFlashBang) == 0x35c ? 1 : -1];

#endif
