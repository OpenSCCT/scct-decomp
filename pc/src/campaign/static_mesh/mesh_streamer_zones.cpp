// mesh_streamer_zones.cpp -- UMeshStreamer: which static meshes the zones around the player need
#include "../actor/actor.h"
#include "../engine/editor_globals.h"
#include "../object/class.h"
#include "mesh_stream_views.h"

// UMeshStreamer::RequestZone: notes a zone that is needed from now on, alone or beside others. The name is invented.
void UMeshStreamer::RequestZone(INT Zone, UBOOL bAlone)
{
    if (bAlone)
        Zones.ArrayNum = 0;
    Zones.AddUniqueItem(Zone);
}

// UMeshStreamer::KeepMeshes: makes sure that meshes stay in memory or get there. The name is invented.
void UMeshStreamer::KeepMeshes(const TArray<UStaticMesh *> &Meshes)
{
    for (INT i = 0; i < Meshes.Num(); i++) {
        if (Loaded.FindItemIndex(Meshes(i)) == -1) {
            INT j;
            for (j = 0; j < Loads.Num(); j++) {
                FMeshLoad &Load = Loads(j);
                if (Load.Mesh == Meshes(i)) {
                    Load.Flags &= ~1;
                    break;
                }
            }
            if (j >= Loads.Num())
                Wanted.AddUniqueItem(Meshes(i));
        }
        if (!bLoadAtOnce)
            Unwanted.RemoveItem(Meshes(i));
    }
}

// UMeshStreamer::DropMeshes: lets meshes go that nobody needs any more. The name is invented.
void UMeshStreamer::DropMeshes(const TArray<UStaticMesh *> &Meshes)
{
    for (INT i = 0; i < Meshes.Num(); i++) {
        if (Loaded.FindItemIndex(Meshes(i)) != -1) {
            Unwanted.AddUniqueItem(Meshes(i));
        } else {
            INT j;
            for (j = 0; j < Loads.Num(); j++) {
                FMeshLoad &Load = Loads(j);
                if (Load.Mesh == Meshes(i)) {
                    Load.Flags &= ~1;
                    break;
                }
            }
            if (j >= Loads.Num())
                Wanted.RemoveItem(Meshes(i));
        }
    }
}

// UMeshStreamer::CollectMeshes: all meshes that a list of zones needs. The name is invented.
void UMeshStreamer::CollectMeshes(TArray<UStaticMesh *> &Meshes, TArray<INT> &Zones)
{
    if (GKeepZoneMeshes) {
        for (INT i = 0; i < Zones.Num(); i++) {
            INT Zone = Zones(i);
            TArray<UStaticMesh *> &ZoneMeshes = GetMeshStreamer()->ZoneMeshes(Zone);
            if (Meshes.Num()) {
                for (INT j = 0; j < ZoneMeshes.Num(); j++)
                    Meshes.AddUniqueItem(ZoneMeshes(j));
            } else {
                Meshes.Empty(ZoneMeshes.Num());
                Meshes += ZoneMeshes;
            }
        }
    }
    INT Mode = GKeepZoneMeshes ? 2 : 3;
    Level->CollectStaticMeshes(Meshes, Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, 0, &Zones),
                               Level->CollectZones(ZONES_Own, 0, &Zones), Mode);
}

// UMeshStreamer::IsLoading: whether meshes of a zone, or of a list of zones, are still missing. The name is invented.
UBOOL UMeshStreamer::IsLoading(INT Zone, const TArray<INT> *List)
{
    UBOOL bMissing = 0;
    if (bActive && (!List || List->Num())) {
        UBOOL bWanted;
        {
            FStreamStats Stats;
            GetStats(Stats);
            bWanted = Stats.NumWanted > 0 || Stats.NumLoading > 0;
        }
        if (bWanted) {
            TArray<UStaticMesh *> Meshes;
            TArray<INT> Needed;
            if (!List)
                Needed.AddItem(Zone);
            else
                Needed = *List;
            CollectMeshes(Meshes, Needed);
            for (INT i = 0; i < Meshes.Num(); i++) {
                if (Wanted.FindItemIndex(Meshes(i)) != -1) {
                    bMissing = 1;
                    break;
                }
                INT j;
                for (j = 0; j < Loads.Num(); j++) {
                    if (!(Loads(j).Flags & 1) && Loads(j).Mesh == Meshes(i)) {
                        bMissing = 1;
                        break;
                    }
                }
                if (bMissing)
                    break;
            }
        }
    }
    return bMissing;
}

// AddActorMeshes: adds the meshes that the properties of an actor name and those it shows. The name is invented.
static void AddActorMeshes(AActor *Actor, TArray<UStaticMesh *> &Meshes)
{
    if (Actor) {
        TArray<UStaticMesh *> Found;
        CollectPropertyMeshes(Actor->GetClass(), (BYTE *)Actor, Found, 0);
        Actor->CollectStaticMeshes(Found, 0);
        for (INT i = 0; i < Found.Num(); i++) {
            UStaticMesh *Mesh = Found(i);
            Meshes.AddUniqueItem(Mesh);
        }
    }
}

// UMeshStreamer::ActorCreated: loads what an actor needs that has come into the level or has changed its zone. When
// no present zone shows it, its meshes may go. The name is invented.
void UMeshStreamer::ActorCreated(AActor *Actor)
{
    if (bActive && !bNeedsInit) {
        TArray<UStaticMesh *> Meshes;
        if (Actor->CollectStaticMeshes(Meshes, (const FZoneBits *)&unk_7c)) {
            KeepMeshes(Meshes);
        } else if (Actor->CollectStaticMeshes(Meshes, 0) && Meshes.Num()) {
            TArray<UStaticMesh *> Needed;
            CollectMeshes(Needed, LastZones);
            for (INT i = Meshes.Num() - 1; i >= 0; i--) {
                if (Needed.FindItemIndex(Meshes(i)) != -1)
                    Meshes.Remove(i);
            }
            DropMeshes(Meshes);
        }
    }
}

