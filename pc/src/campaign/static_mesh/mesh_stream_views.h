// mesh_stream_views.h -- the object that loads the vertices of static meshes while the game runs, and its files
//
// The script class Engine.SMStreamer is the object that decides what is loaded. The allocations of a second class, the
// directory of a file with vertices, carry the tag "USMStreamer". Names without evidence are invented.
#ifndef CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H
#define CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H

#include "../core/containers.h"
#include "../engine/mem_pack.h"
#include "../engine/stream_directory.h"
#include "../object/object.h"
#include "../level/level.h"
#include "../mesh/static_mesh.h"

class AActor;
class FRenderInterface;
class UProperty;
class UStruct;
class UViewport;

// VIEW: the methods of UStaticMesh that only the streamer calls, to be joined with mesh/static_mesh.h. Names invented.
class UStreamedMesh : public UStaticMesh {
public:
    void SetStreamedData(void *Data, UBOOL Option);         // 0xb5bc0
    void *GetStreamedData() const { return (void *)unk_1c8; }
    void SetOnDevice(FRenderInterface *RI);                 // 0xb5c50
    void ReleaseOnDevice(FRenderInterface *RI);             // 0xb5c60
};

// Adds the static meshes that the properties of a structure name; 0x1c8070. The names are invented.
typedef TMap<UStaticMesh *, UProperty *> FMeshProperties;
void CollectPropertyMeshes(UStruct *Struct, BYTE *Data, TArray<UStaticMesh *> &Meshes, FMeshProperties *Properties);

inline UBOOL operator!=(const FZoneSet &A, const FZoneSet &B)
{
    for (INT i = 0; i < 4; i++)
        if (A.Bits[i] != B.Bits[i])
            return 1;
    return 0;
}

// An open stream file. The name is the tag of the array that holds them, the names of the functions are invented.
class FStreamer {
public:
    virtual ~FStreamer();
    virtual UBOOL Open(const TCHAR *Filename);              // 1
    virtual void VirtualSlot2();
    virtual void *Read(void *Dest, INT Offset, INT Size);   // 3
    virtual void VirtualSlot4();
    virtual void Cancel();                                  // 5
    virtual void Release(void *Handle);                     // 6
    virtual UBOOL IsDone(void *Handle);                     // 7
};

// What is being read from a stream file. The tag of its allocation is "Stream".
struct FStreamRead {
    void      *Handle;
    FStreamer *Streamer;

    FStreamRead() : Handle(0), Streamer(0) {}
    void Close()
    {
        if (Streamer)
            Streamer->Release(Handle);
        GMalloc->Free(this);
    }
    UBOOL IsDone() { return Streamer && Streamer->IsDone(Handle); }
};

// All open stream files. The name is the tag of its allocation.
struct FStreamers {
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"FStreamers"); }

    TArray<FStreamer *> Files;

    FStreamRead *Read(void *Dest, INT Offset, INT Size, INT File);      // 0x1ad160
    UBOOL OpenFile(const TCHAR *Filename);                              // 0x1af8e0
    void Empty();                                                       // 0x1ad130
    // Gives up all reading. The name is invented.
    void Cancel()
    {
        for (INT i = 0; i < Files.Num(); i++)
            Files(i)->Cancel();
    }
};

// What the directory says about a mesh
FStreamEntry *FindStreamEntry(UStaticMesh *Mesh);       // 0xc4bc0, name invented

// NameText: the name of an object. The name is invented.
inline const TCHAR *NameText(const UObject *Object) { return *Object->Name; }

// The name is invented.
inline UStreamedMesh *Streamed(UStaticMesh *Mesh) { return (UStreamedMesh *)Mesh; }

// A mesh that is being read: 0x14 bytes
struct FMeshLoad {
    FStreamRead *Read;
    void        *Data;
    INT          Size;
    BYTE         Flags;                     // 0xc, 1: no longer wanted
    UStaticMesh *Mesh;                      // 0x10

    FMeshLoad() {}
    FMeshLoad(UStaticMesh *InMesh) : Read(0), Size(0), Flags(0), Mesh(InMesh) {}
};

// How busy the streamer is. The names are invented.
struct FStreamStats {
    INT NumWanted;
    INT NumLoading;
    INT NumUnwanted;
    INT NumFailed;
    INT bActive;

    FStreamStats() : NumWanted(0), NumLoading(0), NumUnwanted(0), NumFailed(0), bActive(0) {}
};

