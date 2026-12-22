// versus_skeletal_mesh_archive_types.h -- what a skeletal mesh keeps in its package
//
// Members named unk_<offset> hold data whose use is not identified. Class names come from the
// shipped editor's class list, FMeshRecord_5c and FMeshSection_2c are sized placeholders.
#ifndef VERSUS_SKELETAL_MESH_ARCHIVE_TYPES_H
#define VERSUS_SKELETAL_MESH_ARCHIVE_TYPES_H

#include "versus_skeletal_archive_types.h"

inline FArchive &operator<<(FArchive &Ar, _WORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, DWORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);       // 0x99710
template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);       // 0xc3280
template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);     // 0x86bb0
template <> FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array);     // 0xc14e0

#pragma pack(push, 4)
// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

struct FMeshVertexGroup {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    TArray<DWORD> unk_10;
    INT unk_1c;
    BYTE unk_20[0x2c - 0x20];
};

struct FMeshRecord_5c {
    _WORD unk_0[9];
    _WORD unk_12;
    FMeshVertexGroup unk_14;
    FRawIndexBuffer unk_40;

    ~FMeshRecord_5c();                                      // 0x861a0
};

struct FMeshSection_2c {
    INT unk_0;
    FRawIndexBuffer unk_4;
    TArray<FMeshRecord_5c> unk_20;
};

inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}

struct FElement_14 {
    _WORD unk_0[10];
};

// A lazily loaded array as a member. The package loader fills it through these two.
template <class T> class TLazyMember : public TLazyArray<T> {
public:
    virtual void Load();
    virtual void Unload();
};

struct FElement_8 { BYTE unk_0[0x8]; };
struct FElement_a { _WORD unk_0[5]; };
struct FMeshWedge { _WORD iVertex; FLOAT U, V; };

// One level of detail: 0x110 bytes.
struct FStaticLODModel {
    FStaticLODModel();                                      // 0xc21f0
    ~FStaticLODModel();                                     // 0xa60a0

    TArray<DWORD> unk_0;
    TArray<FQuat> unk_c;
    INT unk_18;
    TArray<FElement_14> unk_1c;
    TArray<FElement_14> unk_28;
    FRawIndexBuffer unk_34;
    FRawIndexBuffer unk_50;
    BYTE unk_6c[0x98 - 0x6c];
    TLazyMember<FElement_8> unk_98;
    TLazyMember<FMeshWedge> unk_b0;
    TLazyMember<FElement_a> unk_c8;
    TLazyMember<FVector> unk_e0;
    INT unk_f8[6];
};

struct FReferenceBonePose {
    FQuat Orientation;
    FVector Position;
    FLOAT Length, XSize, YSize, ZSize;
};

// One bone of the reference skeleton.
struct FMeshBone {
    FName Name;
    DWORD Flags;
    FReferenceBonePose BonePos;
    INT ParentIndex, NumChildren, Depth;
};

struct FBoneWeightList {
    TArray<_WORD> unk_0;
    DWORD unk_c;

    FBoneWeightList();                                      // 0xc21e0
    ~FBoneWeightList();
};

struct FWordPair { _WORD unk_0, unk_2; };
struct FPackedRecord_10 { _WORD unk_0[8]; };

// A collision vertex fixed to one bone.
struct FCollisionPoint {
    INT Bone;
    FVector Offset;
};

struct FCollisionCapsule {
    INT unk_0[5];
};

struct FCollisionSphere {
    INT unk_0;
    INT unk_4;
    UBOOL unk_8;                                            // archived since licensee version 9
    INT unk_c;
};
#pragma pack(pop)

// Data and a count, without spare room.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;

    void Realloc(INT ElementSize);                          // 0x11a70
};
template <class T> class TSimpleArray : public FSimpleArray {};

class ULodMesh : public UPrimitive {
public:
    virtual void Serialize(FArchive &Ar);                   // 0xaf0d0

    INT unk_50;
    INT InternalVersion;
    BYTE unk_58[0xf4 - 0x58];
};

class USkeletalMesh : public ULodMesh {
public:
    virtual void Serialize(FArchive &Ar);

    TLazyMember<FVector> unk_f4;
    BYTE unk_10c[0x124 - 0x10c];
    TLazyMember<FMeshWedge> unk_124;
    TLazyMember<DWORD> unk_13c;
    TLazyMember<FElement_8> unk_154;
    TLazyMember<_WORD> unk_16c;
    TLazyMember<_WORD> unk_184;
    TArray<FMeshBone> RefSkeleton;                          // +0x19c
    INT unk_1a8;
    TArray<FStaticLODModel> LODModels;                      // +0x1ac
    TArray<FVector> unk_1b8;
    TArray<FBoneWeightList> unk_1c4;
    TArray<FWordPair> unk_1d0;
    UObject *DefaultAnim;                                   // +0x1dc
    UObject *DefaultRefMesh;                                // +0x1e0
    FMeshSection_2c unk_1e4[4];
    TArray<FCollisionPoint> CollisionPoints;                // +0x294
    TArray<FCollisionCapsule> CollisionCapsules;            // +0x2a0
    TArray<FCollisionSphere> CollisionSpheres;              // +0x2ac
    TSimpleArray<FCoords> unk_2b8;
    TArray<FPackedRecord_10> unk_2c0;
    TArray<FName> TagNames;                                 // +0x2cc
    TArray<FName> TagAliases;                               // +0x2d8
    TArray<FCoords> TagCoords;                              // +0x2e4
};

typedef char FMeshSection_2c_size[sizeof(FMeshSection_2c) == 0x2c ? 1 : -1];
typedef char FMeshRecord_5c_size[sizeof(FMeshRecord_5c) == 0x5c ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];
typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x2f0 ? 1 : -1];

FArchive &operator<<(FArchive &Ar, TSimpleArray<FCoords> &Array);       // 0xc1de0

#endif
