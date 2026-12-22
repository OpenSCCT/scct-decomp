// versus_skeletal_lod_archive_link.cpp -- the serializers a level of detail calls, as link context
//
// Never a unit of its own, only ltcg_context: the callers take their register conventions from
// these bodies. They follow the recorded units in versus_vd5_item_0142.cpp,
// versus_vd5_item_0144.cpp, versus_vd5_item_0145.cpp, versus_mesh_lazy_archive.cpp and
// versus_vd3_item_0350.cpp.
#include "versus_skeletal_lod_types.h"
#include "versus_compact_index.inl"

// Plain element arrays are serialized as one block, allocated under this label.
extern const TCHAR ArrayArchiveTag[];

template <class T> __forceinline FArchive &SerializeBlock(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), ArrayArchiveTag);
        } else if (Array.ArrayMax) {
            Array.Realloc(sizeof(T));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(T));
    return Ar;
}

// 0xc2a00
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FElement_14 &Element)
{
    return Ar << Element.unk_0[0] << Element.unk_0[1] << Element.unk_0[2] << Element.unk_0[3]
              << Element.unk_0[4] << Element.unk_0[6] << Element.unk_0[7] << Element.unk_0[8]
              << Element.unk_0[9];
}

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array)
{
    return SerializeBlock(Ar, Array);
}
template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    return SerializeBlock(Ar, Array);
}
template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array)
{
    return SerializeBlock(Ar, Array);
}
template <> FArchive &operator<<(FArchive &Ar, TArray<FSkeletalVertexInfluence> &Array)
{
    return SerializeBlock(Ar, Array);
}
template <> FArchive &operator<<(FArchive &Ar, TArray<FElement_20> &Array)
{
    return SerializeBlock(Ar, Array);
}
template FArchive &operator<<(FArchive &Ar, TArray<FQuat> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FElement_14> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshFace> &Array);

template FArchive &operator<<(FArchive &Ar, TLazyArray<FSkeletalVertexInfluence> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshFace> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FVector> &Array);

// 0xc2a80
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FVertexStream_c0a020 &Stream)
{
    if (!Ar.IsPersistent()) {
        Ar << Stream.unk_4;
        Ar << Stream.unk_8;
    }
    Ar << Stream.Revision << Stream.unk_18 << Stream.unk_1c;
    Ar << Stream.Vertices;
    return Ar;
}

// 0xc21e0
__declspec(noinline) FBoneWeightList::FBoneWeightList() {}

// 0xa63f0
FBoneWeightList::~FBoneWeightList() {}
