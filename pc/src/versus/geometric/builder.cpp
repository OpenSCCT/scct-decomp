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

// A profile lists the places along one axis at which the number of elements changes. Names are
// invented.

// The highest count of any place in the list.
inline INT MostElements(TPointerArray<FSplitPoint> &Points)
{
    INT MostCount = 0;
    INT i = 0;
    if (Points.Num() > 0) {
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            if (Items[i]->Count > MostCount)
                MostCount = Items[i]->Count;
            i++;
        } while (i < Points.Num());
    }
    return MostCount;
}

// FAxisProfile::FindBest
// The best place to split is near the middle and crosses few elements.
UBOOL FAxisProfile::FindBest(FLOAT &Score, FLOAT &Position)
{
    INT MostCount = MostElements(Points);
    INT i;
    FLOAT Half = ((&Node->Max.X)[Axis] - (&Node->Min.X)[Axis]) * 0.5f;
    FLOAT Best = 0.f;
    FSplitPoint *BestPoint = 0;
    FLOAT MiddleWeight = Node->Builder->MiddleWeight;
    FLOAT CountWeight = Node->Builder->CountWeight;
    FLOAT Margin = Node->Builder->Margin;
    i = 0;
    if (Points.Num() > 0) {
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            FSplitPoint *Point = Items[i];
            FLOAT CountScore = (FLOAT)(MostCount - Point->Count) / (FLOAT)MostCount * CountWeight;
            FLOAT Distance = Point->Position - (Half + (&Node->Min.X)[Axis]);
            Distance = Distance >= 0.f ? Distance : -Distance;
            FLOAT Total = (Half - Distance) / Half * MiddleWeight + CountScore;
            if (Best < Total && Margin + (&Node->Min.X)[Axis] < Point->Position
                && (&Node->Max.X)[Axis] - Margin > Point->Position) {
                Best = Total;
                BestPoint = Point;
            }
            i++;
        } while (i < Points.Num());
    }
    if (BestPoint) {
        Score = Best;
        Position = BestPoint->Position;
        return 1;
    }
    return 0;
}

// FAxisProfile::ThinsAtMin
// Whether the count drops again within the margin of the low end.
UBOOL FAxisProfile::ThinsAtMin()
{
    UBOOL bThins = 0;
    UBOOL bRisen = 0;
    INT MostCount = 0;
    INT i = 0;
    if (Points.Num() > 0) {
        FLOAT Limit = (&Node->Min.X)[Axis] + Node->Builder->Margin;
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            FSplitPoint *Point = Items[i];
            if (Point->Position > Limit)
                break;
            if (bRisen && Point->Count < MostCount) {
                bThins = 1;
                break;
            }
            if (Point->Count > MostCount) {
                bRisen = 1;
                MostCount = Point->Count;
            }
            i++;
        } while (i < Points.Num());
    }
    return bThins;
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

void Driver_GeometricAxisProfile(FGeometricBuilder *Builders, FLOAT *Results)
{
    FAxisProfile Profile(Builders[0].Root, 0);
    if (Profile.FindBest(Results[0], Results[1]) && Profile.ThinsAtMin())
        Escape(&Profile);
    FAxisProfile Other(Builders[1].Root, 1);
    if (Other.FindBest(Results[2], Results[3]) && Other.ThinsAtMin())
        Escape(&Other);
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
}
