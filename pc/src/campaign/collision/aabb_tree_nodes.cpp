// aabb_tree_nodes.cpp -- AABT: what its boxes do with their objects, and how it stores the objects of its leaves
#include "world_tree_views.h"
#include "../core/array_archive.h"
#include "../core/compiled_out_check.h"
#include "../core/sort.h"
#include "../level/primitive.h"

extern AABT *GSerializedTree;           // 0x1120b74c, the tree whose leaves an archive stores; name invented

FArchive &operator<<(FArchive &Ar, AABTObject *&Object);        // 0x1dfff0

// CompareObjectPointers: orders the objects of a leaf by their addresses. The name is invented.
INT CompareObjectPointers(const void *A, const void *B)
{
    DWORD First = *(const DWORD *)A;
    DWORD Second = *(const DWORD *)B;
    return First > Second ? 1 : First < Second ? -1 : 0;
}

// CompareObjectEdges: orders the ends of objects by their places along the axis. The name is invented.
INT CompareObjectEdges(const void *A, const void *B)
{
    const FLOAT *First = (const FLOAT *)A;
    const FLOAT *Second = (const FLOAT *)B;
    return *First > *Second ? 1 : *First < *Second ? -1 : 0;
}

// An object with its number in the list of the tree. The name is invented.
struct FNumberedObject {
    void *Table;
    DWORD Number;               // 0x4
};

// CompareObjects: orders found objects by their numbers in the list of the tree. The name is invented.
INT CompareObjects(const void *A, const void *B)
{
    const FNumberedObject *First = *(FNumberedObject *const *)A;
    const FNumberedObject *Second = *(FNumberedObject *const *)B;
    return First->Number > Second->Number ? 1 : First->Number < Second->Number ? -1 : 0;
}

// AABTParentNode::GetMemorySize: the bytes of the boxes below this one and its own share
INT AABTParentNode::GetMemorySize()
{
    INT Size = 12;
    if (Children[0])
        Size = Children[0]->GetMemorySize() + 12;
    if (Children[1])
        Size += Children[1]->GetMemorySize();
    return Size;
}

// AABTParentNode::SortObjects: sorts the objects of all leaves below
void AABTParentNode::SortObjects()
{
    if (Children[0])
        Children[0]->SortObjects();
    if (Children[1])
        Children[1]->SortObjects();
}

// AABTLeafNode::SortObjects: sorts the objects of the leaf by their addresses
void AABTLeafNode::SortObjects()
{
    appQsort(&Objects(0), Objects.Num(), sizeof(AABTObjectRef), CompareObjectPointers);
}

// operator<<: stores which object of the tree a leaf names.
FArchive &operator<<(FArchive &Ar, AABTObjectRef &Ref)
{
    if (Ar.IsLoading()) {
        Ref.Object = GSerializedTree->LoadObject(Ar);
    } else {
        GSerializedTree->SaveObject(Ar, Ref.Object);
    }
    return Ar;
}

// operator<<: stores a tree with its objects.
FArchive &operator<<(FArchive &Ar, AABT &Tree)
{
    GSerializedTree = &Tree;
    if (Ar.IsLoading()) {
        Tree.Empty();
    }
    Ar << Tree.BoundsMin << Tree.BoundsMax;
    Ar << Tree.Objects;
    Ar << Tree.Root;
    if (Ar.IsLoading()) {
        if (Tree.Root) {
            Tree.Root->SortObjects();
        }
        Tree.VirtualSlot0();
    }
    GSerializedTree = 0;
    return Ar;
}

// CollisionActor::Serialize: stores the actor as an object reference.
void CollisionActor::Serialize(FArchive &Ar)
{
    Ar << *(UObject **)&Actor;
}

// AABTLeafNode::Serialize: stores the objects of the leaf
void AABTLeafNode::Serialize(FArchive &Ar)
{
    Ar << Objects;
}

// VIEW: part of AABT, to be joined with world_tree_views.h
class AABTObjectStore : public AABT {
public:
    void StoreObject(FArchive &Ar, AABTObject *Object);
};

// AABTObjectStore::StoreObject: stores the place of an object in the list, or -1. The name is invented.
void AABTObjectStore::StoreObject(FArchive &Ar, AABTObject *Object)
{
    AABTObject *Item = Object;
    INT Index;
    if (!Objects.FindItem(Item, Index))
        Index = -1;
    Ar << Index;
}
