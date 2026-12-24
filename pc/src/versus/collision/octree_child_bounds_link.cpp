// octree_child_bounds_link.cpp -- the out-of-line copy of a constructor, linked in as context
#include "level_collision_layout.h"

// FOctreeNodeBounds::FOctreeNodeBounds
__declspec(noinline) FOctreeNodeBounds::FOctreeNodeBounds(const FOctreeNodeBounds &Parent, INT Index)
{
    HalfExtent = Parent.HalfExtent * 0.5f;
    Center.X = (((Index >> 1) & 2) - 1) * HalfExtent + Parent.Center.X;
    Center.Y = ((Index & 2) - 1) * HalfExtent + Parent.Center.Y;
    Center.Z = ((Index & 1) * 2 - 1) * HalfExtent + Parent.Center.Z;
}
