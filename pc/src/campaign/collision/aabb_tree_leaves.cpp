// aabb_tree_leaves.cpp -- AABTLeafNode: gives the tree the objects of a leaf that a box or a line touches
#include "world_tree_views.h"

// VIEW: part of AABT, to be joined with world_tree_views.h
class AABTFoundObjects : public AABT {
public:
    void AddFound(AABTObjectRef *First, AABTObjectRef *Last);   // 0x1deaa0
};

// The two ends of an array. The names are invented.
template<class T> inline T *GetStart(TSArray<T> &Array) { return (T *)Array.Data; }
template<class T> inline T *GetEnd(TSArray<T> &Array) { return (T *)Array.Data + Array.ArrayNum; }

// AABTLeafNode::CollectBox: gives the tree all objects of the leaf. The name is invented.
void AABTLeafNode::CollectBox(AABT *Tree, const FVector &Min, const FVector &Max)
{
    ((AABTFoundObjects *)Tree)->AddFound(GetStart(Objects), GetEnd(Objects));
}

// AABTLeafNode::CollectLine: gives the tree all objects of the leaf. The name is invented.
void AABTLeafNode::CollectLine(AABT *Tree, const FVector &Start, const FVector &End)
{
    ((AABTFoundObjects *)Tree)->AddFound(GetStart(Objects), GetEnd(Objects));
}
