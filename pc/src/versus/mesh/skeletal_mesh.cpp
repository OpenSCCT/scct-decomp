// skeletal_mesh.cpp -- USkeletalMesh, a mesh whose vertices follow a skeleton
#include "skeletal_mesh.h"
#include "../core/archive_bytes.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/memory_operators.h"
#include "../classes/object_globals.h"
#include "../object/object_destroy.h"

// Not inline: the destructor of the weight lists calls it.
template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

FBoneWeightList::FBoneWeightList() {}

FBoneWeightList::~FBoneWeightList() {}

template class TArray<FBoneWeightList>;

USkeletalMesh::~USkeletalMesh()
{
    ConditionalDestroy();
}

template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);
template<class T> FArchive &operator<<(FArchive &Ar, TLazyArray<T> &Array);
FArchive &operator<<(FArchive &Ar, TSArray<FCoords> &Array);

inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}

inline FArchive &operator<<(FArchive &Ar, FSmoothSectionList &List)
{
    return Ar << List.unk_0 << List.IndexBuffer << List.Sections;
}

// Meshes older than internal version 2 kept their sections where the detail levels are now. Those
// are read and dropped.
void USkeletalMesh::Serialize(FArchive &Ar)
{
    ULodMesh::Serialize(Ar);
    Ar << unk_1b8;
    Ar << RefSkeleton;
    Ar << (UObject *&)DefaultAnim;
    Ar << unk_1a8;
    Ar << WeightLists;
    Ar << Weights;
    Ar << TagAliases;
    Ar << TagNames;
    Ar << TagCoords;
    if (Ar.Ver() > 124) {
        Ar << CollisionPoints;
        Ar << CollisionCapsules;
        Ar << CollisionSpheres;
    }
    if (InternalVersion < 2) {
        TArray<FSmoothSection> OldSmoothSections;
        TArray<FSmoothSection> OldRigidSections;
        Ar << OldSmoothSections;
        Ar << OldRigidSections;
        TArray<_WORD> OldIndices;
        Ar << OldIndices;
    }
    if (InternalVersion >= 2) {
        UBOOL bSavedLazyLoad = GLazyLoad;
        GLazyLoad = 1;
        Ar << LODModels;
        Ar << (UObject *&)DefaultRefMesh;
        Ar << Points;
        Ar << RawWedges;
        Ar << Triangles;
        Ar << Influences;
        Ar << CollapseMap;
        Ar << FaceLevels;
        GLazyLoad = bSavedLazyLoad;
    }
    if (!Ar.IsPersistent()) {
        Ar << unk_2c0;
        Ar << LODSections[0];
        Ar << LODSections[1];
        Ar << LODSections[2];
        Ar << LODSections[3];
        Ar << InverseReferencePose;
    }
    if (Ar.Ver() >= 120) {
        INT Unused;
        Ar << Unused;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_BoneWeightLists(FBoneWeightList *Lists, USkeletalMesh *Mesh, INT Index)
{
    new (Lists) FBoneWeightList;
    new (Lists + 1) FBoneWeightList;
    Lists[0].~FBoneWeightList();
    Lists[1].~FBoneWeightList();
    Mesh[0].WeightLists.Remove(Index, 1);
    Mesh[1].WeightLists.Remove(0, Index);
    Mesh[0].WeightLists.~TArray();
    Mesh[1].WeightLists.~TArray();
    Mesh[0].InverseReferencePose.~TSArray();
    Mesh[1].InverseReferencePose.~TSArray();
}

void Driver_SkeletalMesh(USkeletalMesh *Mesh, FArchive &Ar)
{
    Escape(&GMalloc);
    Escape(&GLazyLoad);
    Mesh->USkeletalMesh::Serialize(Ar);
    Mesh->USkeletalMesh::Serialize(Ar);
    Mesh->USkeletalMesh::~USkeletalMesh();
}
