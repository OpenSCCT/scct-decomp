// versus_geometric_tree_nodes.cpp -- searching, sorting, loading and saving the tree's nodes

#include "versus_geometric_tree.h"

// Reads or writes a node by pointer, creating it when the archive loads.
FArchive &operator<<(FArchive &Ar, FGeometricNode *&Node)
{
    INT Kind;

    if (Ar.ArIsLoading) {
        Ar << Kind;
        switch (Kind) {
        case 1:
            return Ar;
        case 2:
            Node = new FGeometricSplitX;
            break;
        case 4:
            Node = new FGeometricSplitY;
            break;
        case 8:
            Node = new FGeometricSplitZ;
            break;
        case 16:
            Node = new FGeometricLeaf;
            break;
        default:
            return Ar;
        }
    } else if (Node) {
        Kind = Node->GetKind();
        Ar << Kind;
    } else {
        Kind = 1;
        Ar << Kind;
        return Ar;
    }
    Node->Serialize(Ar);
    return Ar;
}

// FGeometricSplitX::Find
void FGeometricSplitX::Find(FGeometricResults *Results, const FVector &Min, const FVector &Max)
{
    if (Below && Min.X < Split)
        Below->Find(Results, Min, Max);
    if (Above && Max.X >= Split)
        Above->Find(Results, Min, Max);
}

// FGeometricSplitY::Find
void FGeometricSplitY::Find(FGeometricResults *Results, const FVector &Min, const FVector &Max)
{
    if (Below && Min.Y < Split)
        Below->Find(Results, Min, Max);
    if (Above && Max.Y >= Split)
        Above->Find(Results, Min, Max);
}

// FGeometricSplitZ::Find
void FGeometricSplitZ::Find(FGeometricResults *Results, const FVector &Min, const FVector &Max)
{
    if (Below && Min.Z < Split)
        Below->Find(Results, Min, Max);
    if (Above && Max.Z >= Split)
        Above->Find(Results, Min, Max);
}

// FGeometricSplit::Serialize
void FGeometricSplit::Serialize(FArchive &Ar)
{
    Ar << Split;
    Ar << Below;
    Ar << Above;
}

// FGeometricSplit::Sort
void FGeometricSplit::Sort()
{
    if (Below)
        Below->Sort();
    if (Above)
        Above->Sort();
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricNodes(FArchive &Ar, FGeometricNode **Nodes)
{
    Ar << Nodes[0];
    Ar << Nodes[1];
}
