// mines.h -- the mines and the presence detector
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// FindLaserEnd, DetectPawns.
#ifndef VERSUS_GAME_GADGETS_MINES_H
#define VERSUS_GAME_GADGETS_MINES_H

#include "../objects/game_play_objects.h"

class AMover;
class ASLaserBeam_MineLaser;

// SBase.SMines, 0x36c bytes
class ASMines : public ASBasicGamePlayObject {
public:
    virtual ~ASMines();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    AMover *MoverWhereIAm;
    INT TempsActivation;
    INT MyDamageRange;
    USound *SND_PoseMine;
    USound *SND_PrendMine;
    BITFIELD bExploding : 1;
    ASPlayerController *PcOwner;
    BYTE MyDamageType;
    FLOAT fSpawnedTime;
    BYTE iMineType;
};

// SBase.SMineLaser, 0x3e8 bytes
class ASMineLaser : public ASMines {
public:
    virtual ~ASMineLaser();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void Explosion();
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

    // Events: each calls the script function of its name.
    void FindLaserEnd();                              // name invented
    void eventDetectedPawnInLaser();

    // Functions that scripts call.
    void execCheckPresence(FFrame &Stack, void *const Result);
    void execExplosion(FFrame &Stack, void *const Result);
    void execSpawnLaser(FFrame &Stack, void *const Result);

    UClass *ExplosionEffect;
    FVector vMurTouche;
    FVector vAxeX;
    FVector vAxeY;
    FVector vAxeZ;
    FVector refloc;
    ASLaserBeam_MineLaser *pLaser;
    USound *SND_Active;
    USound *SND_Desactive;
    USound *SND_BipExplo_Att;
    USound *SND_BipExplo_Def;
    USound *SND_Explo;
    FLOAT fDistanceMax;
    FLOAT TempsAvantExplosion;
    FLOAT fDistForBlast;
    FLOAT fTailleFaisceau;
    FLOAT fLastUpadtedLaser;
    INT MyDamage;
    INT PercentDamageRefillable;
    BITFIELD bMineDefenseur : 1;
    INT ShakeRange;
};

// SBase.SMinePiegeSpy, 0x394 bytes
class ASMinePiegeSpy : public ASMines {
public:
    virtual ~ASMinePiegeSpy();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void FindLaserEnd();

    // Events: each calls the script function of its name.
    void eventDetectedPawn(ASBasePawn *HitActor);

    // Functions that scripts call.
    void execCheckPresence(FFrame &Stack, void *const Result);
    void execSpawnLaser(FFrame &Stack, void *const Result);

    FLOAT fDistanceMax;
    ASLaserBeam_MineLaser *Laser;
    UStaticMesh *LaserStaticmesh;
    FVector LaserEndLocation;
    UTexScaler *LaserScaler;
    UMaterial *LaserSkin;
    BITFIELD bLaserHidden : 1;
    FLOAT fLastUpadtedLaser;
};

// SBase.SMinePoison, 0x39c bytes
class ASMinePoison : public ASMinePiegeSpy {
public:
    virtual ~ASMinePoison();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCheckPresence(FFrame &Stack, void *const Result);

    USound *GasSnd;
    USound *ProjectileSnd;
};

// SBase.SMineProx, 0x3b8 bytes
class ASMineProx : public ASMines {
public:
    virtual ~ASMineProx();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void Explosion();
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

    // Functions that scripts call.
    void execExplosion(FFrame &Stack, void *const Result);

    FVector refloc;
    UClass *ExplosionEffect;
    UMaterial *LightOn;
    UMaterial *LightOff;
    UMaterial *CurrentSkin;
    USound *BipSound;
    USound *ExplodeSound;
    USound *BipBeforeExplode;
    FLOAT fDistForBlast;
    FLOAT TempsAvantExplosion;
    FLOAT fTRef;
    INT MyDamage;
    INT MyRange;
    INT ShakeRange;
    INT VitesseMin;
    INT PercentDamageRefillable;
    BITFIELD Explode : 1;
    BITFIELD Exploded : 1;
    void CheckMovingSpies();                          // name invented
};

// SBase.SPresDetector, 0x394 bytes
class ASPresDetector : public ASMines {
public:
    virtual ~ASPresDetector();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL DetectPawns();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *Snd_ScanPresDec;
    FLOAT fDetectionRadius;
    FLOAT fWarningDuration;
    FLOAT fDetectionTime;
    ASBasePawn *DetectedPawn[2];
    BITFIELD bChaffed : 1;
    BITFIELD bDetected : 1;
    FLOAT DetectionPeriod;
    FLOAT fLastScanTime;
    INT VitesseMin;
};

#endif
