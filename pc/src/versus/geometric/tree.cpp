// tree.cpp -- the nodes of the search tree over a level's elements
#include "tree.h"
#include "geometric_canvas.h"

// FGeometricSplitX::Find
void FGeometricSplitX::Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max)
{
    if (Below && Min.X < Split)
        Below->Find(Index, Min, Max);
    if (Above && Max.X >= Split)
        Above->Find(Index, Min, Max);
}

// FGeometricSplitX::Draw
void FGeometricSplitX::Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas)
{
    FVector A(Split, Min.Y, Min.Z);
    FVector B(Split, Max.Y, Min.Z);
    FVector C(Split, Max.Y, Max.Z);
    FVector D(Split, Min.Y, Max.Z);
    Canvas->DrawQuad(0, A, B, C, D, FGeometricColor(0.7f, 0.7f, 1.f, 0.5f));
    FVector HalfMin, HalfMax;
    HalfMin.X = Min.X;
    HalfMin.Y = Min.Y;
    HalfMin.Z = Min.Z;
    HalfMax.X = Max.X;
    HalfMax.Y = Max.Y;
    HalfMax.Z = Max.Z;
    if (Below) {
        HalfMax.X = Split;
        Below->Draw(HalfMin, HalfMax, Canvas);
    }
    if (Above) {
        HalfMax.X = Max.X;
        HalfMin.X = Split;
        Above->Draw(HalfMin, HalfMax, Canvas);
    }
}

// FGeometricSplitY::Find
void FGeometricSplitY::Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max)
{
    if (Below && Min.Y < Split)
        Below->Find(Index, Min, Max);
    if (Above && Max.Y >= Split)
        Above->Find(Index, Min, Max);
}

// FGeometricSplitY::Draw
void FGeometricSplitY::Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas)
{
    FVector A(Min.X, Split, Min.Z);
    FVector B(Min.X, Split, Max.Z);
    FVector C(Max.X, Split, Max.Z);
    FVector D(Max.X, Split, Min.Z);
    Canvas->DrawQuad(0, A, B, C, D, FGeometricColor(0.5f, 0.5f, 1.f, 0.5f));
    FVector HalfMin, HalfMax;
    HalfMin.X = Min.X;
    HalfMin.Y = Min.Y;
    HalfMin.Z = Min.Z;
    HalfMax.X = Max.X;
    HalfMax.Y = Max.Y;
    HalfMax.Z = Max.Z;
    if (Below) {
        HalfMax.Y = Split;
        Below->Draw(HalfMin, HalfMax, Canvas);
    }
    if (Above) {
        HalfMax.Y = Max.Y;
        HalfMin.Y = Split;
        Above->Draw(HalfMin, HalfMax, Canvas);
    }
}

// FGeometricSplitZ::Find
void FGeometricSplitZ::Find(FGeometricIndex *Index, const FVector &Min, const FVector &Max)
{
    if (Below && Min.Z < Split)
        Below->Find(Index, Min, Max);
    if (Above && Max.Z >= Split)
        Above->Find(Index, Min, Max);
}

// FGeometricSplitZ::Draw
void FGeometricSplitZ::Draw(const FVector &Min, const FVector &Max, FGeometricCanvas *Canvas)
{
    FVector A(Min.X, Min.Y, Split);
    FVector B(Max.X, Min.Y, Split);
    FVector C(Max.X, Max.Y, Split);
    FVector D(Min.X, Max.Y, Split);
    Canvas->DrawQuad(0, A, B, C, D, FGeometricColor(0.25f, 0.25f, 1.f, 0.5f));
    FVector HalfMin, HalfMax;
    HalfMin.X = Min.X;
    HalfMin.Y = Min.Y;
    HalfMin.Z = Min.Z;
    HalfMax.X = Max.X;
    HalfMax.Y = Max.Y;
    HalfMax.Z = Max.Z;
    if (Below) {
        HalfMax.Z = Split;
        Below->Draw(HalfMin, HalfMax, Canvas);
    }
    if (Above) {
        HalfMax.Z = Max.Z;
        HalfMin.Z = Split;
        Above->Draw(HalfMin, HalfMax, Canvas);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_GeometricTreeDraw(FGeometricNode **Nodes)
{
    Nodes[0] = new FGeometricSplitX;
    Nodes[1] = new FGeometricSplitY;
    Nodes[2] = new FGeometricSplitZ;
}

// FGeometricSplit::Serialize
void FGeometricSplit::Serialize(FArchive &Ar)
{
    Ar << Split;
    Ar << Below;
    Ar << Above;
}

// operator<<: reads or writes a node by pointer, creating it when the archive loads.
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

// FGeometricSplit::~FGeometricSplit
FGeometricSplit::~FGeometricSplit()
{
    delete Below;
    delete Above;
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
