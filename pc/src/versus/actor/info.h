// info.h -- the info actors of a level and of its zones
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// FindLocalPlayerController.
#ifndef VERSUS_ACTOR_INFO_H
#define VERSUS_ACTOR_INFO_H

#include "actor.h"
#include "../core/string_no_init.h"

class AController;
class AGameInfo;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class APlayerStart;
class ASImpactManager;
class ASkyZoneInfo;
class UI3DL2Listener;
class ULevelSummary;
class UObjectPool;
class UTexture;

// Engine.Info, 0x2f8 bytes
class AInfo : public AActor {
public:
    virtual ~AInfo();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.ZoneInfo, 0x340 bytes
class AZoneInfo : public AInfo {
public:
    virtual ~AZoneInfo();
    virtual void PostEditChange();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventActorEntered(AActor *Other);
    void eventActorLeaving(AActor *Other);

    // Functions that scripts call.
    void execZoneActors(FFrame &Stack, void *const Result);

    ASkyZoneInfo *SkyZone;
    ASkyZoneInfo *ForcedSkyZone;
    FName ZoneTag;
    FStringNoInit LocationName;
    BITFIELD bDistanceFog : 1;
    BITFIELD bClearToFogColor : 1;
    FColor m_RefAmbientColor;
    BYTE AmbientBrightness;
    BYTE AmbientHue;
    BYTE AmbientSaturation;
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    FLOAT DistanceFogBlendTime;
    UI3DL2Listener *ZoneEffect;
    BITFIELD bLonelyZone : 1;
    TArrayNoInit<AZoneInfo *> ManualExcludes;
};

// Engine.LevelInfo.SnapCameraStruct
struct FSnapCameraStruct {
    FVector Position;
    FVector RotationRow0;
    FVector RotationRow1;
    FVector RotationRow2;
    INT FOV;
    FLOAT TargetDistance;
};

// Engine.LevelInfo.SnapCameraFloorStruct
struct FSnapCameraFloorStruct {
    FLOAT FloorZ;
    UTexture *FloorMapTexture;
};

// Engine.LevelInfo, 0x55c bytes
class ALevelInfo : public AZoneInfo {
public:
    virtual ~ALevelInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void PreNetReceive(FActorStateRecord *Out);
    virtual void PostNetReceive(FActorStateRecord *Old);
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);
    virtual void SetVolumes();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexture *GetLevelBrief(FString MapName);
    UTexture *GetLevelPicture(FString MapName);
    UObject *GetLevelLoading(FString MapName, BYTE bFlag, BYTE Index);
    void FindLocalPlayerController();
    APlayerController *GetLocalPlayerController()
    {
        if (!LocalPlayerController)
            FindLocalPlayerController();
        return LocalPlayerController;
    }

    // Events: each calls the script function of its name.
    void eventServerTravel(const FString &URL, UBOOL bItems);
    void eventFillPrecacheMaterialsArray();
    void eventFillPrecacheStaticMeshesArray();

    // Functions that scripts call.
    void execDetailChange(FFrame &Stack, void *const Result);
    void execGetAddressURL(FFrame &Stack, void *const Result);
    void execGetLevelBrief(FFrame &Stack, void *const Result);
    void execGetLevelLoading(FFrame &Stack, void *const Result);
    void execGetLevelPicture(FFrame &Stack, void *const Result);
    void execGetLevelSettings(FFrame &Stack, void *const Result);
    void execGetLocalPlayerController(FFrame &Stack, void *const Result);
    void execGetLocalURL(FFrame &Stack, void *const Result);
    void execIsEntry(FFrame &Stack, void *const Result);

    UTexture *pNoise0Gauss;
    UTexture *pThermalTexture_A;
    UTexture *pWhiteDotTexture;
    UTexture *pOmniAtten2D;
    UTexture *pSoundVisionBackground;
    UTexture *pEMFTexture;
    UEchelonLightingMaterial *DefaultEchelonLightMaterial;
    FSnapCameraStruct SnapshotCamera;
    TArrayNoInit<FSnapCameraFloorStruct> MapFloors;
    UTexture *pLinearAttenuationTexture;
    UTexture *pLateAttenuationTexture;
    FLOAT ShadowDarknessScale;
    FLOAT TimeDilation;
    FLOAT TimeSeconds;
    INT Year;
    INT Month;
    INT Day;
    INT DayOfWeek;
    INT Hour;
    INT Minute;
    INT Second;
    INT Millisecond;
    FLOAT PauseDelay;
    FLOAT DecalStayScale;
    BYTE PhysicsDetailLevel;
    FStringNoInit Title;
    FStringNoInit Author;
    FStringNoInit LevelEnterText;
    FStringNoInit LocalizedPkg;
    APlayerReplicationInfo *Pauser;
    INT RecommendedNumPlayers;
    ULevelSummary *Summary;
    FStringNoInit VisibleGroups;
    FStringNoInit SelectedGroups;
    BITFIELD bLonePlayer : 1;
    BITFIELD bBegunPlay : 1;
    BITFIELD bPlayersOnly : 1;
    BITFIELD bDropDetail : 1;
    BITFIELD bAggressiveLOD : 1;
    BITFIELD bStartup : 1;
    BITFIELD bCapFramerate : 1;
    BITFIELD bNeverPrecache : 1;
    BYTE DetailMode;
    FVector CameraLocationDynamic;
    FVector CameraLocationTop;
    FVector CameraLocationFront;
    FVector CameraLocationSide;
    FRotator CameraRotationDynamic;
    USound *Song;
    INT SendAtTime;
    BYTE GEActivationMask;
    BYTE MTVSlope;
    BYTE MTVOffset;
    BYTE GlowThreshold;
    FLOAT Brightness;
    UTexture *Screenshot;
    UTexture *DefaultTexture;
    UTexture *WireframeTexture;
    UTexture *WhiteSquareTexture;
    UTexture *LargeVertex;
    INT HubStackLevel;
    BYTE LevelAction;
    AGameReplicationInfo *GRI;
    BYTE NetMode;
    FStringNoInit ComputerName;
    FStringNoInit EngineVersion;
    FStringNoInit MinNetVersion;
    FStringNoInit PreCacheGame;
    AGameInfo *Game;
    FLOAT DefaultGravity;
    UTexture *BindingTex;
    UTexture *HudTex;
    UTexture *BindingTex_DEF;
    UTexture *HudTex_DEF;
    FLOAT fDeathPawnHeight;
    TArrayNoInit<INT> ActionPoints;
    INT NbPointsAttack;
    INT NbPointsDefense;
    APlayerStart *NavigationPointList;
    AController *ControllerList;
    APlayerController *LocalPlayerController;
    FStringNoInit NextURL;
    BITFIELD bNextItems : 1;
    FLOAT NextSwitchCountdown;
    INT waitedClients;
    UObjectPool *ObjectPool;
    TArrayNoInit<UMaterial *> PrecacheMaterials;
    TArrayNoInit<UStaticMesh *> PrecacheStaticMeshes;
    FLOAT m_dT;
    BITFIELD stepOneFrame : 1;
    ASImpactManager *ImpactManager;
    INT iPBEnabled;
};

#endif
