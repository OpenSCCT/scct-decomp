// echelon_level_info.h -- AEchelonLevelInfo
#ifndef CAMPAIGN_GAME_MISSION_ECHELON_LEVEL_INFO_H
#define CAMPAIGN_GAME_MISSION_ECHELON_LEVEL_INFO_H

#include "../../actor/level_infos.h"
#include "../../object/object_enums.h"

class AActor;
class ABrush;
class AController;
class AE3DMapSystem;
class AEAIManager;
class AEAIPawn;
class AEGameplayObject;
class AEInfoPoint;
class AELaserMicVolume;
class AEMapCompass;
class AEMusic;
class AEPattern;
class AEPlayerController;
class AESurroundAmbience;
class AEZoneInfo;
class APawn;
class UClass;
class UECoopTrainingPattern;
class UEGlobalMissionManager;
class UENavMesh;
class UMaterial;
class UMesh;
class UMeshAnimation;
class USound;

enum BarkClasses {
    BC_None,
    BC_SpanishExp,
    BC_SpanishInexp,
    BC_KoreanExp,
    BC_KoreanInexp,
    BC_JapanExp,
    BC_JapanInexp,
    BC_UsaExp,
    BC_UsaInexp,
};

enum SchEvent {
    LightTurnedOff,
    LightDestroyed,
    SeeEnemyBarely,
    SeeEnemyPartially,
    SeeEnemyMostly,
    QuietFootSteps,
    HeavyFootSteps,
    ObjectNoise,
    ObjectDestroyed,
    ExplosionNoise,
    ScreamNoise,
    SetEnemy,
};

// Echelon.EchelonLevelInfo.stHackLevelPerDiff: 0x4 bytes
struct FstHackLevelPerDiff {
    BYTE Diff_1;  // eHackLevel
    BYTE Diff_2;  // eHackLevel
    BYTE Diff_3;  // eHackLevel
    BYTE Diff_4;  // eHackLevel
};

// Echelon.EchelonLevelInfo.sSurfaceSubTexLink: 0x18 bytes
struct FsSurfaceSubTexLink {
    BYTE surfType;  // ESurfaceType
    INT X;
    INT Y;
    INT Width;
    INT Height;
    FLOAT Scale;
};

// Echelon.EchelonLevelInfo.sSurfaceEffectInfo: 0xc bytes
struct FsSurfaceEffectInfo {
    BYTE surfType;  // ESurfaceType
    UClass *impactClass;  // class<Engine.Emitter>
    UClass *explosionClass;  // class<Engine.Emitter>
};

// Echelon.EchelonLevelInfo.SLadderLock: 0xc bytes
struct FSLadderLock {
    APawn *LockingPawn;
    INT GEID;
    BYTE LockInfo;
};

// Echelon.EchelonLevelInfo.stHackedDevice: 0x8 bytes
struct FstHackedDevice {
    AEGameplayObject *device;
    INT increment;
};

// Echelon.EchelonLevelInfo.Bank: 0x40 bytes
struct FBank {
    USound *CasualSB;
    USound *NormalSB;
    USound *RepetitionSB;
    USound *HighStressSB;
    TArray<USound *> CasualBS;
    TArray<USound *> NormalBS;
    TArray<USound *> RepetitionBS;
    TArray<USound *> HighStressBS;
};

// Echelon.EchelonLevelInfo.BarkEvent: 0x254 bytes
struct FBarkEvent {
    BYTE ID;  // AIEventType
    INT GenericType;
    FBank Banks[9];
    BYTE Restriction;  // EBarkRestriction
    FLOAT fNextValidTime;
    INT Variation;
};

// Echelon.EchelonLevelInfo.SAIStamp: 0x18 bytes
struct FSAIStamp {
    BYTE EventType;  // SchEvent
    AActor *LocObj;
    FLOAT Delay;
    TArray<AEAIPawn *> AffectedNPCs;
};

