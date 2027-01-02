// level_streaming.cpp -- ULevel: the zones of the level, and the textures and meshes that they need
#include "../actor/level_infos.h"
#include "../actor/ocean_info.h"
#include "../actor/ocean_water_info.h"
#include "../engine/editor_globals.h"
#include "../materials/material.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../terrain/terrain_info.h"
#include "level.h"
#include "model.h"

// A set of numbers, one bit for each. The name is invented.
struct FBitArray {
    TArray<DWORD> Bits;
    DWORD         NumBits;

    FBitArray(DWORD InNumBits) : NumBits(InNumBits) { Bits.AddZeroed((NumBits + 31) >> 5); }
    UBOOL Test(DWORD Bit) const { return Bits(Bit >> 5) & (1 << (Bit & 31)); }
    void Set(DWORD Bit) { Bits(Bit >> 5) |= 1 << (Bit & 31); }
};

// ULevel::CollectStaticMeshes
//
// Adds the meshes of all actors that a set of zones needs. The actors that never move are only looked at when
// Mode is not 2, the others are left out when it is 1. The name is invented.
void ULevel::CollectStaticMeshes(TArray<UStaticMesh *> &Meshes, const FZoneSet &Visible, const FZoneSet &Loaded, INT Mode)
{
    LoadedZones = Loaded;
    UBOOL bStaticOnly = Mode == 1;
    INT First = GIsEditor ? 0 : Mode != 2 ? 0 : iFirstDynamicActor;
    INT End = Actors.Num();
    TArray<UStaticMesh *> Removed;
    for (INT i = First; i < End; i++) {
        AActor *Actor = Actors(i);
        if (Actor) {
            if (Actor->bIsStreamable && (!bStaticOnly || Actor->bStatic)) {
                if (!GIsEditor) {
                    Actor->CollectStaticMeshes(Meshes, (const FZoneBits *)&Visible);
                } else {
                    TArray<UStaticMesh *> Found;
                    Actor->CollectStaticMeshes(Found, (const FZoneBits *)&Visible);
                    for (INT j = 0; j < Found.Num(); j++) {
                        if (Removed.FindItemIndex(Found(j)) == INDEX_NONE) {
                            Meshes.AddUniqueItem(Found(j));
                        }
                    }
                }
            } else if (GIsEditor && !Actor->bIsStreamable) {
                TArray<UStaticMesh *> Found;
                Actor->CollectStaticMeshes(Found, 0);
                for (INT j = 0; j < Found.Num(); j++) {
                    Meshes.RemoveItem(Found(j));
                    Removed.AddUniqueItem(Found(j));
                }
            }
        }
    }
    LoadedZones.Clear();
}

// ULevel::CollectTextures
//
// Adds the textures of all actors that a set of zones needs. The actors that never move are only looked at when
// Mode is not 2, the others are left out when it is 1. The name is invented.
void ULevel::CollectTextures(TArray<UTexture *> &Textures, const FZoneSet &Visible, const FZoneSet &Loaded, INT Mode)
{
    LoadedZones = Loaded;
    UBOOL bStaticOnly = Mode == 1;
    INT First = GIsEditor ? 0 : Mode != 2 ? 0 : iFirstDynamicActor;
    INT End = Actors.Num();
    if (Mode != 2) {
        FBitArray Seen(Model->Surfs.Num());
        for (INT i = 1; i < Model->Nodes.Num(); i++) {
            const FBspNode &Node = Model->Nodes(i);
            if (Visible.Test(Node.iZone[0]) || Visible.Test(Node.iZone[1])) {
                if (!Seen.Test(Node.iSurf)) {
                    Seen.Set(Node.iSurf);
                    const FBspSurf &Surf = Model->Surfs(Node.iSurf);
                    if (Surf.Material && !(Surf.PolyFlags & 0x89) && !(Surf.PolyFlags & 0x4000000)
                        && !(Surf.unk_58 & 8)) {
                        Surf.Material->CollectStreamedTextures(Textures);
                    }
                }
            }
        }
    }
    TArray<UTexture *> Removed;
    for (INT i = First; i < End; i++) {
        AActor *Actor = Actors(i);
        if (Actor) {
            if (Actor->bIsStreamable && (!bStaticOnly || Actor->bStatic)) {
                if (!GIsEditor) {
                    Actor->CollectTextures(Textures, (const FZoneBits *)&Visible);
                } else {
                    TArray<UTexture *> Found;
                    Actor->CollectTextures(Found, (const FZoneBits *)&Visible);
                    for (INT j = 0; j < Found.Num(); j++) {
                        if (Removed.FindItemIndex(Found(j)) == INDEX_NONE) {
                            Textures.AddUniqueItem(Found(j));
                        }
                    }
                }
            } else if (GIsEditor && !Actor->bIsStreamable) {
                TArray<UTexture *> Found;
                Actor->CollectTextures(Found, 0);
                for (INT j = 0; j < Found.Num(); j++) {
                    Textures.RemoveItem(Found(j));
                    Removed.AddUniqueItem(Found(j));
                }
            }
        }
    }
    LoadedZones.Clear();
}

