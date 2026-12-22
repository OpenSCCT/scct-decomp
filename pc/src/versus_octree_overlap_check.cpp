// versus_octree_overlap_check.cpp -- the actors of the collision octree whose boxes meet a box
#include "versus_level_collision_layout.h"

UBOOL BoxesOverlap(const FBox &A, const FBox &B);  // 0x118110
INT GetOverlappingChildren(const FOctreeNodeBounds *Bounds, const FBox *Box, INT *Out);

// The cube of a child node (0x118170 is the copy the compiler left out of line)
inline FOctreeNodeBounds::FOctreeNodeBounds(const FOctreeNodeBounds &Parent, INT Index)
{
    HalfExtent = Parent.HalfExtent * 0.5f;
    Center.X = (((Index >> 1) & 2) - 1) * HalfExtent + Parent.Center.X;
    Center.Y = ((Index & 2) - 1) * HalfExtent + Parent.Center.Y;
    Center.Z = ((Index & 1) * 2 - 1) * HalfExtent + Parent.Center.Z;
}

// FOctreeNode::ActorOverlapCheck
void FOctreeNode::ActorOverlapCheck(FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds)
{
    for (INT i = 0; i < Actors.Num(); i++) {
        AActor *Actor = Actors(i);
        if (Actor == Octree->ChkActor || Actor->CollisionTag == Octree->CollisionTag)
            continue;
        Actor->CollisionTag = Octree->CollisionTag;
        if (BoxesOverlap(Actor->OctreeBox, Octree->ChkBox)) {
            FCheckResult *NewResult = new(*Octree->ChkMem) FCheckResult;
            NewResult->Actor = Actor;
            NewResult->GetNext() = Octree->ChkResult;
            Octree->ChkResult = NewResult;
        }
    }

    if (Children) {
        INT Overlapping[8];
        INT Count = GetOverlappingChildren(Bounds, &Octree->ChkBox, Overlapping);
        for (INT i = 0; i < Count; i++) {
            FOctreeNodeBounds ChildBounds(*Bounds, Overlapping[i]);
            Children[Overlapping[i]].ActorOverlapCheck(Octree, &ChildBounds);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1196f0(FOctreeNode *Node, FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds)
{
    Node[0].ActorOverlapCheck(Octree, Bounds);
    Node[1].ActorOverlapCheck(Octree, Bounds + 1);
    Escape(Octree);
}