// Echelon.EchelonLevelInfo: 0xb2c bytes, 178 virtual functions
class AEchelonLevelInfo : public ALevelInfo {
public:
    TArrayNoInit<FBarkEvent> BarkEvents;
    USound *RepetitionSound;
    TArrayNoInit<FPatternInfo> Patterns;
    UClass *PatternClass;  // class<Echelon.EPattern>
    UClass *StartPatternClass;  // class<Echelon.EPattern>
    UClass *AlarmPatternClass;  // class<Echelon.EPattern>
    DWORD bAllowFlashlightsEverywhere : 1;
    DWORD bOnlyUseSingleShot : 1;
    DWORD bIgnoreAlarmStage : 1;
    DWORD bLiteWarnings : 1;
    TArrayNoInit<FSAIStamp> AIScheduler;
    FEAIEvent TempEvent;
    FLOAT fHollywoodFactorOn100;
    AActor *CoverAct;
    TArrayNoInit<UMeshAnimation *> SpecialEventAnims;
    TArrayNoInit<UMeshAnimation *> SpecialEventAnimsPlayer;
    TArrayNoInit<AEGameplayObject *> Mirrors;
    UMesh *SamMesh;
    UMesh *SamMeshAlternate;
    AEGameplayObject *HandCuffs;
    DWORD SamsAttacksNeverKill : 1;
    AE3DMapSystem *Mini3DMapSystem;
    AEMapCompass *MapCompass;
    UMaterial *Led_Red_ON;
    UMaterial *Led_Red_OFF;
    UMaterial *Led_Green_ON;
    UMaterial *Led_Green_OFF;
    FstHackLevelPerDiff NormalDiff;
    FstHackLevelPerDiff HardDiff;
    FstHackLevelPerDiff ExpertDiff;
    UECoopTrainingPattern *TrainingPatterns;
    TArrayNoInit<FstHackedDevice> HackedDevices;
    AEPattern *Pattern;
    AEPattern *AlarmPattern;
    AEInfoPoint *InfoPointList;
    AEAIManager *LevelAIManager;
    INT AlarmStage;
    FLOAT AlarmModifier[5];
    FLOAT afLastBarked[44];
    FLOAT LastWhistleTime;
    USound *RandomWhistle;
    UEGlobalMissionManager *GMM;
    DWORD didTicksPlayerInfo : 1;
    DWORD didTicksSavegame : 1;
    DWORD didTicksStartPattern : 1;
    DWORD didSpawnPattern : 1;
    TArrayNoInit<FSLadderLock> LadderLockArray;
    DWORD bMusicEnabled : 1;
    DWORD DisableOcclusion : 1;
    AEMusic *MusicObj;
    FLOAT MaxEffectValue;
    AELaserMicVolume *LaserMicVolume;
    USound *AlertSound;
    USound *AlertStopSound;
    USound *FireAlarmSound;
    USound *FireAlarmStopSound;
    BYTE Country;  // MapCountry
    AESurroundAmbience *SurrAmb;
    AESurroundAmbience *SurrAmbB;
    TArrayNoInit<FsSurfaceEffectInfo> SurfaceEffectInfos;
    TArrayNoInit<FsSurfaceSubTexLink> ImpactSurfaceToSubTexLink;
    TArrayNoInit<FsSurfaceSubTexLink> FootStepSurfaceToSubTexLink;
    UClass *DefaultWaterSplash;  // class<Engine.Emitter>
    UClass *DefaultFootstepWaterHuge;  // class<Engine.Emitter>
    UClass *DefaultFootstepWater;  // class<Engine.Emitter>
    UClass *DefaultFootstepWaterSmall;  // class<Engine.Emitter>
    UClass *DefaultFireEffect;  // class<Engine.Emitter>
    TArrayNoInit<AActor *> doorsLinkedToPortal;
    TArrayNoInit<ABrush *> portalsBrush;

    virtual ~AEchelonLevelInfo() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostBeginPlay();
    virtual void PostEditLoad();
    virtual void VerifyOccData();
    virtual void NotifyNPCofNavMeshChanges(UENavMesh *aNavMesh);
    virtual void RemoveFromAllUsersAcknowledgeList(AActor *exChangedActor);
    virtual void GetPatternsArray(TArray<FPatternInfo> **pPatterns);
    virtual void sendPatternEvent(FName &PatternID, FName &JumpLabel,
        AController *PlayerController = 0);
    virtual UBOOL GetPatternID(INT &PatternIdx, FName &PatternID);
    virtual void AddPlayerStats(eMMStatAction action, AActor *reference);
    virtual void GetPatternDebugInfo(FString &strPatternDebugInfo, INT iPatternIndex);
    virtual void DistantRumble(const FVector Loc, FLOAT MaxDist, FLOAT VibrateStrength,
        FLOAT ShakeStrength);

    void LockLadder(INT ID, APawn *LockingPawn, BYTE LockInfo);
    void UnlockLadder(INT ID);
    FSLadderLock GetLadderLock(INT ID);
    const FsSurfaceEffectInfo *RetreiveInfoFromSurface(ESurfaceType surfaceType);
    void AddImpact(const FVector &location, FRotator impactDir, FRotator surfNrm,
        const UBOOL &footStep, const UBOOL &invert, const INT &decalIndex);
    void GetHackingInstance(AEPlayerController *epc, AEGameplayObject *device,
        const UBOOL &bAddDiffLevel = 0);
    void IncrementHackingLevel(AEGameplayObject *device);
    void NotifyVisitedZone(AEZoneInfo *zone);
    void LoadPlayerAnims();

    // Functions that scripts call.
    void execAddImpact(FFrame &Stack, void *const Result);
    void execNotifyVisitedZone(FFrame &Stack, void *const Result);
    void execIsLadderLockedBy(FFrame &Stack, void *const Result);
    void execIsLadderLocked(FFrame &Stack, void *const Result);
    void execUnlockLadder(FFrame &Stack, void *const Result);
    void execLockLadder(FFrame &Stack, void *const Result);
    void execIsPlayingOnline(FFrame &Stack, void *const Result);
    void execNativeBeginPlay(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEchelonLevelInfo, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_ECHELON_LEVEL_INFO_H
