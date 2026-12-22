// versus_geometric_leaf.cpp -- sorting and searching the leaves of the tree over a level's elements

#include "versus_geometric_index.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Num,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));

// CompareInts
// Orders integers for qsort.
int __cdecl CompareInts(const void *First, const void *Second)
{
    INT A = *(const INT *)First;
    INT B = *(const INT *)Second;
    return A > B ? 1 : A < B ? -1 : 0;
}

// CompareElements
// Orders elements by address for qsort.
int __cdecl CompareElements(const void *First, const void *Second)
{
    FGeometricElement *A = *(FGeometricElement *const *)First;
    FGeometricElement *B = *(FGeometricElement *const *)Second;
    return A > B ? 1 : A < B ? -1 : 0;
}

// FGeometricLeaf::Find
void FGeometricLeaf::Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max)
{
    Index->AddFound(First, Last);
}

// FGeometricLeaf::Sort
void FGeometricLeaf::Sort()
{
    qsort(First, Last - First, sizeof(FGeometricElement *), CompareElements);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricLeaf(FGeometricNode **Nodes)
{
    Nodes[0] = new FGeometricLeaf;
    Escape(CompareInts);
}
