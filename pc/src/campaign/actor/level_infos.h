// level_infos.h -- AInfo, AZoneInfo and ALevelInfo: what a level knows about its zones and itself
#ifndef CAMPAIGN_ACTOR_LEVEL_INFOS_H
#define CAMPAIGN_ACTOR_LEVEL_INFOS_H

#include "../object/object_enums.h"
#include "actor.h"
#include "../engine/event_names.h"

class UClass;
class APawn;
class AActor;
class AController;
class AEAIVolume;
class AEAIZone;
class AEInfoPoint;
class AEOceanInfo;
class AEVariable;
class AGameInfo;
class ANavMeshActor;
class ANavigationPoint;
class APhysicsVolume;
class APlayerController;
class APlayerStart;
class ASkyZoneInfo;
class ATerrainInfo;
class AZoneInfo;
class UDecalTextureCollection;
class UECinInfo;
class UENavMesh;
class UEPatrolInfo;
class UGlobalInteractionManager;
class ULevelSummary;
class UMaterial;
class UMeshAnimation;
class UObject;
class UProceduralTexture;
class USCX_eev_material;
class USound;
class UStreamer;
class UTexture;
class UWeather;

// Engine.Info: 0x2b4 bytes
class AInfo : public AActor {
public:

    DECLARE_LAZY_CLASS_IN(AInfo, L"Engine")

    virtual ~AInfo() { ConditionalDestroy(); }
};

// Engine.ZoneInfo: 0x3b4 bytes
class AZoneInfo : public AInfo {
public:
    ASkyZoneInfo *SkyZone;
    FName ZoneTag;
    DWORD bFogZone : 1;
    DWORD bTerrainZone : 1;
    DWORD bDistanceFog : 1;
    DWORD bAmbientHeat : 1;
    DWORD bUsePortalFix : 1;
    DWORD bFlashlightZone : 1;
    BYTE VolumeSize;  // EVolumeSize
    TArrayNoInit<AActor *> CustomEchelonLightExclusion;
    TArrayNoInit<ATerrainInfo *> Terrains;
    TArrayNoInit<AEOceanInfo *> Oceans;
    FLOAT OldFogStart;
    FLOAT OldFogEnd;
    FLOAT OldFogDensity;
    FLOAT DiffFogStart;
    FLOAT DiffFogEnd;
    FLOAT DiffFogDensity;
    FLOAT fTargetDelay;
    FLOAT fEndTime;
    FLOAT AmbientHeatLevel;
    BYTE AmbientBrightness;
    BYTE AmbientHue;
    BYTE AmbientSaturation;
    DWORD bCharAmbient : 1;
    BYTE CharAmbientBrightness;
    BYTE CharAmbientHue;
    BYTE CharAmbientSaturation;
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    BYTE DistanceFogDensity;
    BYTE FogNoiseIntensity;
    UTexture *EnvironmentMap;
    FLOAT TexUPanSpeed;
    FLOAT TexVPanSpeed;
    BYTE NoLightEnvBrightness;
    UMaterial *SpotVolumeMaterial;
    INT DynamicLightCount;
    INT ActiveLightCount;
    FLOAT EnteredTime;
    TArrayNoInit<AZoneInfo *> InvisibleZones;
    TArrayNoInit<AZoneInfo *> ExclusionZones;
    TArrayNoInit<USound *> m_EnterSounds;
    TArrayNoInit<USound *> m_ExitSounds;
    BYTE Sound_type;  // ESoundSlot
    DWORD InteriorZone : 1;
    DWORD RoofZone : 1;
    USound *AmbianceSounds[4];
    FLOAT AmbianceVolumeLevel;
    DWORD hideOcean : 1;
    DWORD alwaysLoaded : 1;
    BYTE ReverbEffect;  // EReverbType
    TArrayNoInit<AZoneInfo *> ForcedHearingZones;
    USound *LocalizedSound;
    INT EstimateTextureKb;
    DWORD bAffectedByWeather : 1;

    virtual ~AZoneInfo() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostEditChange();  // 16: 0x97230
    virtual void CheckForErrors();  // 105: 0x8dc70
    virtual void VirtualSlot147(INT, INT, INT);  // 147: 0x915b0

    // New virtual functions, with their slots.
    virtual void VirtualSlot166();  // 166: 0x94d90

