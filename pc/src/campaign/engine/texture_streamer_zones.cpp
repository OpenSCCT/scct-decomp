// texture_streamer_zones.cpp -- UTexStreamer: which textures the zones around the player need
#include "../actor/actor.h"
#include "editor_globals.h"
#include "../actor/level_infos.h"
#include "../object/class.h"
#include "texture_stream_views.h"

// Called before the textures of a level are collected (0xb52b0). The name is invented.
void PrepareActors(ULevel *Level, INT Mode);

// UTexStreamer::AddVisibleZones: notes which zones are seen from a list of zones. The zones whose textures are always
// loaded are found once. The name is invented.
void UTexStreamer::AddVisibleZones(TArray<INT> &List)
{
    unk_7c = FZoneSet();
    for (INT i = 0; i < List.Num(); i++)
        unk_7c |= Level->Model->Zones[List(i)].Visibility;
    if (!unk_b4) {
        unk_a4 = FZoneSet();
        for (INT i = 1; i < Level->Model->NumZones; i++) {
            AZoneInfo *Info = (AZoneInfo *)Level->Model->Zones[i].ZoneActor;
            if (Info && Info->alwaysLoaded)
                unk_a4.Set(i);
        }
        unk_b4 = 1;
    }
    unk_7c |= unk_a4;
}

// Their own functions in the binary (0x78600, 0x78660, 0x132510)
template<> INT TArray<UTexture *>::AddItem(UTexture *const &Item);
template<> INT TArray<UTexture *>::AddUniqueItem(UTexture *const &Item);
template<> INT TArray<UTexture *>::RemoveItem(UTexture *const &Item);

// UTexStreamer::RequestZone: notes a zone that is needed from now on, alone or beside others. The name is invented.
void UTexStreamer::RequestZone(INT Zone, UBOOL bAlone)
{
    if (bAlone)
        Zones.ArrayNum = 0;
    Zones.AddUniqueItem(Zone);
}

// UTexStreamer::KeepTextures: makes sure that textures stay in memory or get there. The name is invented.
void UTexStreamer::KeepTextures(const TArray<UTexture *> &Textures)
{
    for (INT i = 0; i < Textures.Num(); i++) {
        if (Loaded.FindItemIndex(Textures(i)) == -1) {
            INT j;
            for (j = 0; j < Loads.Num(); j++) {
                FTextureLoad &Load = Loads(j);
                if (Load.Texture == Textures(i)) {
                    Load.Flags &= ~1;
                    break;
                }
            }
            if (j >= Loads.Num())
                Wanted.AddUniqueItem(Textures(i));
        }
        if (!bLoadAtOnce)
            Unwanted.RemoveItem(Textures(i));
    }
}

// UTexStreamer::DropTextures: lets textures go that nobody needs any more. The name is invented.
void UTexStreamer::DropTextures(const TArray<UTexture *> &Textures)
{
    for (INT i = 0; i < Textures.Num(); i++) {
        if (Loaded.FindItemIndex(Textures(i)) != -1) {
            Unwanted.AddUniqueItem(Textures(i));
        } else {
            INT j;
            for (j = 0; j < Loads.Num(); j++) {
                FTextureLoad &Load = Loads(j);
                if (Load.Texture == Textures(i)) {
                    Load.Flags &= ~1;
                    break;
                }
            }
            if (j >= Loads.Num())
                Wanted.RemoveItem(Textures(i));
        }
    }
}

// UTexStreamer::CollectTextures: all textures that a list of zones needs. The name is invented.
void UTexStreamer::CollectTextures(TArray<UTexture *> &Textures, TArray<INT> &Zones)
{
    if (GKeepZoneTextures) {
        for (INT i = 0; i < Zones.Num(); i++) {
            INT Zone = Zones(i);
            TArray<UTexture *> &ZoneTextures = GetTextureStreamer()->ZoneTextures(Zone);
            if (Textures.Num()) {
                for (INT j = 0; j < ZoneTextures.Num(); j++)
                    Textures.AddUniqueItem(ZoneTextures(j));
            } else {
                Textures.Empty(ZoneTextures.Num());
                Textures += ZoneTextures;
            }
        }
    }
    INT Mode = GKeepZoneTextures ? 2 : 3;
    Level->CollectTextures(Textures, Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, 0, &Zones),
                               Level->CollectZones(ZONES_Own, 0, &Zones), Mode);
}

