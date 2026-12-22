// versus_skeletal_bone_list_archive.cpp -- a skeletal mesh's bone weight lists in a package
#include "versus_skeletal_lod_types.h"

inline FArchive &operator<<(FArchive &Ar, FBoneWeightList &List)
{
    return Ar << List.unk_0 << List.unk_c;
}

// 0xc1330
template FArchive &operator<<(FArchive &Ar, TArray<FBoneWeightList> &Array);

// Scaffolding for the link, not part of the unit.
void Driver_BoneListArchive(FArchive *Ar, TArray<FBoneWeightList> *Lists)
{
    *Ar << Lists[0];
    *Ar << Lists[1];
}
