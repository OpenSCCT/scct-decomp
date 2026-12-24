// map_system.h -- AE3DMapSystem
#ifndef CAMPAIGN_GAME_HUD_MAP_SYSTEM_H
#define CAMPAIGN_GAME_HUD_MAP_SYSTEM_H

#include "../../actor/actor.h"

class AE3DBeacon;
class AE3DCameraTarget;
class AEAIZone;
class AEPlayerController;
class AEZoneInfo;
class AStaticMeshActor;
class UMaterial;

enum e3DMapApplyShader {
    e3DApply_None,
    e3DApply_Wall,
    e3DApply_Floor,
    e3DApply_Both,
};

enum e3DMapToggle {
    e3DToggle_All,
    e3DToggle_Adjacent,
    e3DToggle_Selected,
};

enum e3DMapStructure {
    e3DStruct_Floor,
    e3DStruct_Wall,
};

// Echelon.E3DMapSystem.st3DMapBlackBox: 0x58 bytes
struct Fst3DMapBlackBox {
    FString BBName;
    AStaticMeshActor *BBRoom;
    TArray<AStaticMeshActor *> BBAdjacentRooms;
    AE3DCameraTarget *BBCameraTarget;
    AEAIZone *BBAIZone;
    TArray<AEAIZone *> BBAIZones;
    TArray<AEZoneInfo *> BBZoneInfos;
    FVector targetPos;
    TArray<INT> AdjacentRoomsIdx;
    DWORD bHiddenArea : 1;
    DWORD bVisited : 1;
    DWORD bCurrent : 1;
};

// Echelon.E3DMapSystem.st3DMapBeacon: 0x18 bytes
struct Fst3DMapBeacon {
    FString BeaconID;
    TArray<AE3DBeacon *> Beacons;
};

// Echelon.E3DMapSystem.st3DMapObjective: 0x1c bytes
struct Fst3DMapObjective {
    FString ObjID;
    TArray<Fst3DMapBeacon> Beacons;
    DWORD bCompleted : 1;
};

// Echelon.E3DMapSystem: 0x340 bytes, 166 virtual functions
class AE3DMapSystem : public AActor {
public:
    TArrayNoInit<Fst3DMapBlackBox> MapBBs;
    TArrayNoInit<Fst3DMapObjective> MapObjectives;
    TArrayNoInit<AStaticMeshActor *> MapPath;
    TArrayNoInit<INT> MapPathIdx;
    UMaterial *Shader_DefaultWall;
    UMaterial *Shader_DefaultFloor;
    UMaterial *Shader_Player;
    UMaterial *Shader_Selected;
    UMaterial *Shader_SelectedPlayer;
    BYTE ePlayer;  // e3DMapApplyShader
    BYTE eSelected;  // e3DMapApplyShader
    FLOAT fMinZoom;
    FLOAT fMaxZoom;
    FLOAT fZoomSpeed;
    FLOAT fZoom;
    INT iMinPitch;
    INT iMaxPitch;
    INT iMinYaw;
    INT iMaxYaw;
    FLOAT fRotSpeed;
    FVector CamPosition;
    DWORD bActive : 1;
    BYTE e3DToggle;  // e3DMapToggle
    AEPlayerController *currentEpc;
    INT iSelected;
    INT iSelectedIdx;

    virtual ~AE3DMapSystem() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostEditMove();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void PostLoad();
    virtual void CheckForErrors();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    void RefreshBBs();
    void InitSystem();
    void UpdateSystem();
    UBOOL IsUsingAlarms() const;
    UBOOL IsAdjacent(const TArray<INT> &Adjacents, INT a) const;
    UBOOL IsAlarmed(const INT &a) const;
    INT GetCurrent() const;
    INT GetCurrentIdx() const;
    void UpdateBools(UBOOL &bAllowChangingFloor, UBOOL &bAllowChangingWall,
        const BYTE &eApplyShader) const;
    UBOOL ApplyShader(const Fst3DMapBlackBox *bb, const BYTE &eApplyShader, UMaterial *material,
        const UBOOL &bAllowChangingFloor = 1, const UBOOL &bAllowChangingWall = 1);
    void Show(AEPlayerController *epc, const UBOOL &bShow);
    void NotifyVisitedZone(AEZoneInfo *zone);
    void NotifyToggleZone(const FString &id, const UBOOL &bShow);
    void NotifyToggleObj(const FString &id, const UBOOL &bShow);
    void NotifyToggleBeacon(const FString &id, const UBOOL &bShow);
    void NotifyMovedBeacon(const FString &id, const INT &newPos);
    void CycleBB(const UBOOL &bNext);
    void ToggleHidden();
    void Set3DMapToggle(const e3DMapToggle in_e3DMapToggle);

    DECLARE_LAZY_CLASS_IN(AE3DMapSystem, L"Echelon")
};

#endif // CAMPAIGN_GAME_HUD_MAP_SYSTEM_H
