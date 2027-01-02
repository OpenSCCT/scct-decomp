// level.h -- ULevel, a loaded map and the actors in it
#ifndef CAMPAIGN_LEVEL_LEVEL_H
#define CAMPAIGN_LEVEL_LEVEL_H

#include "../actor/level_infos.h"
#include "../collision/aabb_tree.h"
#include "../engine/url.h"
#include "../math/perlin_noise.h"
#include "check_result.h"
#include "model.h"

class AStaticMeshActor;
class UWeather;
struct FLevelLight;         // the actor at 0, a radius at 0x3c (0x198b00); name invented
class ABrush;
class UViewport;
class APawn;
class FMemStack;
class UEngine;
class UModel;

// One actor in a list on a memory stack; the name is invented.
struct FActorLink {
    AActor     *Actor;
    FActorLink *Next;

    FActorLink(AActor *InActor, FActorLink *InNext) : Actor(InActor), Next(InNext) {}
};

// Engine.LevelBase: 0x80 bytes, 24 virtual functions
class ULevelBase : public UObject {
public:
    ULevelBase() : Actors(this), URL((const TCHAR *)0) {}
    ULevelBase(UEngine *InOwner, const FURL &InURL = FURL((const TCHAR *)0))
        : Actors(this), Engine(InOwner), URL(InURL) {}
    virtual ~ULevelBase() { ConditionalDestroy(); }
    virtual void Destroy();                 // 9: 0x12fc80
    virtual void Serialize(FArchive &Ar);   // 10: 0x132a50

    TTransArray<AActor *> Actors;   // 0x28, element 0 is the ALevelInfo
    UEngine              *Engine;   // 0x38
    FURL                  URL;      // 0x3c

    DECLARE_LAZY_CLASS_IN(ULevelBase, L"Engine")
};

// The level's spatial index of colliding actors: 10 virtual functions (the count of the
// implementation that ULevel creates).
class FCollisionHashBase {
public:
    virtual ~FCollisionHashBase();
    virtual void Tick();
    virtual void AddActor(AActor *Actor);
    virtual void RemoveActor(AActor *Actor);
    // What a box that moves from Start to End hits first, as a list on the memory stack. The name is invented.
    virtual FCheckResult *ActorLineCheck(FMemStack &Mem, FVector End, FVector Start, FVector Extent, DWORD TraceFlags,
                                         AActor *SourceActor, AActor *AlsoIgnored);
    // The actors that a box touches and that TraceFlags ask for. The name is that of the Versus function.
    virtual FCheckResult *ActorPointCheck(FMemStack &Mem, FVector Location, FVector Extent, DWORD TraceFlags,
                                          AActor *SourceActor);
    // The actors that a box touches, as a list on the memory stack. The name is invented.
    virtual FCheckResult *ActorBoxCheck(FMemStack &Mem, const FVector &Center, const FVector &Extent);
    // The actors within a radius of a place, as a list on the memory stack. The name is that of the Versus function.
    virtual FCheckResult *ActorRadiusCheck(FMemStack &Mem, FVector Location, FLOAT Radius, INT Option);
    // What an actor would touch at a place, as a list on the memory stack. The name is that of the Versus function.
    virtual FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location, FRotator Rotation,
                                                 DWORD ExtraNodeFlags);
    virtual void VirtualSlot9();

    AABT *StaticActorTree;      // 0x04, the level's tree of the actors that do not move; name invented
};

// Makes the FCollisionHash of a level (0x1e64a0). The name is invented.
FCollisionHashBase *NewCollisionHash();

// Which sets of a zone ULevel::CollectZones adds up. The names are invented.
enum {
    ZONES_Visible = 1,
    ZONES_Connected = 2,
    ZONES_Own = 4,
    ZONES_AlwaysLoaded = 0x80
};

#pragma pack(push, 4)

