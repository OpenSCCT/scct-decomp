// texture_stream_views.h -- the object that loads the texels of textures while the game runs, and its files
//
// The script class Engine.TextureStreamer is the object that decides what is loaded. The allocations of a second class,
// the directory of a file with texels, carry the tag "UTextureStreamer". Names without evidence are invented.
#ifndef CAMPAIGN_ENGINE_TEXTURE_STREAM_VIEWS_H
#define CAMPAIGN_ENGINE_TEXTURE_STREAM_VIEWS_H

#include "../level/level.h"
#include "../level/model.h"
#include "../materials/texture_object.h"
#include "engine.h"
#include "mem_pack.h"
#include "stream_directory.h"

class AActor;
class FRenderInterface;
class UProperty;
class UStruct;
class UViewport;

// VIEW: the virtual functions of UTexture that only the streamer calls, to be joined with UTexture. Names invented.
class UStreamedTexture : public UBitmapMaterial {
public:
    virtual DWORD GetStreamedSize();                                // 56: of the texels of a cube map
    virtual INT GetStreamedData();                                  // 57: the address of the texels, or 0
    virtual void SetStreamedData(void *Data, UBOOL Option);         // 58
    virtual void SetOnDevice(FRenderInterface *RI);                 // 59
    virtual void ReleaseOnDevice(FRenderInterface *RI);             // 60
};

// VIEW: part of UTexture, to be joined with texture_object.h. The name is invented.
class UShrunkTexture : public UTexture {
public:
    void ShrinkTo(INT Step);                                        // 0x7a320: leaves the largest sizes out
};

// The name is invented.
inline UStreamedTexture *Streamed(UTexture *Texture) { return (UStreamedTexture *)Texture; }

// VIEW: part of UEngine, to be joined with engine.h. The name is invented.
class USplitScreenEngine : public UEngine {
public:
    UBOOL IsSplitScreen() const { return bMultiplayer && !bOnline; }        // 0xccf40
    // FAKEMATCH: a call of IsSplitScreen that the compiler did not expand, for a reason not found yet
    UBOOL IsSplitScreenCall() const;                                        // 0xccf40
};

// An open stream file. The name is the tag of the array that holds them, the names of the functions are invented.
class FStreamer {
public:
    virtual ~FStreamer();
    virtual UBOOL Open(const TCHAR *Filename);              // 1
    virtual void Close();                                   // 2
    virtual void *Read(void *Dest, INT Offset, INT Size);   // 3
    virtual void VirtualSlot4();
    virtual void Cancel();                                  // 5
    virtual void Release(void *Handle);                     // 6
    virtual UBOOL IsDone(void *Handle);                     // 7
};

// Makes the streamers of the device. The names are invented.
class FStreamerFactory {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual FStreamer *NewStreamer();                       // 8
};
extern FStreamerFactory *GStreamerFactory;                  // 0x112327ec

// A new streamer of the device, or none.
inline FStreamer *NewStreamer()
{
    if (GStreamerFactory)
        return GStreamerFactory->NewStreamer();
    return 0;
}

// What is being read from a stream file. The tag of its allocation is "Stream".
struct FStreamRead {
    void      *Handle;
    FStreamer *Streamer;

    FStreamRead() : Handle(0), Streamer(0) {}
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"Stream"); }
};

// All open stream files. The name is the tag of its allocation.
struct FStreamers {
    TArray<FStreamer *> Files;

    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"FStreamers"); }

    FStreamRead *Read(void *Dest, INT Offset, INT Size, INT File);      // 0x1ad160
    UBOOL OpenFile(const TCHAR *Filename);                              // 0x1af8e0
    // Gives up all reading.
    void Cancel()
    {
        for (INT i = 0; i < Files.Num(); i++)
            Files(i)->Cancel();
    }
    // Closes all files.
    void Close()
    {
        for (INT i = 0; i < Files.Num(); i++)
            Files(i)->Close();
    }
    // Ends a read.
    void EndRead(FStreamRead *Read)
    {
        if (Read->Streamer)
            Read->Streamer->Release(Read->Handle);
        GMalloc->Free(Read);
    }
    UBOOL IsDone(FStreamRead *Read) { return Read->Streamer ? Read->Streamer->IsDone(Read->Handle) : 0; }
};

// A texture that is being read: 0x14 bytes
struct FTextureLoad {
    FStreamRead *Read;
    void        *Data;
    INT          Size;
    BYTE         Flags;                     // 0xc, 1: no longer wanted
    UTexture    *Texture;                   // 0x10

    FTextureLoad() : Read(0), Data(0), Size(0), Flags(0), Texture(0) {}
    FTextureLoad(UTexture *InTexture) : Read(0), Size(0), Flags(0), Texture(InTexture) {}
};

// How busy the streamer is.
struct FStreamStats {
    INT NumWanted;
    INT NumLoading;
    INT NumUnwanted;
    INT NumFailed;
    INT bActive;

    FStreamStats() : NumWanted(0), NumLoading(0), NumUnwanted(0), NumFailed(0), bActive(0) {}
};

// NameText: the name of an object. The name is invented.
inline const TCHAR *NameText(const UObject *Object) { return *Object->Name; }

inline UBOOL operator==(const FZoneSet &A, const FZoneSet &B)
{
    for (INT i = 0; i < 4; i++)
        if (A.Bits[i] != B.Bits[i])
            return 0;
    return 1;
}

typedef TMap<UTexture *, UProperty *> FTextureProperties;

