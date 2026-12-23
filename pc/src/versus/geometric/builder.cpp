// builder.cpp -- sorting and searching the leaves of the tree over a level's elements
#include "index.h"
#include "builder.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Num,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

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

void Driver_DestroyBuilder(FGeometricIndex *Indices, FGeometricBuildNode **Nodes)
{
    FGeometricBuilder First(&Indices[0]);
    FGeometricBuilder Second(&Indices[1]);
    Escape(&First);
    Escape(&Second);
    delete Nodes[0];
    delete Nodes[1];
    Nodes[2]->FGeometricBuildNode::~FGeometricBuildNode();
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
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

void Driver_GeometricLeaf(FGeometricNode **Nodes)
{
    Nodes[0] = new FGeometricLeaf;
    Escape(CompareInts);
}

// FAxisProfile::~FAxisProfile
FAxisProfile::~FAxisProfile()
{
    Points.DeleteAll();
}

void Driver_DestroyProfiles(FAxisProfile **Profiles, FGeometricBuildNode **Nodes)
{
    delete Profiles[0];
    delete Profiles[1];
    Profiles[2]->FAxisProfile::~FAxisProfile();
    Profiles[3]->FAxisProfile::~FAxisProfile();
    delete Nodes[0]->Elements;
    delete Nodes[1]->Elements;
    Nodes[2]->Elements->~TArray<FGeometricElement *>();
    Escape(&GMalloc);
}
