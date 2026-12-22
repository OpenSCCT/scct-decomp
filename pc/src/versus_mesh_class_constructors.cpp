// versus_mesh_class_constructors.cpp -- constructors of the mesh classes
//
// A class or record named after an address or a size is not identified. The members listed are
// the ones the constructors set or the destructors destroy.
#include "versus_primitive_construction.h"

// The next cache identifier; each cached resource takes one.
extern unsigned __int64 GCacheIdCounter;

inline unsigned __int64 MakeCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

class UMesh : public UPrimitive {
public:
    UMesh() : unk_50(0) {}
    virtual ~UMesh();

    INT unk_50;
    BYTE unk_54[0x8];
};

class ULodMesh : public UMesh {
public:
    ULodMesh();
    virtual ~ULodMesh();

    TArray<FElement_4> unk_5c;
    TArray<FElement_4> unk_68;
    BYTE unk_74[0x98 - 0x74];
    TArray<_WORD> unk_98;
    TArray<FElement_8> unk_a4;
    TArray<_WORD> unk_b0;
    TArray<FElement_c> unk_bc;
    TArray<FElement_8> unk_c8;
    BYTE unk_d4[0xf4 - 0xd4];
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// A list of 16-bit indices with a cache identifier.
class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A list of 32-byte vertices with a cache identifier.
class FMeshVertexStream {
public:
    FMeshVertexStream();
    virtual void VirtualSlot0();

    INT Revision;
    TArray<FElement_20> Vertices;
    unsigned __int64 CacheId;
    INT unk_1c;
    INT unk_20;
    INT unk_24;
};

struct FMeshRecord_5c {
    ~FMeshRecord_5c();
    BYTE unk_0[0x5c];
};

// A mesh section: an index buffer and a list of records.
struct FMeshSection_2c {
    FMeshSection_2c();
    ~FMeshSection_2c();

    INT unk_0;
    FRawIndexBuffer unk_4;
    TArray<FMeshRecord_5c> unk_20;
};

struct FMeshAnimSequence {
    ~FMeshAnimSequence();
    BYTE unk_0[0x2c];
};

// A mesh class that is not identified: its vtable is at 0x10c0a6b0.
class ULodMesh_c0a6b0 : public ULodMesh {
public:
    ULodMesh_c0a6b0() {}
    virtual ~ULodMesh_c0a6b0();
    static void InternalConstructor(void *Storage);

    TArray<FElement_4> unk_f4;
    TArray<FElement_4> unk_100;
    TArray<FElement_4> unk_10c;
    TArray<FMeshAnimSequence> unk_118;
    TArray<FElement_18> unk_124;
    TArray<FElement_10> unk_130;
    BYTE unk_13c[0x8];
    FMeshVertexStream unk_144;
    BYTE unk_16c[0x4];
    FMeshSection_2c unk_170[4];
};

#pragma pack(pop)

class FArchive;

// The part of a lazy array that remembers where its data is in the package file.
class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;
    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();
    virtual void Load();
    virtual void Unload();
};

// A level of detail and a record of 12 bytes, each with a destructor of its own.
struct FStaticLODModel {
    ~FStaticLODModel();
    BYTE unk_0[0x110];
};
struct FSkeletalRecord_c {
    ~FSkeletalRecord_c();
    BYTE unk_0[0xc];
};

class USkeletalMesh : public ULodMesh {
public:
    USkeletalMesh() { unk_1dc = 0; }
    virtual ~USkeletalMesh();
    static void InternalConstructor(void *Storage);

    TLazyArray<FVector> unk_f4;
    TLazyArray<FElement_4> unk_10c;
    TLazyArray<FElement_c> unk_124;
    TLazyArray<FElement_a> unk_13c;
    TLazyArray<FElement_8> unk_154;
    TLazyArray<_WORD> unk_16c;
    TLazyArray<_WORD> unk_184;
    TArray<FElement_40> unk_19c;
    INT unk_1a8;
    TArray<FStaticLODModel> unk_1ac;
    TArray<FVector> unk_1b8;
    TArray<FSkeletalRecord_c> unk_1c4;
    TArray<FElement_4> unk_1d0;
    INT unk_1dc;
    INT unk_1e0;
    FMeshSection_2c unk_1e4[4];
    TArray<FElement_10> unk_294;
    TArray<FElement_14> unk_2a0;
    TArray<FElement_10> unk_2ac;
    TSimpleArray<FElement_30> unk_2b8;
    TArray<FElement_10> unk_2c0;
    TArray<INT> unk_2cc;
    TArray<INT> unk_2d8;
    TArray<FElement_30> unk_2e4;
};

// FRawIndexBuffer::FRawIndexBuffer
FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = MakeCacheId(0xe2);
    Revision = 0;
}

// FMeshVertexStream::FMeshVertexStream
FMeshVertexStream::FMeshVertexStream()
{
    Revision = 0;
    CacheId = MakeCacheId(0xe1);
    unk_1c = 0;
    unk_20 = 0;
    unk_24 = 0;
}

// ULodMesh::ULodMesh
ULodMesh::ULodMesh() {}

// FMeshSection_2c::FMeshSection_2c
FMeshSection_2c::FMeshSection_2c() {}

// ULodMesh_c0a6b0::InternalConstructor
void ULodMesh_c0a6b0::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ULodMesh_c0a6b0;
}

// USkeletalMesh::InternalConstructor
void USkeletalMesh::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) USkeletalMesh;
}

// Scaffolding for the link, not part of the unit.
void Driver_MeshConstructors(void *Storage)
{
    ULodMesh_c0a6b0::InternalConstructor(Storage);
    USkeletalMesh::InternalConstructor(Storage);
    new ((EInternal *)Storage) ULodMesh;
    new ((EInternal *)Storage) FRawIndexBuffer;
    new ((EInternal *)Storage) FMeshVertexStream;
}