// VIEW: Engine.TextureStreamer, 0x184 bytes, to be joined with engine/streamer.h. The class of this C++ name is the
// directory below in the other headers, hence the invented name.
class UTexStreamer : public UObject {
public:
    UTexStreamer();                                                     // 0x1b0170
    void Setup(ULevel *InLevel);                                        // 0x1acaa0
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);                    // 0x1acb40
    UBOOL IsIdle() const { return !bActive; }                           // 0x1ac960
    void GetStats(FStreamStats &Stats);                                 // 0x1ad340
    void AddVisibleZones(TArray<INT> &List);                            // 0x1ad3a0
    UBOOL IsBusy();                                                     // 0x1adb30
    void RequestZone(INT Zone, UBOOL bAlone);                           // 0x1ae610
    FString StreamFileBaseName(const TCHAR *Filename);                  // 0x1af030
    FString GetStreamPath(const TCHAR *MapName);                        // 0x1af970
    void KeepTextures(const TArray<UTexture *> &Textures);              // 0x1afca0
    void DropTextures(const TArray<UTexture *> &Textures);              // 0x1afd40
    UBOOL UnloadTextures();                                             // 0x1b0320
    DWORD FinishLoads();                                                // 0x1b03f0
    void SetPoolSize(INT SizeK);                                        // 0x1b0cb0
    void Init();                                                        // 0x1b0dc0
    DWORD StartLoads();                                                 // 0x1b10c0
    void MoveTextures();                                                // 0x1b1260
    void CollectTextures(TArray<UTexture *> &Textures, TArray<INT> &List);      // 0x1b13d0
    UBOOL IsLoading(INT Zone, const TArray<INT> *List);                 // 0x1b1510
    void CollectAlwaysLoaded(TArray<UTexture *> &Textures, TArray<FString> *Names);     // 0x1b1690
    void ActorCreated(AActor *Actor);                                   // 0x1b18f0
    void CollectStreamed(TArray<UTexture *> &Textures);                 // 0x1b1a70
    void CollectZoneTextures(TArray<UTexture *> &Textures, INT Zone);   // 0x1b1e20
    void SaveStreamFile(const TCHAR *MapName);                          // 0x1b1f80
    void SetZone(INT Zone);                                             // 0x1b2f90
    UBOOL Update(UViewport *InViewport);                                // 0x1b3420
    void Restart();                                                     // 0x1b3570

    DWORD GetLoadSize(FStreamEntry *Entry);                             // 0x1ad1e0
    // Whether textures are wanted or on their way
    UBOOL HasWantedTextures()
    {
        FStreamStats Stats;
        GetStats(Stats);
        return Stats.NumWanted > 0 || Stats.NumLoading > 0;
    }

    TArray<UTexture *>    Loaded;           // 0x28
    TArray<UTexture *>    Unwanted;         // 0x34
    TArray<UTexture *>    Wanted;           // 0x40
    TArray<FTextureLoad>  Loads;            // 0x4c
    TArray<FString>       SharedFiles;      // 0x58
    INT                   PoolSizeK;        // 0x64
    UBOOL                 bActive;          // 0x68
    UBOOL                 bZonesChanged;    // 0x6c
    UBOOL                 unk_70;
    UBOOL                 bNeedsInit;       // 0x74
    UBOOL                 bLoadAtOnce;      // 0x78
    FZoneSet              unk_7c;
    TArray<INT>           Zones;            // 0x8c
    TArray<INT>           LastZones;        // 0x98
    FZoneSet              unk_a4;
    INT                   unk_b4;
    ULevel               *Level;            // 0xb8
    UViewport            *Viewport;         // 0xbc
    INT                   MaxLoads;         // 0xc0
    INT                   MaxMoves;         // 0xc4
    INT                   MaxUnloads;       // 0xc8
    FMemPack              Pack;             // 0xcc
    INT                   NumFailed;        // 0x16c
    FStreamers           *Streamers;        // 0x170
    INT                   unk_174;
    TArray<INT>           unk_178;
};

// The directory of a file with texels: 0x64 bytes
class UTextureStreamer : public FStreamDirectory {
public:
    UTextureStreamer();                                             // 0x7b7f0
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"UTextureStreamer"); }

    INT AddTexture(UTexture *Texture);                              // 0x1afde0
    INT AddTextures(TArray<UTexture *> &List);                      // 0x1afe10
    void CollectZoneTextures();                                     // 0x1b0850

    TMap<FName, UTexture *>      Textures;          // 0x38
    TArray<TArray<FName> >       ZoneNames;         // 0x4c
    TArray<TArray<UTexture *> >  ZoneTextures;      // 0x58
};

// The directory of the stream file of another map, and the name of that map: 0x70 bytes. The name is invented.
struct FSharedDirectory : public UTextureStreamer {
    FString MapName;                                // 0x64
};

// The cube maps that a texture is a face of
typedef TMap<UTexture *, UCubemap *> FCubemapFaces;

extern UTextureStreamer *GTextureStreamer;                          // 0x111fa7f4
extern FStreamers *GTextureStreamers;                               // 0x111fa7f0
extern UBOOL GSmallSplitScreenTextures;                             // 0x111b2108, name invented
extern UBOOL GKeepZoneTextures;                                     // 0x111b210c, name invented

// The directory is made when it is first asked for.
inline UTextureStreamer *GetTextureStreamer()
{
    if (!GTextureStreamer)
        GTextureStreamer = new UTextureStreamer;
    return GTextureStreamer;
}
UTextureStreamer *GetTextureStreamerCall();                         // 0x7c450, the same as a function; name invented

// What the stream files hold for a texture.
FStreamEntry *FindStreamEntry(UTexture *Texture);                   // 0x7c490

// Adds the textures that the properties of a structure name.
void CollectPropertyTextures(UStruct *Struct, BYTE *Data, TArray<UTexture *> &Textures,
                             FTextureProperties *Properties);       // 0x1b0550

#endif // CAMPAIGN_ENGINE_TEXTURE_STREAM_VIEWS_H