    void execZoneActors(FFrame &Stack, void *const Result);
    void execSetDynamicPermeating(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventSetDistanceFog(FLOAT _fStartDist, FLOAT _fEndDist, FLOAT _fDensity, FLOAT _fTargetDelay)
    {
        struct {
            FLOAT _fStartDist;
            FLOAT _fEndDist;
            FLOAT _fDensity;
            FLOAT _fTargetDelay;
        } Parms;
        Parms._fStartDist = _fStartDist;
        Parms._fEndDist = _fEndDist;
        Parms._fDensity = _fDensity;
        Parms._fTargetDelay = _fTargetDelay;
        ProcessEvent(FindFunctionChecked(ENGINE_SetDistanceFog), &Parms);
    }
    void eventActorLeaving(AActor *Other)
    {
        if (IsProbing(NAME_ActorLeaving)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_ActorLeaving), &Parms);
        }
    }
    void eventActorEntered(AActor *Other)
    {
        if (IsProbing(NAME_ActorEntered)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_ActorEntered), &Parms);
        }
    }
    void eventTick(FLOAT DeltaSeconds)
    {
        if (IsProbing(NAME_Tick)) {
            struct {
                FLOAT DeltaSeconds;
            } Parms;
            Parms.DeltaSeconds = DeltaSeconds;
            ProcessEvent(FindFunctionChecked(ENGINE_Tick), &Parms);
        }
    }

    DECLARE_LAZY_CLASS_IN(AZoneInfo, L"Engine")

    void SetDynamicPermeating();        // 0x8fcf0: sets the zone's bit in the set at ULevel+0x3ab0; the name is invented
};

enum ELevelAction {
    LEVACT_None,
    LEVACT_Loading,
    LEVACT_Saving,
    LEVACT_Connecting,
    LEVACT_Precaching,
};

enum eLevelSpecs {
    LSPECS_NORMAL,
    LSPECS_TRAINING,
};

enum EMISSIONMODE {
    EMISSIONMODE_NONE,
    EMISSIONMODE_STORY,
    EMISSIONMODE_MISSION,
    EMISSIONMODE_SILENT,
};

enum EMISSIONDIFFICULTY {
    EMISSIONDIFFICULTY_NONE,
    EMISSIONDIFFICULTY_EASY,
    EMISSIONDIFFICULTY_NORMAL,
    EMISSIONDIFFICULTY_HARD,
};

// Engine.LevelInfo.sDynLin: 0x3c bytes
struct FsDynLin {
    AActor *DynActor;
    FVector SourceLoc;
    FVector TargetLoc;
    FRotator SourceRot;
    FRotator TargetRot;
    FLOAT CurrentDelta;
    FLOAT TargetDelta;
};

// Engine.LevelInfo.sPatrol: 0x24 bytes
struct FsPatrol {
    FName ID;
    DWORD bCircular : 1;
    TArray<UEPatrolInfo *> Info;
    DWORD bWalkBackward : 1;
    FName WaitAnim;
    FName WalkAnim;
    FLOAT WalkSpeed;
};

// Engine.LevelInfo.sCinematic: 0x10 bytes
struct FsCinematic {
    FName ID;
    TArray<UECinInfo *> Info;
};

// Engine.LevelInfo.sFishEyeInfo: 0xc bytes
struct FsFishEyeInfo {
    UTexture *feTexture;
    UTexture *feTextureXbox;
    FLOAT feScale;
};

// Engine.LevelInfo.DecalTemplate: 0xc bytes
struct FDecalTemplate {
    UDecalTextureCollection *decalTextures;
    FLOAT TextureUScale;
    FLOAT TextureVScale;
};

// Engine.LevelInfo.AudioSaveData: 0x58 bytes
struct FAudioSaveData {
    TArray<USound *> CurrentAmbients;
    TArray<AActor *> AmbientPlayers;
    BYTE CurrentReverb;  // EReverbType
    TArray<AActor *> ConvOwners;
    TArray<BYTE> ConvTypes;
    TArray<INT> ConvPriorities;
    TArray<AActor *> SndPlayers;
    TArray<USound *> SavedSounds;
};

// Engine.LevelInfo.sSurfaceDecalInfo: 0x8 bytes
struct FsSurfaceDecalInfo {
    BYTE surfType;  // ESurfaceType
    UTexture *decalTexture;
};

// Engine.LevelInfo.PatternInfo: 0x10 bytes
struct FPatternInfo {
    FName P_Id;
    UClass *P_Class;  // class<Engine.Actor>
    DWORD bNoStop : 1;
    AActor *ScriptedPattern;
};

