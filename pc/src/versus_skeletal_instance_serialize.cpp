// versus_skeletal_instance_serialize.cpp -- a skeletal instance's transient animation state
#include "versus_skeletal_archive_types.h"

// USkeletalMeshInstance::Serialize: the primitive's bounds, then the animation state for
// archives that are not packages. Two lists of an older layout are read and dropped.
void USkeletalMeshInstance::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    if (!Ar.IsPersistent()) {
        Ar << Blends;
        Ar << Scalers;
        Ar << BoneAdjustments;
        Ar << unk_f0;
        Ar << unk_f4;
        Ar << CachedOrientations;
        Ar << CachedPositions;
        Ar << unk_150;
        TArray<FVector> OldPositions;
        TArray<DWORD> OldIndices;
        Ar << OldPositions;
        Ar << OldIndices;
        Ar << CachedCoords;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_InstanceSerialize(USkeletalMeshInstance *Instance, FArchive &Ar)
{
    Escape(&GMalloc);
    Instance->USkeletalMeshInstance::Serialize(Ar);
    Instance->USkeletalMeshInstance::Serialize(Ar);
}