// ULevel::ListTerrains: gives every zone the list of the terrains in it. The name is invented.
void ULevel::ListTerrains()
{
    if (Model) {
        for (INT i = 0; i < Model->NumZones; i++) {
            AZoneInfo *Zone = Model->Zones[i].ZoneActor;
            if (Zone) {
                Zone->Terrains.Empty();
            }
        }
        for (INT i = 0; i < Actors.Num(); i++) {
            if (Actors(i) && Actors(i)->IsA(ATerrainInfo::StaticClass())) {
                Actors(i)->SetZone(1, 0);
                ATerrainInfo *Terrain = Cast<ATerrainInfo>(Actors(i));
                Actors(i)->Region.Zone->Terrains.AddUniqueItem(Terrain);
            }
        }
        if (GetLevelInfo()) {
            GetLevelInfo()->Terrains.Empty();
        }
    }
}

// ULevel::ListOceans
//
// Gives the zone of the sky the list of the oceans, and every zone that open water names that water. The name is
// invented.
void ULevel::ListOceans()
{
    if (Model) {
        for (INT i = 0; i < Model->NumZones; i++) {
            AZoneInfo *Zone = Model->Zones[i].ZoneActor;
            if (Zone) {
                Zone->Oceans.Empty();
            }
        }
        for (INT i = 0; i < Actors.Num(); i++) {
            if (Actors(i) && Actors(i)->IsA(ASkyZoneInfo::StaticClass())) {
                ASkyZoneInfo *Sky = Cast<ASkyZoneInfo>(Actors(i));
                if (Sky) {
                    for (INT j = 0; j < Actors.Num(); j++) {
                        if (Actors(j) && Actors(j)->IsA(AEOceanInfo::StaticClass())) {
                            Actors(j)->SetZone(1, 0);
                            AEOceanInfo *Ocean = Cast<AEOceanInfo>(Actors(j));
                            Sky->Oceans.AddUniqueItem(Ocean);
                        }
                    }
                }
                break;
            }
        }
        if (GetLevelInfo()) {
            GetLevelInfo()->Oceans.Empty();
        }
        for (INT i = 0; i < Actors.Num(); i++) {
            AActor *Actor = Actors(i);
            if (Actor && Actor->IsA(AEOceanWaterInfo::StaticClass())) {
                AEOceanWaterInfo *Water = (AEOceanWaterInfo *)Actor;
                for (INT j = 0; j < Water->ZoneList.Num(); j++) {
                    AZoneInfo *Zone = Water->ZoneList(j);
                    if (Zone) {
                        Model->Zones[Zone->Region.ZoneNumber].Actors.AddUniqueItem(Water);
                    }
                }
            }
        }
    }
}

// ULevel::CollectZoneMeshes: what the actors in the sight of one zone need. The name is invented.
void ULevel::CollectZoneMeshes(TArray<UStaticMesh *> &Meshes, INT iZone, INT Mode, UBOOL bThisZoneOnly)
{
    if (iZone > 0) {
        FZoneSet Zones;
        if (bThisZoneOnly) {
            Zones.Clear();
            Zones.Set(iZone);
        } else {
            Zones = CollectZones(ZONES_AlwaysLoaded | ZONES_Visible, iZone, 0);
        }
        CollectStaticMeshes(Meshes, Zones, CollectZones(ZONES_Own, iZone, 0), Mode);
    }
}

// ULevel::CollectZoneTextures: what the actors in the sight of one zone need. The name is invented.
void ULevel::CollectZoneTextures(TArray<UTexture *> &Textures, INT iZone, INT Mode, UBOOL bThisZoneOnly)
{
    if (iZone > 0) {
        FZoneSet Zones;
        if (bThisZoneOnly) {
            Zones.Clear();
            Zones.Set(iZone);
        } else {
            Zones = CollectZones(ZONES_AlwaysLoaded | ZONES_Visible, iZone, 0);
        }
        CollectTextures(Textures, Zones, CollectZones(ZONES_Own, iZone, 0), Mode);
    }
}
