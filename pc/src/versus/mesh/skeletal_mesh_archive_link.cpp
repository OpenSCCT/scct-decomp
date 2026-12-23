// skeletal_mesh_archive_link.cpp -- the serializers USkeletalMesh::Serialize calls
//
// Never a unit of its own, only ltcg_context: the caller takes its register conventions from
// these bodies. They follow the recorded units in mesh/skeletal_archives_archive.cpp,
// mesh/skeletal_archives_archive_2.cpp, mesh/skeletal_archives_archive_3.cpp,
// mesh/skeletal_archives.cpp, mesh/analog_track.cpp, mesh/mesh_archives.cpp and
// render/render_resource_archives.cpp. The compact index and the plain FVector, DWORD, FCoords and
// FQuat arrays are in mesh/skeletal_archive_link.cpp.
#include "skeletal_mesh_archive_types.h"

// Plain element arrays are serialized as one block, allocated under this label.
template <> FArchive &operator<<(FArchive &Ar, TArray<FElement_8> &Array);

#include "../core/element_array_archive.inl"

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

// 0xc2e00: both size fields select XSize in the shipped format.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FReferenceBonePose &Pose)
{
    return Ar << Pose.Orientation << Pose.Position << Pose.Length
              << Pose.XSize << Pose.XSize << Pose.ZSize;
}

inline FArchive &operator<<(FArchive &Ar, FMeshBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.BonePos << Bone.NumChildren << Bone.ParentIndex;
}

inline FArchive &operator<<(FArchive &Ar, FBoneWeightList &List)
{
    return Ar << List.unk_0 << List.unk_c;
}

inline FArchive &operator<<(FArchive &Ar, FWordPair &Pair)
{
    return Ar << Pair.unk_0 << Pair.unk_2;
}

// 0xc26a0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FPackedRecord_10 &Record)
{
    return Ar << Record.unk_0[0] << Record.unk_0[1] << Record.unk_0[2] << Record.unk_0[3]
              << Record.unk_0[4] << Record.unk_0[5] << Record.unk_0[6] << Record.unk_0[7];
}

inline FArchive &operator<<(FArchive &Ar, FCollisionPoint &Point)
{
    return Ar << Point.Bone << Point.Offset;
}

// 0xc2cf0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCollisionCapsule &Capsule)
{
    return Ar << Capsule.unk_0[0] << Capsule.unk_0[1] << Capsule.unk_0[2] << Capsule.unk_0[3]
              << Capsule.unk_0[4];
}

inline FArchive &operator<<(FArchive &Ar, FCollisionSphere &Sphere)
{
    Ar << Sphere.unk_0 << Sphere.unk_c << Sphere.unk_4;
    if (Ar.ArLicenseeVer < 9)
        Sphere.unk_8 = 1;
    else
        Ar << Sphere.unk_8;
    return Ar;
}

// 0x869e0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FMeshRecord_5c &Record)
{
    Ar << Record.unk_0[0];
    Ar << Record.unk_0[1];
    Ar << Record.unk_0[2];
    Ar << Record.unk_0[3];
    Ar << Record.unk_0[4];
    Ar << Record.unk_0[5];
    Ar << Record.unk_0[6];
    Ar << Record.unk_0[7];
    Ar << Record.unk_0[8];
    if (!Ar.IsPersistent())
        Ar << Record.unk_14.unk_10 << Record.unk_14.unk_1c << Record.unk_40;
    return Ar;
}

// 0xc2a00
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FElement_14 &Element)
{
    return Ar << Element.unk_0[0] << Element.unk_0[1] << Element.unk_0[2] << Element.unk_0[3]
              << Element.unk_0[4] << Element.unk_0[6] << Element.unk_0[7] << Element.unk_0[8]
              << Element.unk_0[9];
}

inline FArchive &operator<<(FArchive &Ar, FMeshWedge &Wedge)
{
    return Ar << Wedge.iVertex << Wedge.U << Wedge.V;
}

inline FArchive &operator<<(FArchive &Ar, FElement_a &Element)
{
    return Ar << Element.unk_0[0] << Element.unk_0[1] << Element.unk_0[2] << Element.unk_0[3]
              << Element.unk_0[4];
}

// 0xc2710
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticLODModel &Model)
{
    Ar << Model.unk_0;
    Ar << Model.unk_c;
    Ar << Model.unk_18;
    Ar << Model.unk_1c;
    Ar << Model.unk_28;
    Ar << Model.unk_34;
    Ar << Model.unk_50;
    Ar << Model.unk_98;
    Ar << Model.unk_b0;
    Ar << Model.unk_c8;
    Ar << Model.unk_e0;
    Ar << Model.unk_f8[0];
    Ar << Model.unk_f8[1];
    Ar << Model.unk_f8[2];
    Ar << Model.unk_f8[3];
    Ar << Model.unk_f8[4];
    Ar << Model.unk_f8[5];
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FMeshBone> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneWeightList> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FWordPair> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionPoint> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionCapsule> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionSphere> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshRecord_5c> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FElement_14> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticLODModel> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FPackedRecord_10> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FElement_a> &Array);

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(_WORD), Array.ArrayMax * sizeof(_WORD));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(_WORD), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.Realloc(sizeof(_WORD));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(_WORD));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FElement_8> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FElement_8), Array.ArrayMax * sizeof(FElement_8));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FElement_8), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.Realloc(sizeof(FElement_8));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FElement_8));
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TLazyArray<FVector> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<DWORD> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FElement_8> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FElement_a> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<_WORD> &Array);

// 0x11a70
__declspec(noinline) void FSimpleArray::Realloc(INT ElementSize)
{
    Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"operator<<(TArray)");
}

// 0xc1de0
FArchive &operator<<(FArchive &Ar, TSimpleArray<FCoords> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FCoords), Array.ArrayNum * sizeof(FCoords));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Array.ArrayNum > 0) {
        if (Ar.IsLoading()) {
            if (!Array.Data)
                Array.Data = GMalloc->Malloc(Array.ArrayNum * sizeof(FCoords), L"operator<<(TArray)");
            else
                Array.Realloc(sizeof(FCoords));
        }
        Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FCoords));
    }
    return Ar;
}
