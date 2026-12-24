// collision_octree.cpp -- making the collision octree, and finding the actors whose boxes meet a box

#include "level_collision_layout.h"
#include "../core/memory_allocator.h"

UBOOL BoxesOverlap(const FBox &A, const FBox &B);
INT GetOverlappingChildren(const FOctreeNodeBounds *Bounds, const FBox *Box, INT *Out);

// The cube of a child node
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

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FCollisionOctree::FCollisionOctree
__declspec(noinline) FCollisionOctree::FCollisionOctree()
{
    // an empty box: no real one is a unit wider at its lower corner
    ChkBox.Min.X = 1.f;
    ChkBox.Max.X = 0.f;
    CollisionTag = 0x1fffffff;
    RootNode = new(L"FCollisionOctree RootNode") FOctreeNode;
}

inline void *operator new(unsigned int, void *Where) { return Where; }

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FOctreeNode_ActorOverlapCheck(FOctreeNode *Node, FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds)
{
    Node[0].ActorOverlapCheck(Octree, Bounds);
    Node[1].ActorOverlapCheck(Octree, Bounds + 1);
    Escape(Octree);
}

void Driver_119860(void **Where)
{
    Escape(&GMalloc);
    Escape(new(Where[0]) FCollisionOctree);
    Escape(new(Where[1]) FCollisionOctree);
}

// The link reads the functions below as context. Other sources record them.

// as in collision/octree_node.cpp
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
