// archive_types.h -- what a static mesh keeps in its package
//
// Script members carry their script names. The other names describe what the archive code does
// with the data; members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_STATIC_MESH_ARCHIVE_TYPES_H
#define VERSUS_STATIC_MESH_ARCHIVE_TYPES_H

#include "../build.h"
#include "../core/archive_bytes.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../core/unknown.h"
#include "../core/core_globals.h"
#include "../object/cache_ids.h"
#include "../classes/object_globals.h"
#include "../math/core_math.h"
#include "triangle.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_empty_all.h"
#include "../core/lazy_array.h"
#include "../level/primitive.h"
#include "static_mesh_records.h"

void appMemcpy(void *Dest, const void *Src, INT Count);         // 0x40a0

extern const TCHAR ArrayConstructorTag[];                       // L"Farray::protectedcstor"

template<class T> inline TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    FArray::Empty(sizeof(T), Other.ArrayNum);
    FArray::Add(Other.ArrayNum, sizeof(T));
    appMemcpy(Data, Other.Data, Other.ArrayNum * sizeof(T));
    return *this;
}

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

template <class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

extern const TCHAR SimpleArrayTag[];                            // L"FSArray"
extern const TCHAR SimpleArrayAddTag[];                         // L"FSArray::Add"

// Data and a count, without spare room.
class FSArray {
public:
    void *Data;
    INT ArrayNum;

    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        ArrayNum += Count;
        if (Data == 0)
            Data = ArrayNum * ElementSize > 0
                ? GMalloc->Malloc(ArrayNum * ElementSize, SimpleArrayAddTag) : 0;
        else
            Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, SimpleArrayTag);
        return Index;
    }
    void Realloc(INT ElementSize);                              // 0x11a70
};

template <class T> class TSArray : public FSArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count);
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
};

FArchive &operator<<(FArchive &Ar, FBox &Box);                  // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);            // 0x86060
FArchive &operator<<(FArchive &Ar, FCoords &Coords);            // 0xc2d50

class AActor;
class UMaterial;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// The next cache identifier; each cached resource takes one.

inline unsigned __int64 MakeCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

class FStaticMeshVertexStream {
public:
    FStaticMeshVertexStream();                                  // 0xcda60
    virtual void VirtualSlot0();

    TArray<FStaticMeshVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
};

class FStaticMeshColorStream {
public:
    virtual void VirtualSlot0();

    TArray<FColor> Colors;
    unsigned __int64 CacheId;
    INT Revision;
};

class FStaticMeshUVStream {
public:
    FStaticMeshUVStream();                                      // 0xcd6a0
    ~FStaticMeshUVStream();                                     // 0xcd430
    virtual void VirtualSlot0();

    TArray<FStaticMeshUV> UVs;
    INT unk_10;
    unsigned __int64 CacheId;
    INT Revision;
};

// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    FRawIndexBuffer()                                           // 0x1126e0
    {
        CacheId = MakeCacheId(0xe2);
        Revision = 0;
    }
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

struct FStaticMeshLightInfo {
    AActor *LightActor;
    TArray<BYTE> VisibilityBits;
    UBOOL Applied;

    FStaticMeshLightInfo();                                     // 0xcd0e0
    ~FStaticMeshLightInfo();                                    // 0xa4770
};

// The boxes of collision nodes read from old packages, until they are packed into the nodes.
extern TArray<FBox> GLegacyNodeBoxes;                           // 0x10cbfd4c

class UStaticMesh : public UPrimitive {
public:
    virtual void Serialize(FArchive &Ar);

    TArray<FStaticMeshSection> Sections;                        // 0x50
    FStaticMeshVertexStream VertexStream;                       // 0x5c
    FStaticMeshColorStream ColorStream;                         // 0x78
    FStaticMeshColorStream AlphaStream;                         // 0x94
    TArray<FStaticMeshUVStream> UVStreams;                      // 0xb0
    INT unk_bc;
    FRawIndexBuffer IndexBuffer;                                // 0xc0
    TArray<FStaticMeshMaterial> Materials;                      // 0xdc
    TSArray<FPlane> CollisionPlanes;                            // 0xe8
    TSArray<FStaticMeshCollisionTriangle> CollisionTriangles;   // 0xf0
    TArray<FStaticMeshCollisionNode> CollisionNodes;            // 0xf8
    INT unk_104;
    FStaticMeshVertexStream SimpleVertexStream;                 // 0x108
    TSArray<FPlane> SimpleCollisionPlanes;                      // 0x124
    TSArray<FStaticMeshCollisionTriangle> SimpleCollisionTriangles; // 0x12c
    TArray<FStaticMeshCollisionNode> SimpleCollisionNodes;      // 0x134
    UBOOL UseSimpleLineCollision;                               // 0x140
    UBOOL UseSimpleBoxCollision;                                // 0x144
    UBOOL UseVertexColor;                                       // 0x148
    TLazyArray<FStaticMeshTriangle> RawTriangles;               // 0x14c
    TLazyArray<FStaticMeshTriangle> SimpleRawTriangles;         // 0x164
    INT InternalVersion;                                        // 0x17c
    UObject *LegacyVertexBuffer;                                // 0x180
    UObject *LegacyIndexBuffer;                                 // 0x184
    UObject *unk_188;
};

#pragma pack(pop)

typedef char UStaticMesh_size[sizeof(UStaticMesh) == 0x18c ? 1 : -1];

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);
template <class T> FArchive &operator<<(FArchive &Ar, TSArray<T> &Array);

template <class T> FArchive &operator<<(FArchive &Ar, TLazyArray<T> &Array);

template <> FArchive &operator<<(FArchive &Ar, TArray<FColor> &Array);              // 0xf48e0
template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);               // 0x99710
template <> FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshVertex> &Array);   // 0xcd820
template <> FArchive &operator<<(FArchive &Ar, TArray<FStaticMeshUV> &Array);       // 0xcd780

inline FArchive &operator<<(FArchive &Ar, FStaticMeshVertexStream &Stream)
{
    return Ar << Stream.Vertices << Stream.Revision;
}

inline FArchive &operator<<(FArchive &Ar, FStaticMeshColorStream &Stream)
{
    return Ar << Stream.Colors << Stream.Revision;
}

inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}

// Packs the boxes of a collision tree into its nodes, each relative to its parent's (0x14a420).
void QuantizeCollisionTree(UStaticMesh *Mesh, INT NodeIndex, UBOOL bSimple, TArray<FBox> &Boxes,
    const FBox &ParentBox);

#endif