// UMeshStreamer::CollectZoneMeshes: all meshes that one zone needs, or with -1 all zones. The name is invented.
void UMeshStreamer::CollectZoneMeshes(TArray<UStaticMesh *> &Meshes, INT Zone)
{
    TArray<INT> List;
    if (Zone == -1) {
        for (INT i = 0; i < Level->Model->NumZones; i++)
            List.AddItem(i);
    } else {
        List.AddItem(Zone);
    }
    CollectMeshes(Meshes, List);
}

// UMeshStreamer::CollectAlwaysLoaded: the meshes of actors that no stream file serves, and their names. The name is
// invented.
void UMeshStreamer::CollectAlwaysLoaded(TArray<UStaticMesh *> &Meshes, TArray<FString> *Names)
{
    for (INT i = 0; i < Level->Actors.Num(); i++) {
        AActor *Actor = Level->Actors(i);
        if (Actor && !Actor->bIsStreamable)
            AddActorMeshes(Actor, Meshes);
    }
    if (Names) {
        Names->Empty();
        Names->AddZeroed(Meshes.Num());
        for (INT j = 0; j < Meshes.Num(); j++)
            (*Names)(j) = NameText(Meshes(j));
    }
}

// UMeshStreamer::SetZone: sorts all meshes anew for the zone of the player, or with -1 for the zones asked for.
void UMeshStreamer::SetZone(INT Zone)
{
    if (bNeedsInit)
        Init();
    if (bActive) {
        if (Zone != -1)
            RequestZone(Zone, 1);
        if (Zones.Num()) {
            FZoneSet NewSet, OldSet;
            for (INT i = 0; i < Zones.Num(); i++)
                NewSet.Set(Zones(i));
            for (INT j = 0; j < LastZones.Num(); j++)
                OldSet.Set(LastZones(j));
            if (bZonesChanged || OldSet != NewSet) {
                bZonesChanged = 0;
                TArray<UStaticMesh *> Needed;
                AddVisibleZones(Zones);
                CollectMeshes(Needed, Zones);
                INT i;
                for (i = 0; i < Loaded.Num(); i++) {
                    if (Needed.FindItemIndex(Loaded(i)) == -1)
                        Unwanted.AddUniqueItem(Loaded(i));
                }
                for (i = Wanted.Num() - 1; i >= 0; i--) {
                    if (Needed.FindItemIndex(Wanted(i)) == -1)
                        Wanted.Remove(i);
                }
                for (i = 0; i < Loads.Num(); i++) {
                    if (Needed.FindItemIndex(Loads(i).Mesh) == -1)
                        Loads(i).Flags |= 1;
                }
                KeepMeshes(Needed);
            }
            LastZones.Reset();
            for (INT k = 0; k < Zones.Num(); k++)
                LastZones.AddItem(Zones(k));
            Zones.Reset();
        }
    } else if (bZonesChanged) {
        bZonesChanged = 0;
        unk_b4 = 0;
        Unwanted.Empty();
        TArray<UStaticMesh *> All;
        CollectZoneMeshes(All, -1);
        for (INT i = 0; i < All.Num(); i++) {
            if (Loaded.FindItemIndex(All(i)) == -1)
                Wanted.AddItem(All(i));
        }
    } else if (unk_70) {
        unk_70 = 0;
        Wanted.Empty();
        Unwanted.Empty();
        TArray<UStaticMesh *> All;
        CollectZoneMeshes(All, -1);
        for (INT i = 0; i < All.Num(); i++) {
            if (Loaded.FindItemIndex(All(i)) != -1)
                Unwanted.AddItem(All(i));
        }
    }
}

// UMeshStreamer::CollectStreamed: the meshes for the stream file, and the names of those that each zone needs. The
// name is invented.
void UMeshStreamer::CollectStreamed(TArray<UStaticMesh *> &Meshes)
{
    if (GIsEditor) {
        for (INT i = 0; i < Level->Actors.Num(); i++) {
            AActor *Actor = Level->Actors(i);
            if (Actor) {
                Actor->ClearRenderData();
                Actor->bEnabledForStreaming = Actor->bIsStreamable;
            }
        }
    }
    FZoneSet AllZones = Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, -1, 0);
    Level->CollectStaticMeshes(Meshes, AllZones, AllZones, 3);
    TArray<UStaticMesh *> AlwaysLoaded;
    CollectAlwaysLoaded(AlwaysLoaded, 0);
    for (INT i = Meshes.Num() - 1; i >= 0; i--) {
        if (AlwaysLoaded.FindItemIndex(Meshes(i)) != -1)
            Meshes.Remove(i);
    }
    UModel *Model = Level->Model;
    TArray<TArray<FName> > &ZoneNames = GetMeshStreamer()->ZoneNames;
    ZoneNames.Empty();
    for (INT Zone = 0; Zone < Model->NumZones; Zone++) {
        TArray<UStaticMesh *> ZoneMeshes;
        TArray<FName> Names;
        Level->CollectZoneMeshes(ZoneMeshes, Zone, 1, 0);
        for (INT j = 0; j < ZoneMeshes.Num(); j++) {
            if (Meshes.FindItemIndex(ZoneMeshes(j)) != -1)
                Names.AddItem(ZoneMeshes(j)->GetFName());
        }
        INT Index = ZoneNames.AddZeroed();
        ZoneNames(Index) = Names;
    }
}
