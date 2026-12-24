// volumes.h -- the volumes of a level: brushes, rooms and the areas of the computer characters
#ifndef CAMPAIGN_ACTOR_VOLUMES_H
#define CAMPAIGN_ACTOR_VOLUMES_H

#include "actor.h"
#include "../engine/event_names.h"

class UClass;
class AActor;
class AEAIVolume;
class AEAIZone;
class AInfo;
class ANavigationPoint;
class APawn;
class UObject;

enum ECsgOper {
    CSG_Active,
    CSG_Add,
    CSG_Subtract,
    CSG_Intersect,
    CSG_Deintersect,
};

// Engine.Brush: 0x340 bytes, 168 virtual functions
class ABrush : public AActor {
public:
    virtual ~ABrush() { ConditionalDestroy(); }
    virtual void CopyPosRotScaleFrom(ABrush *Other);    // 166: 0x94240
    virtual void InitPosRotScale();                     // 167: 0x905e0
    virtual FCoords ToWorld() const;                    // 57: 0x93c60
    virtual FCoords ToLocal() const;                    // 58: 0x93f20

    BYTE CsgOper;  // ECsgOper
    UObject *UnusedLightMesh;
    FVector PostPivot;
    FScale MainScale;
    FScale PostScale;
    FScale TempScale;
    FColor BrushColor;
    INT PolyFlags;
    DWORD bColored : 1;
    DWORD bClosed : 1;
    mutable FCoords WorldCoords;

    DECLARE_LAZY_CLASS_IN(ABrush, L"Engine")
};

// Engine.Volume: 0x358 bytes
class AVolume : public ABrush {
public:
    AActor *AssociatedActor;
    FName AssociatedActorTag;
    INT LocationPriority;
    FStringNoInit LocationName;

    void execEncompasses(FFrame &Stack, void *const Result);
    UBOOL Encompasses(FVector Point);                                       // 0x18f5d0
    void execEncompLoc(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AVolume, L"Engine")
};

// Engine.PhysicsVolume: 0x3a8 bytes
class APhysicsVolume : public AVolume {
public:
    FVector ZoneVelocity;
    FVector Gravity;
    FLOAT GroundFriction;
    FLOAT TerminalVelocity;
    FLOAT DamagePerSec;
    BYTE DamageType;  // EDamageType
    INT Priority;
    UClass *SplashClass;  // class<Engine.Emitter>
    FLOAT FluidFriction;
    DWORD bPainCausing : 1;
    DWORD bMoveProjectiles : 1;
    DWORD bSplitJump : 1;
    DWORD bWaterVolume : 1;
    DWORD bIsRoom : 1;
    AInfo *PainTimer;
    DWORD bDistanceFog : 1;
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    BYTE DistanceFogDensity;

    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);  // 78: 0x194840

    // Events that the scripts define.
    void eventTouch(AActor *Other)
    {
        if (IsProbing(NAME_Touch)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_Touch), &Parms);
        }
    }
    void eventPawnLeavingVolume(APawn *Other)
    {
        struct {
            APawn *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(ENGINE_PawnLeavingVolume), &Parms);
    }
    void eventPawnEnteredVolume(APawn *Other)
    {
        struct {
            APawn *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(ENGINE_PawnEnteredVolume), &Parms);
    }
    void eventActorEnteredVolume(AActor *Other)
    {
        struct {
            AActor *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(ENGINE_ActorEnteredVolume), &Parms);
    }
    void eventActorLeavingVolume(AActor *Other)
    {
        struct {
            AActor *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(ENGINE_ActorLeavingVolume), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(APhysicsVolume, L"Engine")
};

// Engine.DefaultPhysicsVolume: 0x3a8 bytes
class ADefaultPhysicsVolume : public APhysicsVolume {
public:
    DECLARE_LAZY_CLASS_IN(ADefaultPhysicsVolume, L"Engine")
};

// Engine.EAIVolume: 0x3ec bytes
class AEAIVolume : public APhysicsVolume {
public:
    DWORD bTriggerOnlyOnce : 1;
    AActor *SwitchObject;
    APawn *PawnTrigger;
    FName PatternID;
    FName JumpLabel;
    FName PEPatternID;
    FName PEJumpLabel;
    FName PLPatternID;
    FName PLJumpLabel;
    FName DynamicEventName;
    DWORD bIsASpecialSearchVolume : 1;
    TArrayNoInit<FsSpecialSearchInfo> SpecialSearchInfo;
    DWORD bAllReadyBeenTrigged : 1;
    FLOAT LastTouchTime;
    AEAIZone *AssociatedEAIZone;

    void execLeavingEAIZonePortal(FFrame &Stack, void *const Result);
    void execNPCLeavingEAIZonePortal(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEAIVolume, L"Engine")
};

// Engine.EAIZone.sAlertSet: 0x2c bytes
struct FsAlertSet {
    TArray<FsDefaultBehavior> NewBehaviors;
    TArray<AActor *> SecurityDevices;
    TArray<FName> DynEvents;
    FName PatternID;
    FName JumpLabel;
};

// Engine.EAIZone: 0x3f8 bytes
class AEAIZone : public AActor {
public:
    TArrayNoInit<APawn *> Members;
    DWORD bEnabled : 1;
    DWORD bEnableAtStart : 1;
    TArrayNoInit<AEAIVolume *> Portals;
    TArrayNoInit<AEAIZone *> AdjacentZones;
    FName EnterPatternID;
    FName EnterJumpLabel;
    FName ExitPatternID;
    FName ExitJumpLabel;
    FsAlertSet AlertLayout[4];
    TArrayNoInit<AActor *> AlarmTriggerDev;
    TArrayNoInit<AActor *> AlarmEmergencyDev;
    TArrayNoInit<INT> BackupGroups;
    TArrayNoInit<APawn *> Players;
    TArrayNoInit<ANavigationPoint *> StartPoints;
    DWORD bStagePending : 1;
    DWORD bZoneIsInAlarm : 1;
    DWORD bCanTriggerAlarm : 1;
    INT CurrentAlertLevel;
    INT PatternTriggeringAlertLevel;
    INT PendingStage;
    INT NbOfAlarms;
    FLOAT StartAlarmTime;
    FLOAT ShutdownTime;
    DWORD m_bHelmetPending : 1;

    void execEnableZone(FFrame &Stack, void *const Result);
    void execStartAlarm(FFrame &Stack, void *const Result);

    UBOOL IsAlarmAllowed();  // 0x99cf0, the name is invented
    void EnableZone(UBOOL _bEnabled, APawn *Player);  // 0x9c470
    void StartAlarm(UBOOL bCallFromZone = 0, APawn *Starter = 0, FVector _Loc = GDefaultVector,
        UBOOL bForceAlarm = 0, AActor *InstigatorActor = 0);  // 0x9bb50

    DECLARE_LAZY_CLASS_IN(AEAIZone, L"Engine")
};

#endif // CAMPAIGN_ACTOR_VOLUMES_H
