// gadgets.h -- the gadgets of both teams
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// ClampCoronaSize, ReplaceLaserLocal, UpdateLaserSound.
#ifndef VERSUS_GAME_GADGETS_GADGETS_H
#define VERSUS_GAME_GADGETS_GADGETS_H

#include "../../actor/inventory.h"
#include "../../core/string_no_init.h"

class ASBackPack;
class ASBasePawn;
class ASBombTargetObjectiveTrigger;
class ASCamNetwork;
class ASCoronaLight;
class ASGasMask;
class ASLaserBeam;
class ASPlayerController;
class UTexture;

// SBase.SGadget, 0x350 bytes
class ASGadget : public AInventory {
public:
    virtual ~ASGadget();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT GetUniqueIDByClass();

    // Events: each calls the script function of its name.
    void eventLocalMessage(const FString &Message, FLOAT Time);
    void eventDecCharge(BYTE NbCharge);
    void eventServerAddCharge(BYTE NbCharge);
    void eventUse(FLOAT Value);

    // Functions that scripts call.
    void execAddCharge(FFrame &Stack, void *const Result);
    void execCanUse(FFrame &Stack, void *const Result);
    void execDecCharge(FFrame &Stack, void *const Result);
    void execGetUniqueIDByClass(FFrame &Stack, void *const Result);
    void execSelectNext(FFrame &Stack, void *const Result);
    void execSelectNextPadUp(FFrame &Stack, void *const Result);
    void execServerAddCharge(FFrame &Stack, void *const Result);
    void execServerDecCharge(FFrame &Stack, void *const Result);

    ASGadget *MyGadget;
    FLOAT RefireRate;
    FLOAT LastUsed;
    BITFIELD bActivatable : 1;
    BITFIELD UseThrowForce : 1;
    BITFIELD IsAPadUpGadget : 1;
    USound *SND_EmptyCharge;
    UTexture *Texture_Glow;
    void eventServerDecCharge(BYTE NbCharge);
};

// SBase.SGadBackPack, 0x37c bytes
class ASGadBackPack : public ASGadget {
public:
    virtual ~ASGadBackPack();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASBackPack *DummyBackPack;
    INT aNbChargesGad_Self[4];
    FStringNoInit TextGadgetRefillDone;
    USound *sUseSound;
    ASPlayerController *Controller_A;
    ASPlayerController *Controller_B;
};

// SBase.SGadBomb, 0x358 bytes
class ASGadBomb : public ASGadget {
public:
    virtual ~ASGadBomb();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    ASBombTargetObjectiveTrigger *BombTrigger;
    INT WhyCantUse;
};

// SBase.SGadCamNetwork, 0x358 bytes
class ASGadCamNetwork : public ASGadget {
public:
    virtual ~ASGadCamNetwork();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASCamNetwork *FirstNetworkCam;
    ASCamNetwork *LastUsedNetworkCam;
};

// SBase.SGadGasMask, 0x374 bytes
class ASGadGasMask : public ASGadget {
public:
    virtual ~ASGadGasMask();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit TextCanUseGasMask;
    FLOAT MaskDuration;
    USound *Snd_Respiration;
    USound *Snd_Activation;
    USound *Snd_Vide;
    USound *Snd_Etouffement;
    ASGasMask *DummyGasMask;
};

// SBase.SGadGrenLauncher, 0x354 bytes
class ASGadGrenLauncher : public ASGadget {
public:
    virtual ~ASGadGrenLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execQuickUse(FFrame &Stack, void *const Result);
    void execThrowGren(FFrame &Stack, void *const Result);
    void execUseGren(FFrame &Stack, void *const Result);

    UClass *ProjectileClass;
    void eventThrowGren(INT Force, FVector GrOrigin, FRotator GrRotation, UBOOL QuickLaunch);
};

// SBase.SGadChaffeGrenade, 0x354 bytes
class ASGadChaffeGrenade : public ASGadGrenLauncher {
public:
    virtual ~ASGadChaffeGrenade();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadFlareLauncher, 0x354 bytes
class ASGadFlareLauncher : public ASGadGrenLauncher {
public:
    virtual ~ASGadFlareLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadFlashBang, 0x354 bytes
class ASGadFlashBang : public ASGadGrenLauncher {
public:
    virtual ~ASGadFlashBang();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadFragGrenade, 0x354 bytes
class ASGadFragGrenade : public ASGadGrenLauncher {
public:
    virtual ~ASGadFragGrenade();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadPhosphoLauncher, 0x354 bytes
class ASGadPhosphoLauncher : public ASGadGrenLauncher {
public:
    virtual ~ASGadPhosphoLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadSmokeGrenade, 0x354 bytes
class ASGadSmokeGrenade : public ASGadGrenLauncher {
public:
    virtual ~ASGadSmokeGrenade();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadHeartBeatSensor, 0x370 bytes
class ASGadHeartBeatSensor : public ASGadget {
public:
    virtual ~ASGadHeartBeatSensor();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCheckForPawn(FFrame &Stack, void *const Result);

    USound *Snd_Activation;
    USound *Snd_Check;
    USound *Snd_DetectedPawn;
    FLOAT fDetectionDistance;
    FLOAT fDemiAngle;
    FLOAT fDateActivation;
    INT StateOfDetect;
    BITFIELD bActivated : 1;
    BITFIELD bReloading : 1;
};

// SBase.SGadMultiMinesLauncher, 0x428 bytes
class ASGadMultiMinesLauncher : public ASGadget {
public:
    static void InternalConstructor(void *Mem);
    virtual ~ASGadMultiMinesLauncher();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventUpdateRemoveMineUsabilityOnClient(UBOOL val);