// Engine.Level: 0x3ad0 bytes, 58 virtual functions (table at 0x110d3e20)
class ULevel : public ULevelBase {
public:
    ULevel();                                                   // 0x133d10
    // An empty level with its info and the brush of the editor. 0x134060
    ULevel(UEngine *InEngine, UBOOL InRootOutside);
    virtual ~ULevel() { ConditionalDestroy(); }
    virtual void PostLoad();                                    // 8: 0x1338f0
    virtual void Destroy();                                     // 9: 0x12fcf0
    virtual void Serialize(FArchive &Ar);                       // 10: 0x134370
    virtual void Modify(UBOOL DoTransArrays);                   // 24: 0x12fcc0
    virtual void SetActorCollision(UBOOL bCollision, UBOOL Option2);    // 25: 0x130700
    // Builds the tree of the actors that do not move. The name is invented.
    virtual void BuildStaticActorTree();                        // 26: 0x1307f0
    virtual void VirtualSlot27(INT Option1, INT Option2);
    virtual void ReconcileActors();                             // 28: 0x131320
    // Keeps where the viewports look and takes their actors away. The name is invented.
    virtual void RememberActors();                              // 29: 0x1308f0
    virtual UBOOL VirtualSlot30(INT Option1, INT Option2);      // 0x12fd20
    virtual void ShrinkLevel();                                 // 31: 0x12fcb0, name invented
    virtual void CompactActors();                               // 32: 0x198740, the name is invented
    virtual UBOOL MoveActor(AActor *Actor, FVector Delta, FRotator NewRotation, FCheckResult &Hit,
                            UBOOL bTest = 0, UBOOL bIgnorePawns = 0, UBOOL bIgnoreBases = 0,
                            UBOOL bNoFail = 0);
    virtual UBOOL FarMoveActor(AActor *Actor, FVector DestLocation, UBOOL bTest = 0, UBOOL bNoCheck = 0,
                               UBOOL bAttachedMove = 0);
    virtual UBOOL DestroyActor(AActor *ThisActor, UBOOL bNetForce = 0);  // 35: 0x197420
    // Gives up what refers to destroyed actors, and the actors. The name is that of Versus.
    virtual void CleanupDestroyed(UBOOL bForce);                // 36: 0x1977f0
    virtual AActor *SpawnActor(UClass *Class, FName InName, FVector Location, FRotator Rotation,
                               AActor *Template = 0, UBOOL bNoCollisionFail = 0, UBOOL bRemoteOwned = 0,
                               AActor *Owner = 0, APawn *Instigator = 0);
    virtual ABrush *SpawnBrush();                               // 38: 0x193940
    // Gives a viewport of the editor its camera. The name is that of Versus.
    virtual void SpawnViewActor(UViewport *Viewport);           // 39: 0x194bf0
    virtual void VirtualSlot40(INT Option1, INT Option2, INT Option3, INT Option4, INT Option5);
    // Moves Location to a place near it where a box of this extent fits. The name is invented.
    virtual UBOOL FindSpot(AActor *Actor, FVector Extent, FVector &Location, DWORD TraceFlags);
    // Moves Location off the surface that a box around it touches. The name is invented.
    virtual UBOOL AdjustSpot(FVector &Location, FVector Extent, UBOOL &bKeepTrying, DWORD TraceFlags);
    // Whether the actor would touch something at a place. The name is invented.
    virtual UBOOL CheckEncroachment(AActor *Actor, FVector Location, FRotator Rotation, UBOOL bTouchNotify);
    // Whether nothing that blocks SourceActor lies in a box, and what does when Hit is given.
    virtual UBOOL SinglePointCheck(FVector Location, FVector Extent, DWORD TraceFlags, AActor *SourceActor,
                                   FCheckResult *Hit);
    virtual FCheckResult *MultiPointCheck(FVector Location, FVector Extent, DWORD TraceFlags, AActor *SourceActor,
                                          FMemStack &Mem);
    // Finds the closest navigation point or light of a place. A guess, the name is invented.
    virtual void VirtualSlot46(FCheckResult &Hit, const FVector &Location, FLOAT Radius);
    virtual void *VirtualSlot47(const FVector &Min, const FVector &Max);
    virtual void VirtualSlot48();
    virtual void VirtualSlot49(const FVector &Start, const FVector &End, INT Option);
    // Whether an actor that moved left the level, a guess: MoveActor looks for a backdrop then.
    virtual UBOOL VirtualSlot50(AActor *Actor, const FVector &Location, const FCheckResult &Hit);
    // Whether rain falls on a place. The name is that of the native.
    virtual UBOOL IsRainingOnLocation(const FVector &Location);
    virtual UBOOL VirtualSlot52(INT Option);
    // How much light falls on a place. RelevantLights and RelevantAmbientColor belong to the actor
    // and keep what the last call found. The name is invented.
    virtual FLOAT GetPointLuminosity(const FVector &Point, TArray<AActor *> &RelevantLights, FColor &RelevantAmbientColor,
                                     AActor *Actor);
    // 54: how much light falls on a place, over all lights near it. The name is invented.
    virtual FLOAT GetLuminosity(const FVector &Point, INT Option1, INT Option2);  // 0x198b00
    // AlsoIgnored is a second actor that the line passes (0x2a9cf0, 0x27f6e0).
    virtual UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                                  const FVector &Start, DWORD TraceFlags, FVector Extent = FVector(0, 0, 0),
                                  AActor *AlsoIgnored = 0, INT Option8 = 0);
    virtual FCheckResult *MultiLineCheck(FMemStack &Mem, FVector End, FVector Start, FVector Extent,
                                         ALevelInfo *Level, DWORD TraceFlags, AActor *SourceActor,
                                         AActor *AlsoIgnored);
    virtual void VirtualSlot57(INT Option);

    UModel             *Model;          // 0x80
    UObject            *unk_84[16];     // saved as objects
    DOUBLE              TimeSeconds;    // game time; execPlayerCanSeeMe subtracts from it (name
                                        // invented)
    FString             unk_cc;
    FPerlinNoise        Noise;          // 0xd8: moves soft bodies in the wind; the name is invented
    FLevelTree          Tree;           // 0x3910, name invented
    FStaticActorTree    StaticActorTree;    // 0x3950, name invented
    TArray<AABTObject *> TreeResult;    // 0x399c, filled by a search in Tree (0x131700); name invented
    UObject            *unk_39a8;       // saved as an object
    INT                 unk_39ac[2];    // saved as one piece of eight bytes
    INT                 unk_39b4;
    INT                 unk_39b8;
    INT                 unk_39bc;
    TArray<AActor *>    unk_39c0;
    TArray<AActor *>    unk_39cc;
    TArray<AActor *>    unk_39d8;
    TArray<UWeather *>  Weathers;       // 0x39e4, each adds itself (0x12e5f0); name invented
    TArray<FLevelLight *> Lights;       // 0x39f0, of the last scene (0x1f9d00); names invented
    INT                 unk_39fc;
    INT                 unk_3a00;
    TArray<AStaticMeshActor *> unk_3a04;    // filled by the renderer (0x1f9f60)
    FCollisionHashBase *Hash;           // 0x3a10
    AActor             *FirstDeleted;   // 0x3a14, a list by AActor::Deleted
    FActorLink         *NewlySpawned;   // 0x3a18, the actors that were made during a tick; name invented
    UBOOL               InTick;         // 0x3a1c, name invented
    UBOOL               Ticked;         // 0x3a20, the value of AActor::bTicked that counts as done; name invented
    INT                 iFirstDynamicActor;     // 0x3a24
    BYTE                unk_3a28[0xc];
    INT                 unk_3a34;
    BYTE                unk_3a38[0x64];
    INT                 NumMoves;       // 0x3a9c, counted by MoveActor; name invented
    BYTE                unk_3aa0[0x10];
    INT                 unk_3ab0;
    INT                 unk_3ab4;
    INT                 unk_3ab8;
    INT                 unk_3abc;
    FZoneSet            LoadedZones;    // 0x3ac0, the zones whose resources are collected; name invented

    // The names of these are invented.
    void UpdateZoneSets(INT iZone, UBOOL bUnused, UBOOL bWithActors);                       // 0x130970
    INT EstimateTextureKb(INT iZone, UBOOL bThisZoneOnly);                                  // 0x131bb0
    FZoneSet CollectZones(DWORD Flags, INT iZone, TArray<INT> *List);                       // 0x131d10
    // Add the meshes and the textures of the actors that Visible zones need. Loaded is kept meanwhile.
    void CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneSet &Visible, const FZoneSet &Loaded,
                             INT Mode);                                                     // 0x132b60
    void CollectTextures(TArray<UTexture *> &Textures, const FZoneSet &Visible, const FZoneSet &Loaded,
                         INT Mode);                                                         // 0x132dd0
    void CollectMaterials(TArray<UMaterial *> &Materials);                                  // 0x133180
    void ListTerrains();                                        // 0x133490
    void ListOceans();                                          // 0x133600
    void ListRainActors();                                      // 0x1327f0
    void CollectZoneMeshes(TArray<UStaticMesh *> &Meshes, INT iZone, INT Mode, UBOOL bThisZoneOnly);    // 0x133a10
    void CollectZoneTextures(TArray<UTexture *> &Textures, INT iZone, INT Mode, UBOOL bThisZoneOnly);   // 0x133ad0
    void DestroyLight(AActor *Light);                           // 0x194ab0, the name is invented
    void HavokCreateWorld();                                    // 0x8a010, an export

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    // The place of an actor in the list, or -1. The name is that of Versus.
    INT GetActorIndex(AActor *Actor)
    {
        for (INT i = 0; i < Actors.Num(); i++)
            if (Actors(i) == Actor)
                return i;
        return -1;
    }

    DECLARE_LAZY_CLASS_IN(ULevel, L"Engine")
};

#pragma pack(pop)

#endif // CAMPAIGN_LEVEL_LEVEL_H
