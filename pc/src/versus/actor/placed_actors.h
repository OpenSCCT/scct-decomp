// placed_actors.h -- the small engine classes that derive straight from an actor
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// TickAuthoritative.
#ifndef VERSUS_ACTOR_PLACED_ACTORS_H
#define VERSUS_ACTOR_PLACED_ACTORS_H

#include "actor.h"
#include "../core/string_no_init.h"

class FArchive;
class APlayerReplicationInfo;
class APlayerStart;
class ASBulletImpact;
class UTexture;

// Engine.Effects, 0x2f8 bytes
class AEffects : public AActor {
public:
    virtual ~AEffects();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.Triggers, 0x2f8 bytes
class ATriggers : public AActor {
public:
    virtual ~ATriggers();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.LineOfSightTrigger, 0x314 bytes
class ALineOfSightTrigger : public ATriggers {
public:
    virtual ~ALineOfSightTrigger();
    virtual void TickAuthoritative(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventPlayerSeesMe(APlayerController *P);

    FLOAT MaxViewDist;
    FLOAT OldTickTime;
    BITFIELD bEnabled : 1;
    BITFIELD bTriggered : 1;
    FName SeenActorTag;
    AActor *SeenActor;
    INT MaxViewAngle;
    FLOAT RequiredViewDir;
};

// Engine.Keypoint, 0x2f8 bytes
class AKeypoint : public AActor {
public:
    virtual ~AKeypoint();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.DecorationList.DecorationType
struct FDecorationType {
    UStaticMesh *StaticMesh;
    FRange Count;
    FRange DrawScale;
    INT bAlign;
    INT bRandomPitch;
    INT bRandomYaw;
    INT bRandomRoll;
};

// Engine.DecorationList, 0x304 bytes
class ADecorationList : public AKeypoint {
public:
    virtual ~ADecorationList();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArrayNoInit<FDecorationType> Decorations;
};

// Engine.Decoration, 0x32c bytes
class ADecoration : public AActor {
public:
    virtual ~ADecoration();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UClass *EffectWhenDestroyed;
    BITFIELD bPushable : 1;
    BITFIELD bDamageable : 1;
    BITFIELD bPushSoundPlaying : 1;
    BITFIELD bSplash : 1;
    USound *PushSound;
    USound *EndPushSound;
    INT numLandings;
    INT NumFrags;
    UTexture *FragSkin;
    UClass *FragType;
    FVector FragMomentum;
    INT Health;
    FLOAT SplashTime;
};

// Engine.DecoVolumeObject, 0x2f8 bytes
class ADecoVolumeObject : public AActor {
public:
    virtual ~ADecoVolumeObject();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.CarriedObject, 0x30c bytes
class ACarriedObject : public AActor {
public:
    virtual ~ACarriedObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bHome : 1;
    BITFIELD bHeld : 1;
    APlayerReplicationInfo *HolderPRI;
    APawn *Holder;
    APlayerStart *LastAnchor;
    FLOAT LastValidAnchorTime;
};

// Engine.PlayerStart, 0x338 bytes
class APlayerStart : public AActor {
public:
    virtual ~APlayerStart();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE TeamNumber;
    BITFIELD bSinglePlayerStart : 1;
    BITFIELD bCoopStart : 1;
    BITFIELD bEnabled : 1;
    BITFIELD bPrimaryStart : 1;
    FLOAT LastSpawnCampTime;
    INT visitedWeight;
    INT iSpyCam_InitAngle_Hor;
    INT iSpyCam_InitAngle_Ver;
    INT bestPathWeight;
    APlayerStart *nextNavigationPoint;
    APlayerStart *nextOrdered;
    APlayerStart *prevOrdered;
    APlayerStart *previousPath;
    INT cost;
    INT ExtraCost;
    INT TransientCost;
    INT FearCost;
    BITFIELD bEndPoint : 1;
    BITFIELD bTransientEndPoint : 1;
    BITFIELD taken : 1;
    BITFIELD bBlocked : 1;
    BITFIELD bPropagatesSound : 1;
    BITFIELD bNeverUseStrafing : 1;
    BITFIELD bAlwaysUseStrafing : 1;
    BITFIELD bForceNoStrafing : 1;
    BITFIELD bAutoBuilt : 1;
    BITFIELD bSpecialMove : 1;
    BITFIELD bNoAutoConnect : 1;
    BITFIELD bNotBased : 1;
    BITFIELD bPathsChanged : 1;
    BITFIELD bDestinationOnly : 1;
    BITFIELD bSourceOnly : 1;
    BITFIELD bSpecialForced : 1;
    BITFIELD bMustBeReachable : 1;
};

// Engine.StaticMeshActor, 0x2fc bytes
class AStaticMeshActor : public AActor {
public:
    virtual ~AStaticMeshActor();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bExactProjectileCollision : 1;
};

// Engine.MotionTrackingVision.LockedObject
struct FLockedObject {
    AActor *Actor;
    FVector ScreenPosition1;
    FVector ScreenPosition2;
    FLOAT StartTime;
    FLOAT EndTime;
    BITFIELD bRemove : 1;
    BITFIELD ItsMyFriend : 1;
};

// Engine.MotionTrackingVision, 0x328 bytes
class AMotionTrackingVision : public AActor {
public:
    virtual ~AMotionTrackingVision();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArrayNoInit<FLockedObject> LockedObjects;
    APlayerController *PlayerOwner;
    FStringNoInit TextHold;
    UTexture *TexLaserSentry;
    UTexture *cadre;
    UTexture *balayage;
    FLOAT FocusTime;
    FLOAT OutTime;
};

// Engine.SImpactEffectBase, 0x304 bytes
class ASImpactEffectBase : public AActor {
public:
    virtual ~ASImpactEffectBase();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *ImpactMaterial;
    UClass *SparkEmitter;
    USound *SndBullet;
};

// Engine.SImpactManager, 0x554 bytes
class ASImpactManager : public AActor {
public:
    virtual ~ASImpactManager();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventAddImpact(UClass *Type, FVector Loc, FRotator Rot);

    ASImpactEffectBase *TabImpact[50];
    ASBulletImpact *TabProj[50];
    INT TabTimer[50];
    INT NBImpact;
};

// Engine.SLogManager.LogVar
struct FLogVar {
    BYTE Type;
    FStringNoInit sTag;
    BYTE bIndex;
};

// Engine.SLogManager.LogTimer
struct FLogTimer {
    INT StartTime;
    INT TotalTime;
};

// Engine.SLogManager, 0x354 bytes
class ASLogManager : public AActor {
public:
    virtual ~ASLogManager();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCloseEventLog(FFrame &Stack, void *const Result);
    void execGetAverageFPS(FFrame &Stack, void *const Result);
    void execGetCurrentMapName(FFrame &Stack, void *const Result);
    void execLoadTagLog(FFrame &Stack, void *const Result);
    void execLogEvent(FFrame &Stack, void *const Result);
    void execOpenEventLog(FFrame &Stack, void *const Result);
    void execSaveTagLog(FFrame &Stack, void *const Result);

    FStringNoInit LogFileName;
    FStringNoInit EventFileName;
    FArchive *iEventPnt;
    BITFIELD bLogEnabled : 1;
    TArrayNoInit<FLogVar> LogValues;
    TArrayNoInit<INT> intValues;
    TArrayNoInit<FLOAT> floatValues;
    TArrayNoInit<FString> StringValues;
    TArrayNoInit<FLogTimer> TimerValues;
};

#endif
