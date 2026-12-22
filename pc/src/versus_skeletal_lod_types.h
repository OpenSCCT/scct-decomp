// versus_skeletal_lod_types.h -- a skeletal mesh's levels of detail and bone lists in a package
//
// Class names not marked otherwise are placeholders: only the sizes and the order in which the
// members are archived are known.
#ifndef VERSUS_SKELETAL_LOD_TYPES_H
#define VERSUS_SKELETAL_LOD_TYPES_H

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

struct FSkeletalVertexInfluence { BYTE unk_0[0x8]; };
struct FMeshFace { _WORD unk_0[5]; };
struct FElement_14 { _WORD unk_0[10]; };
struct FElement_20 { INT unk_0[8]; };
struct FMeshWedge { _WORD iVertex; FLOAT U, V; };

// A lazily loaded array as a member. The package loader fills it through these two.
template <class T> class TLazyMember : public TLazyArray<T> {
public:
    virtual void Load();
    virtual void Unload();
};

#pragma pack(push, 4)
// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A skinned mesh's vertex buffer: its vtable is at 0x10c0a020.
class FVertexStream_c0a020 {
public:
    virtual void VirtualSlot0();

    INT unk_4, unk_8;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_18;
    INT unk_1c;
    TArray<FElement_20> Vertices;
};

// One level of detail: 0x110 bytes.
struct FStaticLODModel {
    TArray<DWORD> unk_0;
    TArray<FQuat> unk_c;
    INT unk_18;
    TArray<FElement_14> unk_1c;
    TArray<FElement_14> unk_28;
    FRawIndexBuffer unk_34;
    FRawIndexBuffer unk_50;
    FVertexStream_c0a020 unk_6c;
    TLazyMember<FSkeletalVertexInfluence> unk_98;
    TLazyMember<FMeshWedge> unk_b0;
    TLazyMember<FMeshFace> unk_c8;
    TLazyMember<FVector> unk_e0;
    INT unk_f8[6];
};
#pragma pack(pop)

struct FBoneWeightList {
    TArray<_WORD> unk_0;
    DWORD unk_c;

    FBoneWeightList();                                      // 0xc21e0
    ~FBoneWeightList();                                     // 0xa63f0
};

struct FWordPair { _WORD unk_0, unk_2; };

// A record of 20 bytes whose member at +0xc is archived since licensee version 9.
struct FCollisionRecord_14 {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    UBOOL unk_c;
    INT unk_10;
};

FArchive &operator<<(FArchive &Ar, FVertexStream_c0a020 &Stream);       // 0xc2a80

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);   // 0x99710
template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);   // 0xc3280
template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array); // 0x86bb0
template <> FArchive &operator<<(FArchive &Ar, TArray<FSkeletalVertexInfluence> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<FElement_20> &Array);

inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

FArchive &operator<<(FArchive &Ar, FElement_14 &Element);               // 0xc2a00

inline FArchive &operator<<(FArchive &Ar, FMeshWedge &Wedge)
{
    return Ar << Wedge.iVertex << Wedge.U << Wedge.V;
}

inline FArchive &operator<<(FArchive &Ar, FMeshFace &Element)
{
    return Ar << Element.unk_0[0] << Element.unk_0[1] << Element.unk_0[2] << Element.unk_0[3]
              << Element.unk_0[4];
}

#include "versus_element_array_archive.inl"

#endif
