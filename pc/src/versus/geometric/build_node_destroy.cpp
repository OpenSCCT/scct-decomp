// build_node_destroy.cpp -- frees a node of the tree builder's working tree
//
// The class names and the member names are invented. The offsets come from the retail code at
// 0x17e750-0x17ed80. geometric/build_node.h declares the same classes for the functions in
// which every delete is inlined.
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

void __cdecl operator delete(void *Data);

class FGeometricBuilder;
class FGeometricElement;

// A node of the working tree: a box, the elements in it and the two halves it was split into.
class FGeometricBuildNode {
public:
    FGeometricBuilder *Builder;
    FVector Min;
    FVector Max;
    TArray<FGeometricElement *> *Elements;
    FGeometricBuildNode *Children[2];
    FLOAT Split;
    INT Axis;

    ~FGeometricBuildNode();
};

// FAKEMATCH: the original is the one global operator delete, inlined for the array and called
// for the children.
inline void DeleteList(TArray<FGeometricElement *> *List)
{
    if (List) {
        List->~TArray<FGeometricElement *>();
        GMalloc->Free(List);
    }
}

// FGeometricBuildNode::~FGeometricBuildNode
// Frees both halves and the element list.
FGeometricBuildNode::~FGeometricBuildNode()
{
    delete Children[0];
    delete Children[1];
    DeleteList(Elements);
}