// Engine.SkyZoneInfo: 0x3b4 bytes
class ASkyZoneInfo : public AZoneInfo {
public:

    DECLARE_LAZY_CLASS_IN(ASkyZoneInfo, L"Engine")
};

// Engine.LevelInfo: 0x880 bytes
class ALevelInfo : public AZoneInfo {
public:
    UTexture *pProjTexture;
    UTexture *pThrowTexture;
    UTexture *pSniperAlphaTexture;
    FAudioSaveData AudioData;
    TArrayNoInit<UMeshAnimation *> UsedMeshAnimation;
    TArrayNoInit<UMeshAnimation *> PlayerAnims;
    FLOAT TimeSeconds;
    INT Year;
    INT Month;
    INT Day;
    INT DayOfWeek;
    INT Hour;
    INT Minute;
    INT Second;
    INT Millisecond;
    BYTE m_eMissionDifficulty;  // EMISSIONDIFFICULTY
    BYTE m_eMissionMode;  // EMISSIONMODE
    DWORD m_bFriendlyFire : 1;
    FStringNoInit Title;
    FStringNoInit Author;
    FStringNoInit LevelEnterText;
    FStringNoInit LocalizedPkg;
    APlayerController *Pauser;
    ULevelSummary *Summary;
    FStringNoInit VisibleGroups;
    BYTE LevelSpecs;  // eLevelSpecs
    DWORD bLonePlayer : 1;
    DWORD bBegunPlay : 1;
    DWORD bPlayersOnly : 1;
    DWORD bDropDetail : 1;
    DWORD bAggressiveLOD : 1;
    DWORD bStartup : 1;
    DWORD bPlayCinematic : 1;
    DWORD bCameraRocking : 1;
    FLOAT speedPitch;
    FLOAT speedYaw;
    FLOAT speedRoll;
    FLOAT strengthPitch;
    FLOAT strengthYaw;
    FLOAT strengthRoll;
    INT PlayCinematicNumber;
    UStreamer *Streamer;
    FVector CameraLocationDynamic;
    FVector CameraLocationTop;
    FVector CameraLocationFront;
    FVector CameraLocationSide;
    FRotator CameraRotationDynamic;
    DWORD IndependantSkyFog : 1;
    FLOAT Brightness;
    UTexture *DefaultTexture;
    UTexture *BrushDefaultTexture;
    UTexture *FallBackTextures[24];
    TArrayNoInit<FDecalTemplate> DecalTemplates;
    UTexture *WhiteSquareTexture;
    UTexture *LargeVertex;
    BYTE LevelAction;  // ELevelAction
    TArrayNoInit<FsFishEyeInfo> FishEyeInfos;
    DWORD bNeverPrecache : 1;
    TArrayNoInit<UProceduralTexture *> visibleProceduralTextures;
    FStringNoInit ComputerName;
    FStringNoInit EngineVersion;
    FStringNoInit MinNetVersion;
    DWORD bMultiplayerMap : 1;
    DWORD stepOneFrame : 1;
    DWORD bForceZoneStreaming : 1;
    AGameInfo *Game;
    APlayerStart *PlayerStartList;
    UGlobalInteractionManager *GIM;
    ANavigationPoint *NavigationPointList;
    AController *ControllerList;
    TArrayNoInit<AActor *> NavObstacles;
    TArrayNoInit<ANavMeshActor *> NavMeshs;
    TArrayNoInit<UObject *> AIObj;
    TArrayNoInit<APhysicsVolume *> Rooms;
    ANavigationPoint *ValidAttackPoints[10];
    ANavigationPoint *ValidCoverPoints[30];
    ANavigationPoint *CurrentAttackPoint;
    AController *CurrentController;
    TArrayNoInit<AEInfoPoint *> InfoPoints;
    TArrayNoInit<INT> BoneMirrorsNPC;
    TArrayNoInit<INT> BoneMirrorsPlayer;
    TArrayNoInit<APhysicsVolume *> waterVolumes;
    TArrayNoInit<FsCinematic> Cinematics;
    TArrayNoInit<FsPatrol> Patrols;
    DWORD bBaseAlertPropagates : 1;
    TArrayNoInit<FsDynLin> DynLinear;
    TArrayNoInit<FsDynamicEvent> DynamicEvents;
    INT DynamicEventIdx;
    DWORD bAddTriToEnable : 1;
    DWORD bAddTriToDisable : 1;
    DWORD bAddTriToSetJump : 1;
    DWORD bAddTriToSetCrouch : 1;
    DWORD bAddRemoveTriInfo : 1;
    DWORD bShowTriDynEvent : 1;
    TArrayNoInit<AEAIZone *> EAIZones;
    AEAIZone *CurrentSelectedEAIZone;
    INT CurrentAlertLevel;
    AEInfoPoint *CurrentSelectedMemberGuardPoint;
    TArrayNoInit<AEAIVolume *> SpecialSearchVolume;
    TArrayNoInit<AEAIVolume *> SwitchLightVolume;
    DWORD bAIEditingMode : 1;
    DWORD bAlarmSystemIsDisable : 1;
    DWORD DownloadedMap : 1;
    DWORD bIsStartMenu : 1;
    FLOAT m_dT;
    AEVariable *VarObject;
    AActor *ChangedActorsList;
    FStringNoInit SoundMapName;
    DWORD UseDefaultSoundMap : 1;
    USound *FenceSound;
    DWORD bForceMaterialState : 1;
    BYTE ForceMaterialState;  // EMaterialState
    UWeather *Weather;
    TArrayNoInit<INT> BM_ShaderBools;
    FColor NV_ColorTint;
    BYTE NV_AutoGlowStart;
    FColor NV_AutoGlowColor;
    FColor NV_AmbientBoost;
    FLOAT NV_GlowBoost;
    FColor NV_ColorBrightness;
    FLOAT NV_NoiseStrength;
    FLOAT NV_FogBrightnessFactor;
    FLOAT SM3S_DepthRadius;
    FLOAT SM3S_DiskRadius;
    FLOAT SM3S_DiskDepthScale;
    FLOAT SM3S_DiskDepthBias;
    FLOAT SM3S_BlendDepthScale;
    FLOAT SM3S_BlendDepthBias;
    FLOAT SM3S_NoiseStrength;
    FLOAT HDR_GlowStart;
    FLOAT TM_0_AdaptationTime;
    FLOAT TM_1_GlowStrength;
    BYTE TM_2_GlowStart;
    FLOAT TM_3_DarkScale;
    FLOAT TM_4_NormalScale;
    FLOAT TM_5_BrightScale;
    FLOAT TM_6_DarkEnd;
    FLOAT TM_7_NormalStart;
    FLOAT TM_8_NormalEnd;
    FLOAT TM_9_BrightStart;
    FLOAT TM_A_BrightnessMax;
    FLOAT TM_B_BrightnessMin;
    FLOAT TM_C_InitialScale;
    FLOAT TM_NV_0_AdaptationTime;
    FLOAT TM_NV_1_GlowStrength;
    BYTE TM_NV_2_GlowStart;
    FLOAT TM_NV_3_DarkScale;
    FLOAT TM_NV_4_NormalScale;
    FLOAT TM_NV_5_BrightScale;
    FLOAT TM_NV_6_DarkEnd;
    FLOAT TM_NV_7_NormalStart;
    FLOAT TM_NV_8_NormalEnd;
    FLOAT TM_NV_9_BrightStart;
    FLOAT TM_NV_A_BrightnessMax;
    FLOAT TM_NV_B_BrightnessMin;
    FLOAT TM_NV_C_InitialScale;
    FLOAT fThermalFar;
    FLOAT fThermalNear;
    USCX_eev_material *EEV_Active;
    USCX_eev_material *EEV_Inactive;
    USCX_eev_material *EEV_Malfunctioning;
    FColor EEV_NoiseColor;
    FLOAT EEV_DistortionStrength;
    FLOAT EEV_DistortionTexScale;
    FLOAT EEV_GlowWeights[4];
    BYTE CL_Brightness;
    BYTE CL_Hue;
    BYTE CL_Saturation;
    FLOAT CL_Radius;
    FLOAT CL_Height;
    FLOAT SkyScale;
    FColor RV_NoiseColor;

