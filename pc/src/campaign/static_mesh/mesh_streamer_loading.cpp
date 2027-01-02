// mesh_streamer_loading.cpp -- UMeshStreamer: brings the vertices of static meshes in and out of memory
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../engine/editor_globals.h"
#include "../engine/viewport.h"
#include "../object/object_iterator.h"
#include "../render/vertex_streams.h"
#include "mesh_stream_views.h"

// UMeshStreamer::UnloadMeshes: gives the memory of unwanted meshes back, a few at a time; whether any had some. The
// name is invented.
UBOOL UMeshStreamer::UnloadMeshes()
{
    UBOOL bFreed = 0;
    for (INT i = 0; i < Unwanted.Num() && i < MaxUnloads; i++) {
        UStaticMesh *Mesh = Unwanted(i);
        Streamed(Mesh)->ReleaseOnDevice(Viewport->RI);
        if (Streamed(Mesh)->GetStreamedData()) {
            Pack.Free(Streamed(Mesh)->GetStreamedData(), 0xfe);
            Streamed(Mesh)->SetStreamedData(0, 0);
            bFreed = 1;
        }
        Loaded.RemoveItem(Mesh);
    }
    if (MaxUnloads < Unwanted.Num())
        Unwanted.Remove(0, MaxUnloads);
    else
        Unwanted.Reset();
    return bFreed != 0;
}

// UMeshStreamer::FinishLoads: takes over what has been read; 0x10 when a mesh became ready. The name is invented.
DWORD UMeshStreamer::FinishLoads()
{
    UBOOL bFinished = 0;
    if (Loads.Num() > 0) {
        for (INT i = 0; i < Loads.Num();) {
            FMeshLoad &Load = Loads(i);
            if (Load.Read->IsDone()) {
                Load.Read->Close();
                if (Load.Flags & 1) {
                    Pack.Free(Load.Data, 0xfe);
                } else {
                    Streamed(Load.Mesh)->SetStreamedData(Load.Data, 0);
                    Streamed(Load.Mesh)->SetOnDevice(Viewport->RI);
                    Loaded.AddItem(Load.Mesh);
                    bFinished = 1;
                }
                Loads.Remove(i);
            } else {
                i++;
            }
        }
    }
    return bFinished ? 0x10 : 0;
}

// UMeshStreamer::SetPoolSize: how many kilobytes the meshes may take. The name is invented.
void UMeshStreamer::SetPoolSize(INT SizeK)
{
    PoolSizeK = SizeK;
    for (INT i = 0; i < GetMeshStreamer()->Files.Num(); i++)
        StreamFileBaseName(*GetMeshStreamer()->Files(i));
    if (!Streamers)
        GMeshStreamers = Streamers = new FStreamers;
}

// UMeshStreamer::Init: opens the stream files, makes the pool and finds out which meshes are in the files
void UMeshStreamer::Init()
{
    if (!GIsEditor && bNeedsInit) {
        bNeedsInit = 0;
        check(Level);
        if (!GDeviceCanLoad) {
            if (GetMeshStreamer()->Version >= 4) {
                TArray<FString> &Files = GetMeshStreamer()->Files;
                for (INT i = 0; i < Files.Num(); i++) {
                    FString Path = GetStreamPath(*Files(i));
                    Streamers->OpenFile(*Path);
                }
            } else {
                FString Path = GetStreamPath(0);
                Streamers->OpenFile(*Path);
            }
        }
        Pack.Init((PoolSizeK + 50) * 1024, 0x80, 1, 1);
        for (TObjectIterator<UStaticMesh> It; It; ++It) {
            UStaticMesh *Mesh = *It;
            TMap<FName, UStaticMesh *> &Meshes = GetMeshStreamer()->Meshes;
            if (Meshes.Find(Mesh->GetFName())) {
                Meshes.Set(Mesh->GetFName(), Mesh);
                Mesh->unk_1d0 = 1;
            } else {
                Mesh->unk_1d0 = 0;
            }
        }
        GetMeshStreamer()->CollectZoneMeshes();
        FZoneSet AllZones = Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, -1, 0);
        Level->CollectStaticMeshes(Unwanted, AllZones, AllZones, 3);
        GetMeshStreamer()->VirtualSlot4();
    }
}

