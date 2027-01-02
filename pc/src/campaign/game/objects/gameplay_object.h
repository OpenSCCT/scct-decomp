// gameplay_object.h -- AEGameplayObject
#ifndef CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_H
#define CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_H

#include "../../actor/actor.h"
#include "../../object/object_enums.h"
#include "../event_names.h"

class UPrimitive;
class UClass;
class AController;
class AActor;
class AEAIZone;
class AEGOListener;
class AEGameplayColl;
class AEPawn;
class AEPlayerController;
class AEPowerBox;
class ALight;
class APawn;
class APlayerController;
class UActionComponent;
class UExplosionComponent;
class USound;
class UStaticMesh;
class UTexture;
class hkContactPointAddedEvent;
class hkRigidBody;
struct FstAccessoryInfo;

enum ePickupHandPose {
    PHANDP_RADIUS,
    PHANDP_TINY,
    PHANDP_SMALL,
    PHANDP_MEDIUM,
    PHANDP_LARGE,
    PHANDP_WIDE,
};

enum eHackingDiffLevel {
    HDIFF_None,
    HDIFF_1,
    HDIFF_2,
    HDIFF_3,
    HDIFF_4,
};

enum eTriggType {
    TriggType_OnDestroy,
    TriggType_OnSendUnrealEvent,
};

enum eDetectionType {
    DETECT_Movement,
    DETECT_Heat,
};

// Echelon.EGameplayObject.DamagedMesh: 0xc bytes
struct FDamagedMesh {
    UStaticMesh *StaticMesh;
    UStaticMesh *CollPrimMesh;
    FLOAT Percent;
};

// Echelon.EGameplayObject.SpawnInfo: 0x24 bytes
struct FSpawnInfo {
    DWORD SpawnAlwaysOn : 1;
    UClass *SpawnClass;  // class<Engine.Actor>
    DWORD SpawnOnImpact : 1;
    FVector SpawnOffset;
    FLOAT SpawnAtDamagePercent;
    AActor *TriggerableActor;
    INT TriggerableParticleIdx;
};

// Echelon.EGameplayObject.sPartInfo: 0x20 bytes
struct FsPartInfo {
    UStaticMesh *PartMesh;
    UStaticMesh *PartCollMesh;
    FVector PartTranslation;
    FRotator PartRotation;
};

