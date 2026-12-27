// slights.h -- the lights of SBase
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_GAME_OBJECTS_SLIGHTS_H
#define VERSUS_GAME_OBJECTS_SLIGHTS_H

#include "../../actor/light.h"

// SBase.SCoronaLight, 0x30c bytes
class ASCoronaLight : public ALight {
public:
    virtual ~ASCoronaLight();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFlashGen, 0x328 bytes
class ASFlashGen : public ALight {
public:
    virtual ~ASFlashGen();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fTempsMin;
    FLOAT fTempsMax;
    USound *SND_Tonnerre;
    INT eNbEclairs;
    INT eNbMaxEclairs;
    BITFIELD bFlashClientSVP : 1;
    BITFIELD bEclairsEnCours : 1;
    FLOAT fTempsMaxiAtteint;
};

// SBase.SFlashLight, 0x30c bytes
class ASFlashLight : public ALight {
public:
    virtual ~ASFlashLight();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFlashLight_FragGrenade, 0x314 bytes
class ASFlashLight_FragGrenade : public ASFlashLight {
public:
    virtual ~ASFlashLight_FragGrenade();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fDateDepart;
    FLOAT fTempsDisparition;
};

// SBase.STriggerLight, 0x32c bytes
class ASTriggerLight : public ALight {
public:
    virtual ~ASTriggerLight();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventLightOff(UBOOL bBroken);

    TArrayNoInit<AActor *> AssociatedShadowActors;
    USound *GzzzitSound;
    FLOAT DistAlwaysVisibleIn;
    FLOAT DistNeverVisibleOut;
    BYTE TriggerMethode;
    BYTE InitialLightType;
    BYTE CurrentLightType;
    BITFIELD bInitialyOn : 1;
    BITFIELD bInitialUsesLightBeam : 1;
    BITFIELD bForceReplicationForCurrentLightType : 1;
    BITFIELD bInitialCorona : 1;
};

#endif
