// versus_skeletal_mesh_serialize.cpp -- a skeletal mesh's package data
#include "versus_skeletal_mesh_archive_types.h"

inline FArchive &operator<<(FArchive &Ar, FMeshSection_2c &Section)
{
    return Ar << Section.unk_0 << Section.unk_4 << Section.unk_20;
}

// USkeletalMesh::Serialize. Meshes older than internal version 2 kept their sections where the
// detail levels are now, and those are read and dropped.
void USkeletalMesh::Serialize(FArchive &Ar)
{
    ULodMesh::Serialize(Ar);
    Ar << unk_1b8;
    Ar << RefSkeleton;
    Ar << DefaultAnim;
    Ar << unk_1a8;
    Ar << unk_1c4;
    Ar << unk_1d0;
    Ar << TagNames;
    Ar << TagAliases;
    Ar << TagCoords;
    if (Ar.Ver() > 124) {
        Ar << CollisionPoints;
        Ar << CollisionCapsules;
        Ar << CollisionSpheres;
    }
    if (InternalVersion < 2) {
        TArray<FMeshRecord_5c> OldSmoothSections;
        TArray<FMeshRecord_5c> OldRigidSections;
        Ar << OldSmoothSections;
        Ar << OldRigidSections;
        TArray<_WORD> OldIndices;
        Ar << OldIndices;
    }
    if (InternalVersion >= 2) {
        UBOOL bSavedLazyLoad = GLazyLoad;
        GLazyLoad = 1;
        Ar << LODModels;
        Ar << DefaultRefMesh;
        Ar << unk_f4;
        Ar << unk_124;
        Ar << unk_13c;
        Ar << unk_154;
        Ar << unk_16c;
        Ar << unk_184;
        GLazyLoad = bSavedLazyLoad;
    }
    if (!Ar.IsPersistent()) {
        Ar << unk_2c0;
        Ar << unk_1e4[0];
        Ar << unk_1e4[1];
        Ar << unk_1e4[2];
        Ar << unk_1e4[3];
        Ar << unk_2b8;
    }
    if (Ar.Ver() >= 120) {
        INT Unused;
        Ar << Unused;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_MeshSerialize(USkeletalMesh *Mesh, FArchive &Ar)
{
    Escape(&GMalloc);
    Escape(&GLazyLoad);
    Escape(&GUglyHackFlags);
    Mesh->USkeletalMesh::Serialize(Ar);
    Mesh->USkeletalMesh::Serialize(Ar);
}