// VIEW: Engine.SMStreamer, to be joined with engine/streamer.h
class UMeshStreamer : public UObject {
public:
    UMeshStreamer();                                        // 0x1c79c0
    void Setup(void *Option);                               // 0x1c5f70
    FString GetStreamFile(const TCHAR *MapName);            // 0x1c7240
    FString GetStreamPath(const TCHAR *MapName);            // 0x1c7480
    void RequestZone(INT Zone, UBOOL bAlone);               // 0x1c6b00
    void KeepMeshes(const TArray<UStaticMesh *> &Meshes);   // 0x1c7ae0
    void DropMeshes(const TArray<UStaticMesh *> &Meshes);   // 0x1c7b80
    UBOOL UnloadMeshes();                                   // 0x1c7c20
    DWORD FinishLoads();                                    // 0x1c7cd0
    void SetPoolSize(INT SizeK);                            // 0x1c8450
    void Init();                                            // 0x1c8560
    DWORD StartLoads();                                     // 0x1c87c0
    void MoveMeshes();                                      // 0x1c8920
    void CollectMeshes(TArray<UStaticMesh *> &Meshes, TArray<INT> &Zones);      // 0x1c8a10
    UBOOL IsLoading(INT Zone, const TArray<INT> *Zones);    // 0x1c8b50
    void ActorCreated(AActor *Actor);                       // 0x1c8d70
    void CollectZoneMeshes(TArray<UStaticMesh *> &Meshes, INT Zone);            // 0x1c8ef0
    void CollectAlwaysLoaded(TArray<UStaticMesh *> &Meshes, TArray<FString> *Names);    // 0x1c8fe0
    void SetZone(INT Zone);                                 // 0x1c9130
    UBOOL Update(UViewport *InViewport);                    // 0x1c95c0
    void Restart();                                         // 0x1c9710
    void CollectStreamed(TArray<UStaticMesh *> &Meshes);    // 0x1c9820
    void SaveStreamFile(const TCHAR *MapName);              // 0x1c9bc0
    void GetStats(FStreamStats &Stats);                     // 0x1c62d0
    void AddVisibleZones(TArray<INT> &Zones);               // 0x1c6330

    // Whether meshes are wanted or on their way
    UBOOL HasWantedMeshes()
    {
        FStreamStats Stats;
        GetStats(Stats);
        return Stats.NumWanted > 0 || Stats.NumLoading > 0;
    }

    TArray<UStaticMesh *> Loaded;           // 0x28
    TArray<UStaticMesh *> Unwanted;         // 0x34
    TArray<UStaticMesh *> Wanted;           // 0x40
    TArray<FMeshLoad>     Loads;            // 0x4c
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
};

// VIEW: the directory of a stream file, 0x64 bytes, to be joined with engine/resource_streamers.h
class USMStreamer : public FStreamDirectory {
public:
    USMStreamer();                                      // 0xc4600
    ~USMStreamer();                                     // 0xc4c50
    USMStreamer &operator=(const USMStreamer &Other);   // 0x1c83a0
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"USMStreamer"); }

    FStreamEntry *Find(const TCHAR *Name);              // 0x1ac240, of FStreamDirectory
    INT AddMesh(UStaticMesh *Mesh);                     // 0x1c77d0
    INT AddMeshes(TArray<UStaticMesh *> &List);         // 0x1c7800
    void CollectZoneMeshes();                           // 0x1c7e30

    TMap<FName, UStaticMesh *>       Meshes;            // 0x38
    TArray<TArray<FName> >           ZoneNames;         // 0x4c
    TArray<TArray<UStaticMesh *> >   ZoneMeshes;        // 0x58
};

extern USMStreamer *GMeshStreamer;                      // 0x1120a9bc
extern FStreamers *GMeshStreamers;                      // 0x1120a9b8
extern UBOOL GKeepZoneMeshes;                           // 0x111c21f0

// The directory is made when it is first asked for.
inline USMStreamer *GetMeshStreamer()
{
    if (!GMeshStreamer)
        GMeshStreamer = new USMStreamer;
    return GMeshStreamer;
}

// The name of a stream file without folder and without "_sm.bin".
FString StreamFileBaseName(const TCHAR *Filename);          // 0x1c6e10

// The name of a file without folder and extension, at most MaxLen characters. The name is invented.
void appGetBaseFilename(const TCHAR *Filename, TCHAR *Dest, INT MaxLen);    // 0x3d3070

#endif // CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H
