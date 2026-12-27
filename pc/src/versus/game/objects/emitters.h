// emitters.h -- the particle effects of the gadgets
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// AffectPawns.
#ifndef VERSUS_GAME_OBJECTS_EMITTERS_H
#define VERSUS_GAME_OBJECTS_EMITTERS_H

#include "../../particles/emitter.h"

class ASPlayerController;

// SBase.SChaffeEmitter, 0x364 bytes
class ASChaffeEmitter : public AEmitter {
public:
    virtual ~ASChaffeEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SExtincteurEmitter, 0x364 bytes
class ASExtincteurEmitter : public AEmitter {
public:
    virtual ~ASExtincteurEmitter();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFlareEmitter, 0x36c bytes
class ASFlareEmitter : public AEmitter {
public:
    virtual ~ASFlareEmitter();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *SoundEffect;
    FLOAT fDateEmission;
};

// SBase.SFlashBang, 0x364 bytes
class ASFlashBang : public AEmitter {
public:
    virtual ~ASFlashBang();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFragLaunchEmitter, 0x368 bytes
class ASFragLaunchEmitter : public AEmitter {
public:
    virtual ~ASFragLaunchEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *SndBounce;
};

// SBase.SGrenadeExplosion, 0x364 bytes
class ASGrenadeExplosion : public AEmitter {
public:
    virtual ~ASGrenadeExplosion();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SPhosphoEmitter, 0x37c bytes
class ASPhosphoEmitter : public AEmitter {
public:
    virtual ~ASPhosphoEmitter();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AffectPawns();

    FColor FootStepsColor;
    FLOAT RadiusEffect;
    FLOAT DecreaseFootDirtyness;
    INT SkinDuration;
    USound *SoundEffect;
    BITFIELD SoundOn : 1;
};

// SBase.SPoisonEmitter, 0x364 bytes
class ASPoisonEmitter : public AEmitter {
public:
    virtual ~ASPoisonEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SSmokeEmitter, 0x380 bytes
class ASSmokeEmitter : public AEmitter {
public:
    virtual ~ASSmokeEmitter();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventDetectedSPlayerController(ASPlayerController *Target);

    USound *SoundEffect;
    BITFIELD SoundOn : 1;
    FLOAT TimeBaseToCought;
    FLOAT TimeBaseToFaint;
    FLOAT TimeBaseToJamming;
    FLOAT ForceBaseToJamming;
    FLOAT RadiusEffect;
};

// SBase.SSmokeLaunchEmitter, 0x364 bytes
class ASSmokeLaunchEmitter : public AEmitter {
public:
    virtual ~ASSmokeLaunchEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SStickyCamEmitter, 0x390 bytes
class ASStickyCamEmitter : public AEmitter {
public:
    virtual ~ASStickyCamEmitter();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostBeginPlay();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AffectPawns();

    APawn *PawnsGazes[3];
    FLOAT TimeBaseToCought;
    FLOAT TimeBaseToFaint;
    FLOAT TimeBaseToJamming;
    FLOAT ForceBaseToJamming;
    FVector RefLocation;
    INT iNbPawnsGazes;
};

#endif
