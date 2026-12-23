// builder.cpp -- builds the finished search tree over a level's geometric elements
//
// The comparisons its sorts use, the leaves of the tree, and turning the builder's working nodes
// into the index's own.
#include "builder.h"
#include "edge.h"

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

// CompareElementEdges
// Orders edges by position for qsort.
int __cdecl CompareElementEdges(const void *A, const void *B)
{
    if (((const FElementEdge *)A)->Position > ((const FElementEdge *)B)->Position)
        return 1;
    if (((const FElementEdge *)A)->Position < ((const FElementEdge *)B)->Position)
        return -1;
    return 0;
}

// FGeometricBuilder::FGeometricBuilder
FGeometricBuilder::FGeometricBuilder(FGeometricIndex *InIndex)
    : Index(InIndex), Root(0)
{
    Min = GMath_Zero;
    Max = GMath_Zero;
    SkipAxis[0] = 0;
    SkipAxis[1] = 0;
    SkipAxis[2] = 0;
    SizeWeight = 0;
    MiddleWeight = 0;
    CountWeight = 0;
    MinSize = 0;
    Margin = 0;
    Depth = 0;
    MaxLeafElements = 0;
    TotalBytes = 0;
    ResetCounts();
    Mean = 0;
    Deviation = 0;
}

// FGeometricBuildNode::CreateNode
// Makes the index's node for this one and everything below it.
FGeometricNode *FGeometricBuildNode::CreateNode(TArray<FGeometricListEntry> &List)
{
    INT i;

    if (Elements) {
        FGeometricLeaf *Leaf = new FGeometricLeaf;
        Leaf->First = &List(List.Num()).Element;
        for (i = 0; i < Elements->Num(); i++)
            List.AddItem(*(FGeometricListEntry *)&(*Elements)(i));
        Leaf->Last = &List(List.Num()).Element;
        return Leaf;
    }
    FGeometricSplit *Node = 0;
    switch (Axis) {
    case 0:
        Node = new FGeometricSplitX;
        break;
    case 1:
        Node = new FGeometricSplitY;
        break;
    case 2:
        Node = new FGeometricSplitZ;
        break;
    }
    Node->Split = Split;
    for (i = 0; i < 2; i++) {
        if (Children[i])
            (&Node->Below)[i] = Children[i]->CreateNode(List);
        else
            (&Node->Below)[i] = 0;
    }
    return Node;
}

// FAxisProfile::ThinsAtMax
// Whether the count drops again within the margin of the high end.
UBOOL FAxisProfile::ThinsAtMax()
{
    UBOOL bThins = 0;
    UBOOL bRisen = 0;
    INT MostCount = 0;
    for (INT i = Points.Num() - 1; i >= 0; i--) {
        FSplitPoint *Point = Points(i);
        if (Point->Position < (&Node->Max.X)[Axis] - Node->Builder->Margin)
            break;
        if (bRisen && Point->Count < MostCount) {
            bThins = 1;
            break;
        }
        if (Point->Count > MostCount) {
            bRisen = 1;
            MostCount = Point->Count;
        }
    }
    return bThins;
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

// FAxisProfile::~FAxisProfile
FAxisProfile::~FAxisProfile()
{
    Points.DeleteAll();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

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

void Driver_GeometricLeaf(FGeometricNode **Nodes)
{
    Nodes[0] = new FGeometricLeaf;
    Escape(CompareInts);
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

void Driver_GeometricBuilderNodes(FGeometricBuilder *Builders, FGeometricIndex *Index)
{
    Escape(new FGeometricBuilder(Index));
    Escape(new FGeometricBuilder(Index));
    Escape(Builders[0].Root->CreateNode(Index->List));
    Escape(Builders[1].Root->CreateNode(Index->List));
    FAxisProfile Profile(Builders[0].Root, 0);
    if (Profile.ThinsAtMax())
        Escape(&Profile);
    FAxisProfile Other(Builders[1].Root, 1);
    if (Other.ThinsAtMax())
        Escape(&Other);
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
}
