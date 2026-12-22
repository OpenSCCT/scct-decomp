// versus_octree_node_in_box.cpp -- whether a node of the collision octree lies in a box (Versus)
#include "versus_octree_bounds.h"

// 0x1181d0: BoxContainsNode (name invented)
UBOOL BoxContainsNode(const FOctreeNodeBounds *Bounds, const FBox *Box)
{
    if ((Bounds->Center.X - Bounds->HalfExtent) < Box->Min.X ||
        (Bounds->Center.X + Bounds->HalfExtent) > Box->Max.X ||
        (Bounds->Center.Y - Bounds->HalfExtent) < Box->Min.Y ||
        (Bounds->Center.Y + Bounds->HalfExtent) > Box->Max.Y ||
        (Bounds->Center.Z - Bounds->HalfExtent) < Box->Min.Z ||
        (Bounds->Center.Z + Bounds->HalfExtent) > Box->Max.Z)
        return 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1181d0(const FOctreeNodeBounds *Bounds, const FBox *Box)
{
    if (BoxContainsNode(Bounds, Box) || BoxContainsNode(Bounds + 1, Box + 1))
        Escape(0);
}