    virtual ~ALevelInfo() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();  // 8: 0x1aa7d0
    virtual void PostEditChange();  // 16: 0x1a8ba0
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x1a96f0
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);  // 78: 0x1a8340
    virtual UBOOL IsMyAIZoneDisabled(APawn *NPC);  // 97: 0x1a8560
    virtual void RemoveSubNavMeshReferences(ANavMeshActor *NavMeshActor,
        FName SubNavMeshID);  // 98: 0x1a8510
    virtual void CheckForErrors();  // 105: 0x1a7c60

    // New virtual functions, with their slots.
    virtual void VerifyOccData();  // 167: 0x1aae40
    virtual UBOOL IsADynamicEventAffectedActor(AActor *Actor,
        FsAffectedActor **anAffectedActor);  // 168: 0x1a8490
    virtual void sendPatternEvent(FName &PatternID, FName &JumpLabel,
        AController *PlayerController = 0);  // 169: 0x1aae50
    virtual void NotifyNPCofNavMeshChanges(UENavMesh *aNavMesh);  // 170: 0x1aae60
    virtual void TriggerDynamicEvent(FName &DynamicEventName, UBOOL bOnDestroy = 0);  // 171: 0x1a87d0
    virtual void GetPatternsArray(TArray<FPatternInfo> **pPatterns);  // 172: 0x1aae70
    virtual UBOOL GetPatternID(INT &PatternIdx, FName &PatternID);  // 173: 0x1aae80
    virtual void RemoveFromAllUsersAcknowledgeList(AActor *exChangedActor);  // 174: 0x1aae90
    virtual void VirtualSlot175(INT, INT);  // 175: 0x1aaea0
    virtual void GetPatternDebugInfo(FString &strPatternDebugInfo, INT iPatternIndex);  // 176: 0x1aaeb0
    virtual void DistantRumble(const FVector Loc, FLOAT MaxDist, FLOAT VibrateStrength,
        FLOAT ShakeStrength);  // 177: 0x1aaec0

    ALevelInfo();
    void ComputeAttackPoint();
    void ComputeNPCVisibility();
    APhysicsVolume *GetDefaultPhysicsVolume();
    void RefillEAIZones();
    void SwitchToGenericNPC(AActor *OldNPC, AActor *NewNPC);
    void ForceMaterState();
    void AddVisibleProceduralTexture(UProceduralTexture *Texture);
    void RumbleShake(FLOAT duration, FLOAT Strength, FLOAT Buildup);
    void RumbleVibrate(FLOAT duration, FLOAT Strength, FLOAT Buildup);
    void AddTotals(EGameStatType Type, FLOAT delta);
    const FDecalTemplate &GetDecalTemplate(DWORD Type) const { return DecalTemplates(Type); }
    UBOOL UseStreaming();
    UBOOL UseTextureStreaming();
    UBOOL UseStaticMeshStreaming();
    UBOOL HeadsetPresent();

    void execAddTotals(FFrame &Stack, void *const Result);
    void execNotifyNPCofNavMeshChanges(FFrame &Stack, void *const Result);
    void execSendPatternEvent(FFrame &Stack, void *const Result);
    void execTriggerDynamicEvent(FFrame &Stack, void *const Result);
    void execRumbleShake(FFrame &Stack, void *const Result);
    void execRumbleVibrate(FFrame &Stack, void *const Result);
    void execRemoveFromAllUsersAcknowledgeList(FFrame &Stack, void *const Result);
    void execHeadsetPresent(FFrame &Stack, void *const Result);
    void execGetLocalURL(FFrame &Stack, void *const Result);
    void execGetAddressURL(FFrame &Stack, void *const Result);

    void DeleteAIObj(UObject *Ref);  // 0x1a8370
    // Whether the streamer of the level loads textures and static meshes in parts. The names are invented.
    UBOOL StreamsTextures();  // 0x1a7d00
    UBOOL StreamsMeshes();  // 0x1a7d20

    // Events that the scripts define.
    void eventPostBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PostBeginPlay), 0);
    }
    void eventAISetPlayerAsEnemy(APlayerController *enemyController)
    {
        struct {
            APlayerController *enemyController;
        } Parms;
        Parms.enemyController = enemyController;
        ProcessEvent(FindFunctionChecked(ENGINE_AISetPlayerAsEnemy), &Parms);
    }
    void eventPlayOneShot(USound *Sound, AActor *Act)
    {
        struct {
            USound *Sound;
            AActor *Act;
        } Parms;
        Parms.Sound = Sound;
        Parms.Act = Act;
        ProcessEvent(FindFunctionChecked(ENGINE_PlayOneShot), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(ALevelInfo, L"Engine")
};

#endif // CAMPAIGN_ACTOR_LEVEL_INFOS_H
