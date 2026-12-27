// skeletal_mesh_archives.cpp -- how the lists of a skeletal mesh are read and written
#include "skeletal_mesh.h"
#include "../core/lazy_archive.h"
#include "../core/array_free.h"
#include "../core/compact_index.inl"
#include "../core/element_array_archive.inl"
#include "../core/block_array_archive.inl"

// The program calls the functions marked noinline out of line; the link would expand them here.

template <> FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array);
template <> FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array);
FArchive &operator<<(FArchive &Ar, FReferenceBonePose &Pose);

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

inline FArchive &operator<<(FArchive &Ar, FMeshBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.BonePos << Bone.NumChildren << Bone.ParentIndex;
}

inline FArchive &operator<<(FArchive &Ar, FBoneWeightList &List)
{
    return Ar << List.Points << (DWORD &)List.FirstWeight;
}

inline FArchive &operator<<(FArchive &Ar, FBoneWeight &Weight)
{
    return Ar << Weight.Weight << Weight.Bone;
}

inline FArchive &operator<<(FArchive &Ar, FCollisionPoint &Point)
{
    return Ar << Point.Bone << Point.Offset;
}

// The priorities of the capsules and spheres came with licensee version 9.
inline FArchive &operator<<(FArchive &Ar, FCollisionSphere &Sphere)
{
    Ar << Sphere.Point << Sphere.Radius << Sphere.Bone;
    if (Ar.LicenseeVer() < 9)
        Sphere.Priority = 1;
    else
        Ar << Sphere.Priority;
    return Ar;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCollisionCapsule &Capsule)
{
    Ar << Capsule.StartPoint << Capsule.EndPoint << Capsule.Radius << Capsule.Bone;
    if (Ar.LicenseeVer() < 9)
        Capsule.Priority = 1;
    else
        Ar << Capsule.Priority;
    return Ar;
}

FArchive &operator<<(FArchive &Ar, FCoords &Coords)
{
    return Ar << Coords.Origin << Coords.XAxis << Coords.YAxis << Coords.ZAxis;
}

// XSize goes twice. YSize never does.
FArchive &operator<<(FArchive &Ar, FReferenceBonePose &Pose)
{
    return Ar << Pose.Orientation << Pose.Position << Pose.Length << Pose.XSize << Pose.XSize
              << Pose.ZSize;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSkeletalMeshRecord_2c0 &Record)
{
    return Ar << Record.unk_0[0] << Record.unk_0[1] << Record.unk_0[2] << Record.unk_0[3]
              << Record.unk_0[4] << Record.unk_0[5] << Record.unk_0[6] << Record.unk_0[7];
}

FArchive &operator<<(FArchive &Ar, FSkinSection &Section)
{
    return Ar << Section.MaterialIndex << Section.unk_2 << Section.MinIndex << Section.MaxIndex
              << Section.NumVertices << Section.unk_c << Section.unk_e << Section.FirstFace
              << Section.NumFaces;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FMeshTriangle &Triangle)
{
    Ar << Triangle.iWedge[0] << Triangle.iWedge[1] << Triangle.iWedge[2];
    Ar << Triangle.MaterialIndex << Triangle.unk_7;
    Ar << Triangle.unk_8;
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FMeshFace &Face)
{
    return Ar << Face.iWedge[0] << Face.iWedge[1] << Face.iWedge[2] << Face.MaterialIndex;
}

inline FArchive &operator<<(FArchive &Ar, FSkeletalVertexInfluence &Influence)
{
    return Ar << Influence.Weight << Influence.VertexIndex << Influence.BoneIndex;
}

FArchive &operator<<(FArchive &Ar, FStreamVertex &Vertex);

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSkinVertexStream &Stream)
{
    if (!Ar.IsPersistent()) {
        Ar << *(UObject **)&Stream.unk_4;
        Ar << (UObject *&)Stream.Instance;
    }
    Ar << Stream.Revision << Stream.unk_18 << Stream.bSkinOnDemand;
    Ar << Stream.Vertices;
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<DWORD> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FCoords> &Array)
{
    return SerializeBlock(Ar, Array);
}

FArchive &operator<<(FArchive &Ar, TSArray<FCoords> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FCoords), Array.ArrayNum * sizeof(FCoords));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Array.ArrayNum > 0) {
        if (Ar.IsLoading()) {
            if (!Array.Data)
                Array.Data = GMalloc->Malloc(Array.ArrayNum * sizeof(FCoords),
                                             L"operator<<(TArray)");
            else
                Array.Realloc(sizeof(FCoords));
        }
        Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FCoords));
    }
    return Ar;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FStaticLODModel &Model)
{
    Ar << Model.SkinningStream;
    Ar << (TArray<FQuat> &)Model.SkinPoints;
    Ar << Model.NumVertices;
    Ar << Model.Sections;
    Ar << (TArray<FSkinSection> &)Model.RigidSections;
    Ar << Model.IndexBuffer;
    Ar << Model.RigidIndexBuffer;
    Ar << Model.RigidVertices;
    Ar << Model.Influences;
    Ar << Model.Wedges;
    Ar << Model.Faces;
    Ar << Model.Points;
    Ar << Model.DisplayFactor;
    Ar << Model.Hysteresis;
    Ar << Model.NumSharedWedges;
    Ar << Model.MaxInfluences;
    Ar << Model.unk_108;
    Ar << Model.unk_10c;
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FMeshBone> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneWeightList> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBoneWeight> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionPoint> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionCapsule> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FCollisionSphere> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FStaticLODModel> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FSkeletalMeshRecord_2c0> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<INT> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FQuat> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FSkinSection> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshTriangle> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshFace> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FSkeletalVertexInfluence> &Array);

template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshTriangle> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<_WORD> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshFace> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FSkeletalVertexInfluence> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FMeshWedge> &Array);
template FArchive &operator<<(FArchive &Ar, TLazyArray<FVector> &Array);

// Scaffolding for the link, not part of the units.
void Escape(void *);

template <> __declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<_WORD> &Array)
{
    return SerializeBlock(Ar, Array);
}

template <> __declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array)
{
    return SerializeBlock(Ar, Array);
}

void Driver_SkeletalMeshArchives(FArchive &Ar, USkeletalMesh *Mesh, USkeletalMeshInstance *Instance,
                                 TArray<INT> *Integers)
{
    Escape(&GMalloc);
    Escape(&GLazyLoad);
    Escape(&GUglyHackFlags);
    for (INT i = 0; i < 2; i++) {
        Ar << Integers[i];
        Ar << Mesh[i].RefSkeleton;
        Ar << Mesh[i].WeightLists;
        Ar << Mesh[i].Weights;
        Ar << Mesh[i].TagNames;
        Ar << Mesh[i].TagCoords;
        Ar << Mesh[i].CollisionPoints;
        Ar << Mesh[i].CollisionCapsules;
        Ar << Mesh[i].CollisionSpheres;
        Ar << Mesh[i].LODModels;
        Ar << Mesh[i].Points;
        Ar << Mesh[i].RawWedges;
        Ar << Mesh[i].Triangles;
        Ar << Mesh[i].Influences;
        Ar << Mesh[i].CollapseMap;
        Ar << Mesh[i].unk_2c0;
        Ar << Mesh[i].InverseReferencePose;
        Ar << Instance[i].CachedOrientations;
        Ar << Instance[i].CachedCoords;
        Ar << Instance[i].unk_150;
        Ar << Instance[i].MeshCoords;
    }
}