// Echelon.EGameplayObject: 0x3fc bytes, 180 virtual functions
class AEGameplayObject : public AActor {
public:
    FVector PrevLocation;
    FName ObjectName;
    FLOAT Restitution;
    DWORD bThrowable : 1;
    DWORD bPickable : 1;
    BYTE eHandPoseWhenPick;  // ePickupHandPose
    DWORD bCheckSum : 1;
    DWORD bOff : 1;
    DWORD SwitchState : 1;
    BYTE eEEVAction;  // eEEVActions
    BYTE StaticInvIntensity;
    BYTE eHackingLevel;  // eHackingDiffLevel
    DWORD bEEVActive : 1;
    FColor RelevantAmbientColor;
    TArrayNoInit<AActor *> RelevantLights;
    AEPowerBox *PowerBox;
    DWORD bElectricObject : 1;
    DWORD bIgnoreOCP : 1;
    FLOAT MalfunctionTime;
    UClass *RepairSRAClass;  // class<Echelon.ESRA>
    UClass *SparkExplosion;  // class<Engine.Emitter>
    DWORD bSelfPropel : 1;
    FLOAT PropelForce;
    FLOAT PropelTime;
    FLOAT BounceNoiseAttenuation;
    DWORD bDamageable : 1;
    DWORD bShatterable : 1;
    DWORD bDestroyWhenDestructed : 1;
    DWORD bDestroyOnlyByExplosion : 1;
    DWORD bBigShatter : 1;
    DWORD bPunchable : 1;
    INT HitPoints;
    INT InitialHitPoints;
    TArrayNoInit<FDamagedMesh> DamagedMeshes;
    TArrayNoInit<FSpawnInfo> SpawnableObjects;
    AEGOListener *LinkedGroup;
    UExplosionComponent *ExplosionComponent;
    FLOAT AttackDelay;
    USound *AttackTurnOn;
    USound *TurnOnEvent;
    USound *TurnOffEvent;
    TArrayNoInit<USound *> HitSound;
    USound *ShatterSound;
    USound *BounceSound;
    TArrayNoInit<USound *> StopMalfuncSounds;
    TArrayNoInit<USound *> PlayMalfuncSounds;
    USound *MaskingLoopSound;
    USound *MaskingStopLoopSound;
    BYTE MalfunctionMaskingIntensity;  // ESoundMaskingIntensity
    USound *BackupAmbient;
    FLOAT HitNoiseRadius;
    FLOAT DestroyTime;
    FLOAT DelayToDestruction;
    FLOAT DamagePercent;
    FLOAT NonMaskingIntervalHigh;
    FLOAT NonMaskingIntervalLow;
    FLOAT MaskingIntervalHigh;
    FLOAT MaskingIntervalLow;
    DWORD DontStopAmbientWhenMalfunc : 1;
    DWORD HeavyObject : 1;
    DWORD PlayShatterOnlyWhenDestroyed : 1;
    DWORD SpeakerSystemMember : 1;
    DWORD SpeakerSystemDisabled : 1;
    USound *HeavyImpactSound;
    USound *MediumImpactSound;
    USound *WaterImpactSound;
    FLOAT CycleCounter;
    DWORD bStopped : 1;
    ALight *PerPixelLightsList[4];
    DWORD bDisablePerPixelLights : 1;
    UTexture *Environment;
    BYTE EnvironmentBrightness;
    BYTE HDRBrightness;
    TArrayNoInit<FstPatternEvent> PatternEvents;
    DWORD bAddToHollywoodManager : 1;
    DWORD ChangeListWhenThrown : 1;
    DWORD ChangeListWhenDamaged : 1;
    DWORD bNoCasualReaction : 1;
    DWORD bNoReactionToDeviceBeingHacked : 1;
    UActionComponent *ActionComponent;
    FName DynamicEventName;
    BYTE TriggType;  // eTriggType
    AEAIZone *AIZone;