    // Functions that scripts call.
    void execAskServerToRemoveOldestMine(FFrame &Stack, void *const Result);
    void execDropMineOnWall(FFrame &Stack, void *const Result);
    void execSelectNextMineType(FFrame &Stack, void *const Result);
    void execSelectPreviousMineType(FFrame &Stack, void *const Result);
    void execUseMine(FFrame &Stack, void *const Result);

    BYTE NbIT;
    UClass *MineClass[3];
    AActor *HitActor;
    FVector HitLocation;
    FVector HitNormal;
    FStringNoInit MineName[5];
    FStringNoInit SpawnText[4];
    INT CanUse[5];
    FLOAT fMaxOppositeWallDistance[3];
    INT iCurrentMineType;
    INT iNbMineMax;
    FStringNoInit TextTooManyMineInMap;
    FStringNoInit TextCanSpawnMine;
    void eventSpawnMine(UClass *Mine, APawn *P, FVector Loc, FRotator Rot);
};

// SBase.SGadMultiPresDetectorLauncher, 0x428 bytes
class ASGadMultiPresDetectorLauncher : public ASGadMultiMinesLauncher {
public:
    virtual ~ASGadMultiPresDetectorLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadNoiseEmitter, 0x360 bytes
class ASGadNoiseEmitter : public ASGadget {
public:
    virtual ~ASGadNoiseEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventSpawnNoiseEmitter(UClass *NoiseEmitterClass, APawn *P, FVector Loc, FRotator Rot,
        AActor *HitActor);

    // Functions that scripts call.
    void execSpawnNoiseEmitter(FFrame &Stack, void *const Result);
    void execUseEmitter(FFrame &Stack, void *const Result);

    UClass *NoiseEmitterClass;
    FLOAT MaxLaunchDist;
    INT Duration;
    USound *SoundEffect;
    void eventLocalSystemMessage();
};

// SBase.SGadStickyCam, 0x38c bytes
class ASGadStickyCam : public ASGadget {
public:
    static void InternalConstructor(void *Mem);
    virtual ~ASGadStickyCam();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc, FRotator Rot, INT NbGasCharge,
        AActor *HitActor);

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);
    void execUseStickyCam(FFrame &Stack, void *const Result);

    UClass *StickyCamClass;
    FLOAT MaxLaunchDist;
    FStringNoInit TextMenu[3];
    INT iCurrentSelectedMenu;
    INT iNbSmokeChargeForCurrentSticky;
    INT iCanUse[2];
};

// SBase.SGadTazerLauncher, 0x368 bytes
class ASGadTazerLauncher : public ASGadget {
public:
    virtual ~ASGadTazerLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation, FVector StartTrace,
        INT PillTag);

    // Functions that scripts call.
    void execUseBulletSet(FFrame &Stack, void *const Result);

    USound *FireSound;
    UClass *ImpactEffect;
    UClass *ImpactEffectMetal;
    FLOAT fBulletRange;
    FLOAT fBulletAngle;
    BYTE MyDamageType;
};

// SBase.SGadTorche, 0x374 bytes
class ASGadTorche : public ASGadget {
public:
    virtual ~ASGadTorche();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void ClampCoronaSize(FLOAT &Radius, FLOAT &Height);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execNativeTickTorche(FFrame &Stack, void *const Result);

    FLOAT WantedNormalInfluence;
    BITFIELD bInUse : 1;
    USound *SndUse;
    FStringNoInit TextTorcheOn;
    FStringNoInit TextTorcheOff;
};

// SBase.SGadTorcheLaser, 0x3a0 bytes
class ASGadTorcheLaser : public ASGadget {
public:
    virtual ~ASGadTorcheLaser();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void ReplaceLaserLocal();
    void UpdateLaserSound(FLOAT Scale);

    // Functions that scripts call.
    void execNativeReplaceLaserDistant(FFrame &Stack, void *const Result);
    void execNativeReplaceLaserLocal(FFrame &Stack, void *const Result);
    void execNativeTickTorcheLaser(FFrame &Stack, void *const Result);

    USound *SndUse;
    ASLaserBeam *LaserBeam;
    ASBasePawn *TargetPawn;
    ASCoronaLight *CoronaLight;
    FStringNoInit TextLaserOn;
    FStringNoInit TextLaserOff;
    FVector vOffsetCasque;
    FVector HitLocation;
    FLOAT TimeToMark;
    FLOAT TimeToName;
    INT TimeTarget;
    BITFIELD bInUse : 1;
    BITFIELD bClientOwner : 1;
};

// SBase.SSpyBulletLauncher, 0x368 bytes
class ASSpyBulletLauncher : public ASGadget {
public:
    virtual ~ASSpyBulletLauncher();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventThrowBullet(FVector GrOrigin, FVector GrRotation);

    // Functions that scripts call.
    void execThrowBullet(FFrame &Stack, void *const Result);
    void execUseSpyBullet(FFrame &Stack, void *const Result);

    USound *FireSound;
    USound *HitPawnSound;
    USound *HitWallSound;
    FStringNoInit MessageOnWall;
};

#endif