// UTexStreamer::IsLoading: whether textures of a zone, or of a list of zones, are still missing. The name is invented.
UBOOL UTexStreamer::IsLoading(INT Zone, const TArray<INT> *List)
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
            TArray<UTexture *> Textures;
            TArray<INT> Needed;
            if (!List)
                Needed.AddItem(Zone);
            else
                Needed = *List;
            CollectTextures(Textures, Needed);
            for (INT i = 0; i < Textures.Num(); i++) {
                if (Wanted.FindItemIndex(Textures(i)) != -1) {
                    bMissing = 1;
                    break;
                }
                INT j;
                for (j = 0; j < Loads.Num(); j++) {
                    if (!(Loads(j).Flags & 1) && Loads(j).Texture == Textures(i)) {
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

// AddActorTextures: adds the textures that the properties of an actor name and those it shows. The name is invented.
static void AddActorTextures(AActor *Actor, TArray<UTexture *> &Textures)
{
    if (Actor) {
        TArray<UTexture *> Found;
        CollectPropertyTextures(Actor->GetClass(), (BYTE *)Actor, Found, 0);
        Actor->CollectTextures(Found, 0);
        for (INT i = 0; i < Found.Num(); i++) {
            UTexture *Texture = Found(i);
            Textures.AddUniqueItem(Texture);
        }
    }
}

// UTexStreamer::ActorCreated: loads what an actor needs that has come into the level or has changed its zone. When
// no present zone shows it, its textures may go. The name is invented.
void UTexStreamer::ActorCreated(AActor *Actor)
{
    if (bActive && !bNeedsInit) {
        TArray<UTexture *> Textures;
        if (Actor->CollectTextures(Textures, (const FZoneBits *)&unk_7c)) {
            KeepTextures(Textures);
        } else if (Actor->CollectTextures(Textures, 0) && Textures.Num()) {
            TArray<UTexture *> Needed;
            CollectTextures(Needed, LastZones);
            for (INT i = Textures.Num() - 1; i >= 0; i--) {
                if (Needed.FindItemIndex(Textures(i)) != -1)
                    Textures.Remove(i);
            }
            DropTextures(Textures);
        }
    }
}

// UTexStreamer::CollectZoneTextures: all textures that one zone needs, or with -1 all zones. The name is invented.
void UTexStreamer::CollectZoneTextures(TArray<UTexture *> &Textures, INT Zone)
{
    TArray<INT> List;
    if (Zone == -1) {
        for (INT i = 0; i < Level->Model->NumZones; i++)
            List.AddItem(i);
    } else {
        List.AddItem(Zone);
    }
    CollectTextures(Textures, List);
}

// UTexStreamer::CollectAlwaysLoaded: the textures of actors that no stream file serves, and their names. The name is
// invented.
void UTexStreamer::CollectAlwaysLoaded(TArray<UTexture *> &Textures, TArray<FString> *Names)
{
    for (INT i = 0; i < Level->Actors.Num(); i++) {
        AActor *Actor = Level->Actors(i);
        if (Actor && !Actor->bIsStreamable)
            AddActorTextures(Actor, Textures);
    }
    if (Names) {
        Names->Empty();
        Names->AddZeroed(Textures.Num());
        for (INT j = 0; j < Textures.Num(); j++)
            (*Names)(j) = NameText(Textures(j));
    }
}

// UTexStreamer::SetZone: sorts all textures anew for the zone of the player, or with -1 for the zones asked for.
void UTexStreamer::SetZone(INT Zone)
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
            if (bZonesChanged || !(OldSet == NewSet)) {
                bZonesChanged = 0;
                TArray<UTexture *> Needed;
                AddVisibleZones(Zones);
                CollectTextures(Needed, Zones);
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
                    if (Needed.FindItemIndex(Loads(i).Texture) == -1)
                        Loads(i).Flags |= 1;
                }
                KeepTextures(Needed);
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
        TArray<UTexture *> All;
        CollectZoneTextures(All, -1);
        for (INT i = 0; i < All.Num(); i++) {
            if (Loaded.FindItemIndex(All(i)) == -1)
                Wanted.AddItem(All(i));
        }
    } else if (unk_70) {
        unk_70 = 0;
        Wanted.Empty();
        Unwanted.Empty();
        TArray<UTexture *> All;
        CollectZoneTextures(All, -1);
        for (INT i = 0; i < All.Num(); i++) {
            if (Loaded.FindItemIndex(All(i)) != -1)
                Unwanted.AddItem(All(i));
        }
    }
}

// UTexStreamer::CollectStreamed: the textures for the stream file, and the names of those that each zone needs. The
// name is invented.
void UTexStreamer::CollectStreamed(TArray<UTexture *> &Textures)
{
    if (GIsEditor) {
        for (INT i = 0; i < Level->Actors.Num(); i++) {
            AActor *Actor = Level->Actors(i);
            if (Actor) {
                Actor->ClearRenderData();
                Actor->bEnabledForStreaming = Actor->bIsStreamable;
            }
        }
        PrepareActors(Level, 0);
    }
    FZoneSet AllZones = Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, -1, 0);
    Level->CollectTextures(Textures, AllZones, AllZones, 3);
    TArray<UTexture *> AlwaysLoaded;
    CollectAlwaysLoaded(AlwaysLoaded, 0);
    for (INT i = Textures.Num() - 1; i >= 0; i--) {
        if (AlwaysLoaded.FindItemIndex(Textures(i)) != -1)
            Textures.Remove(i);
    }
    TArray<TArray<FName> > &ZoneNames = GetTextureStreamer()->ZoneNames;
    ZoneNames.Empty();
    UModel *Model = Level->Model;
    for (INT Zone = 0; Zone < Model->NumZones; Zone++) {
        TArray<UTexture *> ZoneTextures;
        TArray<FName> Names;
        Level->CollectZoneTextures(ZoneTextures, Zone, 1, 0);
        for (INT j = 0; j < ZoneTextures.Num(); j++) {
            if (Textures.FindItemIndex(ZoneTextures(j)) != -1)
                Names.AddItem(ZoneTextures(j)->GetFName());
        }
        INT Index = ZoneNames.AddZeroed();
        ZoneNames(Index) = Names;
    }
}
