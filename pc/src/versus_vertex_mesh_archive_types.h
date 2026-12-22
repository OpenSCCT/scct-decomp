// versus_vertex_mesh_archive_types.h -- the parts of a vertex mesh that its archive visits
#ifndef VERSUS_VERTEX_MESH_ARCHIVE_TYPES_H
#define VERSUS_VERTEX_MESH_ARCHIVE_TYPES_H

#include "versus_build.h"
#include "unreal_name.h"
#include "unreal_math.h"
#include "versus_static_mesh_arrays.h"
#include "versus_archive.h"

inline FArchive &operator<<(FArchive &Ar, _WORD &Value) { Ar.Serialize(&Value, sizeof(Value)); return Ar; }
inline FArchive &operator<<(FArchive &Ar, DWORD &Value) { Ar.Serialize(&Value, sizeof(Value)); return Ar; }

struct FBox { FVector Min, Max; };
struct FSphere { FVector Center; FLOAT Radius; };
FArchive &operator<<(FArchive &Ar, FBox &Bound);            // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);        // 0x86060

struct FMeshVert {                      // a vertex packed into four bytes
    FMeshVert() {}
    DWORD Packed;
};
struct FStreamVertex {
    FStreamVertex() {}
    FVector Position;
    FVector Normal;
    FLOAT U, V;
};
struct FMeshAnimNotify {
    FMeshAnimNotify() : Time(0.f), Function(NAME_None), NotifyObject(0) {}
    ~FMeshAnimNotify() {}
    FLOAT Time;
    FName Function;
    UObject *NotifyObject;
};
struct FMeshAnimSeq {
    FMeshAnimSeq();
    ~FMeshAnimSeq();
    FName Name;
    TArray<FName> Groups;
    INT StartFrame;
    INT NumFrames;
    FLOAT Rate;
    TArray<FMeshAnimNotify> Notifys;
    DWORD unk_28;
};

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);       // 0x99710
FArchive &operator<<(FArchive &Ar, FMeshAnimSeq &Seq);
FArchive &operator<<(FArchive &Ar, FStreamVertex &Vertex);

#pragma pack(push, 4)
class FMeshVertexStream {
public:
    FMeshVertexStream();
    virtual void VirtualSlot0();
    friend FArchive &operator<<(FArchive &Ar, FMeshVertexStream &Stream)
    {
        return Ar << Stream.Vertices << Stream.Revision;
    }

    INT unk_4;
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_20, unk_24, unk_28;
};
class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();
    friend FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
    {
        return Ar << Buffer.Indices << Buffer.Revision;
    }

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};
struct FSmoothSection {
    FSmoothSection();
    _WORD Fields[9];
    FMeshVertexStream VertexStream;
    FRawIndexBuffer IndexBuffer;
};
FArchive &operator<<(FArchive &Ar, FSmoothSection &Section);                // 0x869e0

// A list of sections with the indices they share. Name invented.
struct FSectionList {
    INT unk_0;
    FRawIndexBuffer IndexBuffer;
    TArray<FSmoothSection> Sections;
};
inline FArchive &operator<<(FArchive &Ar, FSectionList &List)
{
    return Ar << List.unk_0 << List.IndexBuffer << List.Sections;
}

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &, void **);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *, void *, void *);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);                   // slot 10

    BYTE unk_04[0x28 - 4];
};
class ULodMesh : public UObject {
public:
    virtual void Serialize(FArchive &Ar);                   // 0xaf0d0

    BYTE unk_28[0xf4 - 0x28];
};
class UVertMesh : public ULodMesh {
public:
    virtual void Serialize(FArchive &Ar);

    TArray<FMeshVert> Verts;            // +0xf4
    TArray<FMeshVert> Normals;          // +0x100
    TArray<INT> unk_10c;
    TArray<FMeshAnimSeq> AnimSeqs;      // +0x118
    TArray<FBox> BoundingBoxes;         // +0x124
    TArray<FSphere> BoundingSpheres;    // +0x130
    INT FrameVerts;                     // +0x13c
    INT AnimFrames;                     // +0x140
    FMeshVertexStream VertexStream;     // +0x144
    FSectionList unk_170[4];
};
#pragma pack(pop)

typedef char UVertMesh_size[sizeof(UVertMesh) == 0x220 ? 1 : -1];

#endif
