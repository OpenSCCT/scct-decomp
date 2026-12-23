// versus_geometric_node.h -- a node of the search tree over a level's geometric elements (Versus)
#ifndef VERSUS_GEOMETRIC_NODE_H
#define VERSUS_GEOMETRIC_NODE_H

// The includer brings FVector. The names are invented; the slots come from the tables at 0x2ff8cc.

#include "unreal_types.h"

class FArchive;
class FGeometricCanvas;
class FGeometricIndex;

class FGeometricNode {
public:
    virtual ~FGeometricNode() {}
    virtual void Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max) = 0;
    // Takes the node's box.
    virtual void Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas) = 0;
    virtual INT GetKind() = 0;
    virtual void Sort() {}
    virtual void Serialize(FArchive &Ar) {}
};

#endif
