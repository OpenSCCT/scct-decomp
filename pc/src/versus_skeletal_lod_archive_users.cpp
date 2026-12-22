// versus_skeletal_lod_archive_users.cpp -- ordinary users of the bone lists, as link context
//
// Never a unit of its own. Objects outside the link-time code generation destroy word arrays
// and bone lists too, so their destructors keep the ordinary convention.
#include "versus_skeletal_lod_types.h"

void UseBoneLists(TArray<_WORD> *Words, FBoneWeightList *List)
{
    Words->~TArray<_WORD>();
    List->~FBoneWeightList();
}
