// texture_streamer_loading.cpp -- UTexStreamer: brings the texels of textures in and out of memory
#include "texture_stream_views.h"
#include "editor_globals.h"
#include "viewport.h"
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/platform_windows.h"
#include "../object/object_iterator.h"
#include "../render/vertex_streams.h"

// AddItem of the lists of textures and of loads (0x78600, 0x1af350): retail calls them here. The compiler sees their
// bodies, so it knows that they keep no address of the item.
template<> __declspec(noinline) INT TArray<UTexture *>::AddItem(UTexture *const &Item)
{
    INT Index = Add(1);
    (*this)(Index) = Item;
    return Index;
}
template<> __declspec(noinline) INT TArray<FTextureLoad>::AddItem(const FTextureLoad &Item)
{
    INT Index = Add(1);
    (*this)(Index) = Item;
    return Index;
}

// UTexStreamer::UnloadTextures: gives the memory of unwanted textures back, a few at a time; whether any had some. The
// name is invented.
UBOOL UTexStreamer::UnloadTextures()
{
    UBOOL bFreed = 0;
    for (INT i = 0; i < Unwanted.Num() && i < MaxUnloads; i++) {
        UTexture *Texture = Unwanted(i);
        Streamed(Texture)->ReleaseOnDevice(Viewport->RI);
        if (Streamed(Texture)->GetStreamedData()) {
            Pack.Free((void *)Streamed(Texture)->GetStreamedData());
            Streamed(Texture)->SetStreamedData(0, 0);
            bFreed = 1;
        }
        Loaded.RemoveItem(Texture);
    }
    if (MaxUnloads < Unwanted.Num())
        Unwanted.Remove(0, MaxUnloads);
    else
        Unwanted.Reset();
    return bFreed != 0;
}

// UTexStreamer::FinishLoads: takes over what has been read; 0x10 when a texture became ready. The name is invented.
DWORD UTexStreamer::FinishLoads()
{
    UBOOL bFinished = 0;
    if (Loads.Num() > 0) for (INT i = 0; i < Loads.Num();) {
        FTextureLoad &Load = Loads(i);
        if (Streamers->IsDone(Load.Read)) {
            Streamers->EndRead(Load.Read);
            if (Load.Flags & 1) {
                Pack.Free(Load.Data);
            } else {
                Streamed(Load.Texture)->SetStreamedData(Load.Data, 0);
                Streamed(Load.Texture)->SetOnDevice(Viewport->RI);
                Loaded.AddItem(Load.Texture);
                bFinished = 1;
            }
            Loads.Remove(i);
        } else {
            i++;
        }
    }
    return bFinished ? 0x10 : 0;
}

// UTexStreamer::SetPoolSize: how many kilobytes the textures may take. The name is invented.
void UTexStreamer::SetPoolSize(INT SizeK)
{
    PoolSizeK = SizeK;
    for (INT i = 0; i < GetTextureStreamer()->Files.Num(); i++)
        StreamFileBaseName(*GetTextureStreamer()->Files(i));
    if (!Streamers)
        GTextureStreamers = Streamers = new FStreamers;
}

// UTexStreamer::GetLoadSize: how many bytes are read for a texture; a split screen has smaller ones. The name is
// invented.
DWORD UTexStreamer::GetLoadSize(FStreamEntry *Entry)
{
    if (GSmallSplitScreenTextures && Level && Level->Engine && ((USplitScreenEngine *)Level->Engine)->IsSplitScreen())
        return Entry->unk_34;
    return Entry->Size;
}

// UTexStreamer::StartLoads: starts to read wanted textures as far as the pool has room. The bits of the result: 1 and
// 0x10 a texture was started, 2 the pool is full. The name is invented.
DWORD UTexStreamer::StartLoads()
{
    DWORD Result = 0;
    if (Wanted.Num() > 0) {
        for (INT i = 0; i < Wanted.Num() && Loads.Num() < MaxLoads; i++) {
            UTexture *Texture = Wanted(i);
            
            FStreamEntry *Entry = FindStreamEntry(Texture);
            DWORD Size = GetLoadSize(Entry);
            if (Size > 0) {
                FTextureLoad Load(Texture);
                INT BlockSize = Pack.GetBlockSize(Size);
                Load.Data = Pack.Malloc(BlockSize, 0, 0xfa);
                if (Load.Data) {
                    INT Offset = GSmallSplitScreenTextures && ((USplitScreenEngine *)Level->Engine)->IsSplitScreenCall()
                               ? Entry->unk_2c : Entry->Offset;
                    Load.Read = Streamers->Read(Load.Data, Offset, Size, Entry->File);
                    Load.Size = Size;
                    Loads.AddItem(Load);
                    Wanted.RemoveItem(Load.Texture);
                    i--;
                    Result |= 0x11;
                } else {
                    NumFailed++;
                    Result |= 2;
                }
            } else {
                Wanted.RemoveItem(Texture);
                i--;
                Loaded.AddItem(Texture);
            }
        }
    }
    return Result;
}

// UTexStreamer::MoveTextures: closes gaps in the pool, each time with the texture that lies nearest behind the first
// gap. The name is invented.
void UTexStreamer::MoveTextures()
{
    if (MaxMoves > 0 && Loads.Num() == 0 && Pack.NumFree > 1 && !unk_178.Num()) {
        for (INT Move = MaxMoves; Move; Move--) {
            INT Gap = Pack.First->Value;
            UStreamedTexture *Nearest = 0;
            INT NearestDistance = 0x7fffffff;
            for (INT i = 0; i < Loaded.Num(); i++) {
                UStreamedTexture *Texture = Streamed(Loaded(i));
                INT Distance = Texture->GetStreamedData() - Gap;
                if (Distance > 0 && Distance < NearestDistance) {
                    Nearest = Texture;
                    NearestDistance = Distance;
                }
            }
            if (Nearest) {
                DWORD Size = Nearest->IsA(UCubemap::StaticClass()) ? GetLoadSize(FindStreamEntry((UTexture *)Nearest))
                                                                   : Nearest->GetStreamedSize();
                Nearest->ReleaseOnDevice(Viewport->RI);
                void *Data = Pack.Realloc((void *)Nearest->GetStreamedData(), Size);
                Nearest->SetStreamedData(Data, 0);
                Nearest->SetOnDevice(Viewport->RI);
            }
        }
    }
}

// UTexStreamer::Update: one step of all the work; whether there is more to do. The name is that of Engine.Streamer.
UBOOL UTexStreamer::Update(UViewport *InViewport)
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
        DWORD Result = UnloadTextures();
        Result |= FinishLoads();
        Result |= StartLoads();
        bAgain = bLoadAtOnce && (Wanted.Num() || Loads.Num()) && !NumFailed && !GDeviceCanLoad;
        if (!(Result & 1))
            MoveTextures();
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

// UTexStreamer::Restart: gives up all reading and unloads every texture
void UTexStreamer::Restart()
{
    Streamers->Cancel();
    for (INT i = 0; i < Loads.Num(); i++) {
        FTextureLoad &Load = Loads(i);
        if (Load.Data)
            Pack.Free(Load.Data);
    }
    Loads.Empty();
    Wanted.Empty();
    Unwanted.Empty();
    Loaded.Empty();
    CollectZoneTextures(Unwanted, -1);
    INT OldMaxUnloads = MaxUnloads;
    MaxUnloads = 0x7fffffff;
    Update(0);
    MaxUnloads = OldMaxUnloads;
}
