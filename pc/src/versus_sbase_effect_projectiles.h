// versus_sbase_effect_projectiles.h -- the flare and phosphorus grenades, the effects and emitters
// they leave, the noise maker and the sticky camera interaction of SBase
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end.
#ifndef VERSUS_SBASE_EFFECT_PROJECTILES_H
#define VERSUS_SBASE_EFFECT_PROJECTILES_H

#include "versus_sbase_hud_layout.h"

class ASSmokeLaunchEmitter;
class ASFlareCourseEmitter;

// SBase.SPhosphoEmitter: 0x37c bytes
class ASPhosphoEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void AffectPawns();     // name invented

    FColor FootStepsColor;
    FLOAT RadiusEffect;
    FLOAT DecreaseFootDirtyness;
    INT SkinDuration;
    USound *SoundEffect;
    BITFIELD SoundOn : 1;
};

// SBase.SProjPhospho: 0x368 bytes
class ASProjPhospho : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);
    virtual void HitWall(const FVector &HitNormal, AActor *Wall);

    ASSmokeLaunchEmitter *SmokeLaunchEmitter;
    ASPhosphoEmitter *Smoke;
    INT DispersionRange;
    INT DispersionTime;
    BITFIELD Exploded : 1;
};

// SBase.SProjFlare: 0x35c bytes
class ASProjFlare : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void HitWall(const FVector &HitNormal, AActor *Wall);

    ASFlareCourseEmitter *CourseEmitter;
    AActor *BaseToFollow;
};

// SBase.SExtincteurEmitter: 0x364 bytes
class ASExtincteurEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
};

// SBase.SFireTrace: 0x314 bytes
class ASFireTrace : public AEffects {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    FVector ImpactLoc;
    FVector InitVelocity;
    FLOAT FTSpeed;
};

// SBase.SNotifyNoise: 0x304 bytes
class ASNotifyNoise : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FLOAT fIntensity;
    FLOAT fTimeRateInSec;
    BITFIELD bEnabled : 1;
};

// SBase.SMineProxInteraction: 0x364 bytes
class ASMineProxInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);
};

// SBase.SStickyCamInteraction: 0x364 bytes
class ASStickyCamInteraction : public ASMineProxInteraction {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// The class sizes the packages record.
typedef char SizeOfASPhosphoEmitter[sizeof(ASPhosphoEmitter) == 0x37c ? 1 : -1];
typedef char SizeOfASProjPhospho[sizeof(ASProjPhospho) == 0x368 ? 1 : -1];
typedef char SizeOfASProjFlare[sizeof(ASProjFlare) == 0x35c ? 1 : -1];
typedef char SizeOfASExtincteurEmitter[sizeof(ASExtincteurEmitter) == 0x364 ? 1 : -1];
typedef char SizeOfASFireTrace[sizeof(ASFireTrace) == 0x314 ? 1 : -1];
typedef char SizeOfASNotifyNoise[sizeof(ASNotifyNoise) == 0x304 ? 1 : -1];

#endif // VERSUS_SBASE_EFFECT_PROJECTILES_H