// UMeshStreamer::StartLoads: starts to read wanted meshes as far as the pool has room. The bits of the result: 1 and
// 0x10 a mesh was started, 2 the pool is full. The name is invented.
DWORD UMeshStreamer::StartLoads()
{
    DWORD Result = 0;
    if (Wanted.Num() > 0) {
        for (INT i = 0; i < Wanted.Num() && Loads.Num() < MaxLoads; i++) {
            UStaticMesh *Mesh = Wanted(i);
            FStreamEntry *Entry = FindStreamEntry(Mesh);
            if (Entry && (DWORD)Entry->Size > 0) {
                FMeshLoad Load(Mesh);
                INT BlockSize = Pack.GetBlockSize(Entry->Size);
                Load.Data = Pack.Malloc(BlockSize, 0, 0xfa);
                if (Load.Data) {
                    Load.Read = Streamers->Read(Load.Data, Entry->Offset, Entry->Size, Entry->File);
                    Load.Size = Entry->Size;
                    Loads.AddItem(Load);
                    Wanted.RemoveItem(Load.Mesh);
                    i--;
                    Result |= 0x11;
                } else {
                    NumFailed++;
                    Result |= 2;
                }
            } else {
                Wanted.RemoveItem(Mesh);
                i--;
                if (Entry)
                    Loaded.AddItem(Mesh);
            }
        }
    }
    return Result;
}

// UMeshStreamer::MoveMeshes: closes gaps in the pool, each time with the mesh that lies nearest behind the first gap.
// The name is invented.
void UMeshStreamer::MoveMeshes()
{
    if (MaxMoves > 0 && Loads.Num() == 0 && (DWORD)Pack.NumFree > 1) {
        for (INT Move = MaxMoves; Move; Move--) {
            INT Gap = Pack.First->Value;
            UStreamedMesh *Nearest = 0;
            INT NearestDistance = 0x7fffffff;
            for (INT i = 0; i < Loaded.Num(); i++) {
                UStaticMesh *Mesh = Loaded(i);
                INT Distance = Mesh->unk_1c8 - Gap;
                if (Distance > 0 && Distance < NearestDistance) {
                    Nearest = (UStreamedMesh *)Mesh;
                    NearestDistance = Distance;
                }
            }
            if (Nearest) {
                DWORD Size = FindStreamEntry(Nearest)->Size;
                Nearest->ReleaseOnDevice(Viewport->RI);
                void *Data = Pack.Realloc(Nearest->GetStreamedData(), Size);
                Nearest->SetStreamedData(Data, 0);
                Nearest->SetOnDevice(Viewport->RI);
            }
        }
    }
}

// UMeshStreamer::Update: one step of all the work; whether there is more to do. The name is that of Engine.Streamer.
UBOOL UMeshStreamer::Update(UViewport *InViewport)
{
    if (InViewport && InViewport->RI)
        Viewport = InViewport;
    else if (!Viewport)
        return 1;
    if (bNeedsInit) {
        if (!Viewport || !Viewport->Actor)
            return 1;
        SetZone(Viewport->Actor->Region.ZoneNumber);
    }
    INT OldMaxLoads = MaxLoads;
    INT OldMaxUnloads = MaxUnloads;
    if (bLoadAtOnce) {
        MaxLoads = 10;
        MaxUnloads = 0x7fffffff;
    }
    UBOOL bAgain;
    do {
        DWORD Result = UnloadMeshes();
        Result |= FinishLoads();
        Result |= StartLoads();
        bAgain = bLoadAtOnce && (Wanted.Num() || Loads.Num()) && !NumFailed && !GDeviceCanLoad;
        if (!(Result & 1))
            MoveMeshes();
    } while (bAgain);
    if (bLoadAtOnce) {
        bLoadAtOnce = 0;
        MaxLoads = OldMaxLoads;
        MaxUnloads = OldMaxUnloads;
    }
    FStreamStats Stats;
    GetStats(Stats);
    return Stats.NumUnwanted > 0 || Stats.NumLoading > 0 || Stats.NumWanted > 0;
}

// UMeshStreamer::Restart: gives up all reading and unloads every mesh
void UMeshStreamer::Restart()
{
    Streamers->Cancel();
    for (INT i = 0; i < Loads.Num(); i++) {
        FMeshLoad &Load = Loads(i);
        if (Load.Data)
            Pack.Free(Load.Data, 0xfe);
    }
    Loads.Empty();
    Wanted.Empty();
    Unwanted.Empty();
    Loaded.Empty();
    CollectZoneMeshes(Unwanted, -1);
    INT OldMaxUnloads = MaxUnloads;
    MaxUnloads = 0x7fffffff;
    Update(0);
    MaxUnloads = OldMaxUnloads;
}
