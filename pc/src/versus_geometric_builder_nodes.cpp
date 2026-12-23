// versus_geometric_builder_nodes.cpp -- the finished tree of a level's geometric index
//
// Starting a builder, turning its working nodes into the index's own, and testing whether the
// elements thin out at the high end of an axis.

#include "versus_geometric_builder.h"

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
            List.AddCopy(*(FGeometricListEntry *)&(*Elements)(i));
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

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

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
