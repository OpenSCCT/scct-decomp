// skeletal_reference_pose.cpp -- the bones of a skeletal mesh and their reference pose in a package
#include "../build.h"
#include "../math/core_math.h"
#include "../core/name.h"
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/lazy_archive.h"
#include "skeletal_mesh_records.h"

inline FArchive &operator<<(FArchive &Ar, FQuat &Q)
{
    return Ar << Q.X << Q.Y << Q.Z << Q.W;
}
inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

FArchive &operator<<(FArchive &Ar, FReferenceBonePose &Pose)
{
    // Both archive fields select XSize in the shipped format.
    return Ar << Pose.Orientation << Pose.Position << Pose.Length
              << Pose.XSize << Pose.XSize << Pose.ZSize;
}

inline FArchive &operator<<(FArchive &Ar, FMeshBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.BonePos << Bone.NumChildren << Bone.ParentIndex;
}

inline void *operator new(unsigned int, TArray<FMeshBone> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FMeshBone));
    return &Array(Index);
}

FArchive &operator<<(FArchive &Ar, TArray<FMeshBone> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FMeshBone), Array.ArrayMax * sizeof(FMeshBone));
    if (Ar.IsLoading()) {
        INT Count;
        Ar << AR_INDEX(Count);
        Array.FArray::Empty(sizeof(FMeshBone), Count);
        for (INT Index = 0; Index < Count; ++Index)
            Ar << *new(Array) FMeshBone;
    } else {
        Ar << AR_INDEX(Array.ArrayNum);
        for (INT Index = 0; Index < Array.ArrayNum; ++Index)
            Ar << Array(Index);
    }
    return Ar;
}
