// versus_sbase_devices_replication.h -- the laser trigger, trigger light, animated mesh and drop
// zone interaction of SBase with their replication lists, and with the names, types and offsets the retail script packages record
#ifndef VERSUS_SBASE_DEVICES_REPLICATION_H
#define VERSUS_SBASE_DEVICES_REPLICATION_H

#include "versus_sbase_items_replication.h"

class ALight;
class ASAnimatedMesh;
class ASFlagDropZoneInteraction;
class ASLaserTrigger;
class ASMalfunctionEmitter;
class UTexScaler;

// SBase.SAnimatedMesh.AttachActor
struct FAttachActor {
    FName   BoneName;
    AActor *ActorName;
};

// Engine.Light: 0x30c bytes
class ALight : public AActor {
public:
    FLOAT MinCoronaSize;
    FLOAT MaxCoronaSize;
    FLOAT CoronaRotation;
    FLOAT CoronaRotationOffset;
    BITFIELD UseOwnFinalBlend : 1;
};


// SBase.STriggerLight: 0x32c bytes
class ASTriggerLight : public ALight {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    TArray<AActor *> AssociatedShadowActors;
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


// SBase.SLaserTrigger: 0x388 bytes
class ASLaserTrigger : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FVector LaserEndLocation;
    UStaticMesh *LaserStaticmesh;
    ASLaserBeam *Laser;
    UTexScaler *LaserScaler;
    UMaterial *LaserSkin;
    UClass *DetectedClass;
    FLOAT fCheckFrequency;
    INT LaserLength;
    BYTE SpawnPerCent;
    BITFIELD bHideLaserInNormalVision : 1;
    FVector PrevLaserEndLocation;
    BITFIELD bLaserHidden : 1;
    BITFIELD bIsBroken : 1;
    ASMalfunctionEmitter *MalfunctionEmitter;
};


// SBase.SAnimatedMesh: 0x32c bytes
class ASAnimatedMesh : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FLOAT fLastRootMotionTimeCalled;
    INT iCurrentAnim;
    INT iLoopLeft;
    TArray<FName> Animations;
    TArray<INT> LoopStatus_0forInfinite;
    TArray<FAttachActor> ActorsToAttach;
    BITFIELD bChainedAnims : 1;
    BITFIELD bAutoStart : 1;
    BITFIELD bShouldStop : 1;
    BITFIELD bShouldContinue : 1;
};


// SBase.SFlagDropZoneInteraction: 0x368 bytes
class ASFlagDropZoneInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    AActor *MyOwner;
};

// The class sizes the packages record.
typedef char SizeOfALight[sizeof(ALight) == 0x30c ? 1 : -1];
typedef char SizeOfASTriggerLight[sizeof(ASTriggerLight) == 0x32c ? 1 : -1];
typedef char SizeOfASLaserTrigger[sizeof(ASLaserTrigger) == 0x388 ? 1 : -1];
typedef char SizeOfASAnimatedMesh[sizeof(ASAnimatedMesh) == 0x32c ? 1 : -1];
typedef char SizeOfASFlagDropZoneInteraction[sizeof(ASFlagDropZoneInteraction) == 0x368 ? 1 : -1];

#endif // VERSUS_SBASE_DEVICES_REPLICATION_H
