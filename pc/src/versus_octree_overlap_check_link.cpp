// versus_octree_overlap_check_link.cpp -- the box test the octree's overlap check calls
//
// Not a reconstruction and never a unit: the link takes its register convention from this body.
#include "versus_level_collision_layout.h"

// 0x118110 (versus_vd5_item_0372.cpp)
__declspec(noinline) UBOOL BoxesOverlap(const FBox &A, const FBox &B)
{
    if (A.Min.X > B.Max.X || B.Min.X > A.Max.X)
        return 0;
    if (A.Min.Y > B.Max.Y || B.Min.Y > A.Max.Y)
        return 0;
    if (A.Min.Z > B.Max.Z || B.Min.Z > A.Max.Z)
        return 0;
    return 1;
}
