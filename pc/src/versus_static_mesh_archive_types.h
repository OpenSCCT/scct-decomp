// versus_static_mesh_archive_types.h -- what a static mesh keeps in its package
//
// Script members carry their script names. The other names describe what the archive code does
// with the data; members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_STATIC_MESH_ARCHIVE_TYPES_H
#define VERSUS_STATIC_MESH_ARCHIVE_TYPES_H

#include "versus_build.h"
#include "versus_archive.h"
#include "versus_integer_types.h"

void appMemcpy(void *Dest, const void *Src, INT Count);         // 0x40a0

inline FArchive &operator<<(FArchive &Ar, _WORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, SWORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, DWORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern const TCHAR ArrayConstructorTag[];                       // L"Farray::protectedcstor"

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, ArrayConstructorTag);
    }
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                        // 0x44e0
    void Empty(INT ElementSize, INT Slack);                     // 0x4550
    void Realloc(INT ElementSize);                              // 0x4600
    void Remove(INT Index, INT Count, INT ElementSize);         // 0x119c0
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray();

    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count = 1);
    void Empty(INT Slack);

    // Drops the elements and their storage.
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }

    TArray &operator=(const TArray &Other)
    {
        FArray::Empty(sizeof(T), Other.ArrayNum);
        FArray::Add(Other.ArrayNum, sizeof(T));
        appMemcpy(Data, Other.Data, Other.ArrayNum * sizeof(T));
        return *this;
    }
};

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

extern UBOOL GLazyLoad;
extern DWORD GUglyHackFlags;

// An array read from its package only when it is needed.
class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT SavedPos;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    virtual void Load();
    virtual void Unload();
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
};

struct FBox {
    FVector Min, Max;

    FBox()
    {
        Min.X = 1.f;
        Max.X = 0.f;
    }
};

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(const FPlane &P) : X(P.X), Y(P.Y), Z(P.Z), W(P.W) {}
};

struct FSphere {
    FLOAT X, Y, Z, W;
};

FArchive &operator<<(FArchive &Ar, FBox &Box);                  // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);            // 0x86060
FArchive &operator<<(FArchive &Ar, FCoords &Coords);            // 0xc2d50

class AActor;
class UMaterial;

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
    virtual void Serialize(FArchive &Ar);                       // 0x15f50

    BYTE unk_4[0x28 - 0x4];
};

class UPrimitive : public UObject {
public:
    virtual void Serialize(FArchive &Ar)
    {
        UObject::Serialize(Ar);
        Ar << BoundingBox << BoundingSphere;
    }

    FBox BoundingBox;                                           // 0x28
    FSphere BoundingSphere;                                     // 0x40
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// The next cache identifier; each cached resource takes one.
extern unsigned __int64 GCacheIdCounter;                        // 0x10c96930

inline unsigned __int64 MakeCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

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

struct FStaticMeshUV {
    FLOAT U, V;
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

struct FStaticMeshSection {
    UObject *LegacyMaterial;
    UBOOL IsStrip;
    _WORD FirstIndex;
    _WORD MinVertexIndex;
    _WORD MaxVertexIndex;
    _WORD NumTriangles;
    _WORD NumPrimitives;
    _WORD LegacyFirstIndex;

    FStaticMeshSection()
    {
        LegacyMaterial = 0;
        IsStrip = 0;
        NumPrimitives = 0;
        NumTriangles = 0;
        FirstIndex = 0;
        MaxVertexIndex = 0xffff;
        MinVertexIndex = 0xffff;
    }
};

// Old packages store a material and flags in the final eight bytes of each triangle.
struct FStaticMeshTriangle {
    FVector Vertices[3];
    FStaticMeshUV UVs[3][8];
    FColor Colors[3];
    INT MaterialIndex;
    INT SmoothingMask;
    INT NumUVs;
    UObject *LegacyMaterial;
    DWORD LegacyPolyFlags;
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    UBOOL EnableCollision;
    INT unk_8;
};

struct FStaticMeshLightInfo {
    AActor *LightActor;
    TArray<BYTE> VisibilityBits;
    UBOOL Applied;

    FStaticMeshLightInfo();                                     // 0xcd0e0
    ~FStaticMeshLightInfo();                                    // 0xa4770
};

// Packages before version 166 keep a triangle and its plane together.
struct FLegacyCollisionTriangle {
    FPlane Plane;
    SWORD VertexIndices[3];
    SWORD MaterialIndex;
};

// A collision triangle: the corners' vertices and the material.
struct FStaticMeshCollisionTriangle {
    SWORD VertexIndices[3];
    SWORD MaterialIndex;

    FStaticMeshCollisionTriangle() {}
    FStaticMeshCollisionTriangle(const FLegacyCollisionTriangle &Old)
    {
        VertexIndices[0] = Old.VertexIndices[0];
        VertexIndices[1] = Old.VertexIndices[1];
        VertexIndices[2] = Old.VertexIndices[2];
        MaterialIndex = Old.MaterialIndex;
    }
};

struct FStaticMeshCollisionNode {
    SWORD TriangleIndex;
    SWORD CoplanarNode;
    SWORD Children[2];
    DWORD PackedBox;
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