    virtual ~AEGameplayObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);
    virtual FLOAT GetActorLuminosity(UBOOL bCalculateAllPointsNow = 0);
    virtual void SetActorLightInformation(TArray<AActor *> &ActorLights, FColor &AmbientColor);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &smeshes,
        const FZoneBits *_zonebits = 0);
    virtual ALight **GetPerPixelLightList(bool bForceGetList = false);
    virtual bool IsPerPixelLightDisable() { return bDisablePerPixelLights; }
    virtual UBOOL hasAltEnvironmentMap() const { return Environment != 0; }
    virtual UTexture *getAltEnvironmentMap() { return Environment; }
    virtual FLOAT GetEnvironmentBrightness() const { return (FLOAT)EnvironmentBrightness / 255.0f; }
    virtual FLOAT GetHDRBrightness() const { return (FLOAT)HDRBrightness / 64.0f; }
    virtual void CheckForErrors();
    virtual void Spawned();
    virtual void PostScriptDestroyed();
    virtual void PostBeginPlay();
    virtual void PostEditChange();
    virtual void PostEditMove();
    virtual void PostLoad();
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);
    virtual UBOOL HasPatternInfo(const FString &id);
    virtual void ApplyDamageImpulse(BYTE DamageType, INT PillIndex, const FVector &Impulse,
        const FVector &Center, UBOOL HighImpact = 0, UBOOL SemiHighImpact = 0);
    virtual void EEVed(const eEEVActions &action, APlayerController *epc);
    virtual BYTE isStaticEmissive();
    virtual BYTE getEEVFlags();
    virtual BYTE getInvStatic() { return StaticInvIntensity; }
    virtual void SetAIZone(AEAIZone *aEAIZone);
    virtual void NotifyBump(AActor *Other, INT Pill);
    virtual void processHitWall(FVector HitNormal, AActor *HitActor);
    virtual void processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime,
        INT Iterations);
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);
    virtual void HavokListenerActivation();
    virtual void HavokListenerDeactivation();
    virtual void HavokListenerContactAdded(hkContactPointAddedEvent &event);
    virtual FLOAT GetOpeningFactor(UBOOL DontCheckOther = 0);

    // New virtual functions, with their slots.
    virtual AActor *GetFirstTriggeredObject() { return 0; }  // 166
    virtual FLOAT GetPointLuminosity(FVector &Point);  // 167
    virtual void RefreshAllParts();  // 168
    virtual void ProcessDamage(INT Damage, const EDamageType &DamageType,
        const FVector &HitLocation, const FVector &HitNormal);  // 169
    virtual void SetMalfunctionning(UBOOL bOn);  // 170
    virtual void Destructed();  // 171
    virtual void ExplosionEffect(AActor *actor, const FLOAT &fDistance,
        const FVector &incomingDir) {}  // 172
    virtual UBOOL HasPower();  // 173
    virtual void SetPower(UBOOL bOn, APawn *pawnInstigator);  // 174
    virtual void AccSetup(AEPawn *pawn, const FstAccessoryInfo &info);  // 175
    virtual void EEVAborted(APlayerController *epc);  // 176
    virtual void Hacked(const eGOMsgEvent &event, AEPlayerController *hacker);  // 177
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot) {}  // 178
    virtual FVector GetVisualLocation();  // 179

    static UBOOL CollectStaticMeshes(FsPartInfo &, TArray<UStaticMesh *> &smeshes);
    static AEGameplayColl *CreateColl(UStaticMesh *mesh, AActor *owner, const FName &bone);
    UBOOL IsBasedOnPawn(AActor *Actor);  // 0x2e9b60, name invented
    void SendMessage(const eGOMsgEvent &event, AEGameplayObject *sender = 0);
    void SendPattern(const eGOMsgEvent &event, APawn *instigator = 0);
    void ProcessExplode();
    ESurfaceType GetSurfaceInfo(FVector HitNormal);
    void GenerateAINoise(USound *Snd, ESurfaceType Surf);
    UBOOL IsBasedOnSoftbody(AActor *base) const;
    UBOOL IsBasedOnPawn(AActor *base) const;
    void HardContact(AActor *other, const FVector &hitNormal);
    hkRigidBody *getHavokRigidBodyPtr(AActor *a);
    AEPlayerController *getClosestPlayer(const FVector &location);
    UBOOL IsMainCharacter(AEPawn *pawn);
    void SEC_GO_PBP();

    // Functions that scripts call.
    void execProcessDamage(FFrame &Stack, void *const Result);
    void execAddForce(FFrame &Stack, void *const Result);
    void execAddTorque(FFrame &Stack, void *const Result);
    void execCheckSBOwner(FFrame &Stack, void *const Result);
    void execSendPattern(FFrame &Stack, void *const Result);
    void execSetMalfunctionning(FFrame &Stack, void *const Result);
    void execSendMessage(FFrame &Stack, void *const Result);
    void execProcessExplode(FFrame &Stack, void *const Result);
    void execHasPower(FFrame &Stack, void *const Result);
    void execGetFirstTriggeredObject(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    UBOOL eventNotifyPickup(AController *Instigator)
    {
        struct {
            AController *Instigator;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Instigator = Instigator;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyPickup), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventTakeHit()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_TakeHit), &Parms);
        return Parms.ReturnValue;
    }
    void eventStoppedMoving()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StoppedMoving), 0);
    }
    FRotator eventGetStillRotation(FVector HitNormal)
    {
        struct {
            FVector HitNormal;
            FRotator ReturnValue;
        } Parms;
        Parms.ReturnValue = FRotator(0, 0, 0);
        Parms.HitNormal = HitNormal;
        ProcessEvent(FindFunctionChecked(ECHELON_GetStillRotation), &Parms);
        return Parms.ReturnValue;
    }
    void eventThrow(AController *Thrower, FVector ThrowVelocity)
    {
        struct {
            AController *Thrower;
            FVector ThrowVelocity;
        } Parms;
        Parms.Thrower = Thrower;
        Parms.ThrowVelocity = ThrowVelocity;
        ProcessEvent(FindFunctionChecked(ECHELON_Throw), &Parms);
    }
    void eventDestructed()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Destructed), 0);
    }
    void eventHavokBump(AActor *Other, FVector hitVelocity, FVector HitLocation)
    {
        struct {
            AActor *Other;
            FVector hitVelocity;
            FVector HitLocation;
        } Parms;
        Parms.Other = Other;
        Parms.hitVelocity = hitVelocity;
        Parms.HitLocation = HitLocation;
        ProcessEvent(FindFunctionChecked(ECHELON_HavokBump), &Parms);
    }
    UBOOL eventIsOCPActive(UBOOL bJammer)
    {
        struct {
            UBOOL bJammer;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.bJammer = bJammer;
        ProcessEvent(FindFunctionChecked(ECHELON_IsOCPActive), &Parms);
        return Parms.ReturnValue;
    }
    void eventReturnFromMalfunctionning()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ReturnFromMalfunctionning), 0);
    }
    void eventDestroyObject()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_DestroyObject), 0);
    }
    void eventSendInMalfunction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_SendInMalfunction), 0);
    }
    void eventGotoStateSafe(FName State, FName Label)
    {
        struct {
            FName State;
            FName Label;
        } Parms;
        Parms.State = State;
        Parms.Label = Label;
        ProcessEvent(FindFunctionChecked(ECHELON_GotoStateSafe), &Parms);
    }
    void eventReceiveMessage(AEGameplayObject *Sender, BYTE Event)
    {
        struct {
            AEGameplayObject *Sender;
            BYTE Event;
        } Parms;
        Parms.Sender = Sender;
        Parms.Event = Event;
        ProcessEvent(FindFunctionChecked(ECHELON_ReceiveMessage), &Parms);
    }
    void eventOCPEffect(FVector Pos)
    {
        struct {
            FVector Pos;
        } Parms;
        Parms.Pos = Pos;
        ProcessEvent(FindFunctionChecked(ECHELON_OCPEffect), &Parms);
    }
    void eventDebugArrow(FVector pt, FVector dir, INT alignment, FLOAT LifeSpan)
    {
        struct {
            FVector pt;
            FVector dir;
            INT alignment;
            FLOAT LifeSpan;
        } Parms;
        Parms.pt = pt;
        Parms.dir = dir;
        Parms.alignment = alignment;
        Parms.LifeSpan = LifeSpan;
        ProcessEvent(FindFunctionChecked(ECHELON_DebugArrow), &Parms);
    }
    void eventSpawnWaveBlasts()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_SpawnWaveBlasts), 0);
    }
    FLOAT eventGetAttenuationFactor()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetAttenuationFactor), &Parms);
        return Parms.ReturnValue;
    }
    void eventHudView(UBOOL bIn)
    {
        struct {
            UBOOL bIn;
        } Parms;
        Parms.bIn = bIn;
        ProcessEvent(FindFunctionChecked(ECHELON_HudView), &Parms);
    }
    UBOOL eventNotifyPrePickup(AController *Instigator)
    {
        struct {
            AController *Instigator;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Instigator = Instigator;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyPrePickup), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventExploseAtTheEnd()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ExploseAtTheEnd), &Parms);
        return Parms.ReturnValue;
    }
    void eventSetPower(UBOOL bOn)
    {
        struct {
            UBOOL bOn;
        } Parms;
        Parms.bOn = bOn;
        ProcessEvent(FindFunctionChecked(ECHELON_SetPower), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEGameplayObject, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_H
