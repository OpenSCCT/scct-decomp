// versus_geometric_tree_draw.cpp -- drawing the splits of the tree over a level's elements
//
// A split draws the face it cuts its box at, then hands each child its own half of the box.

#include "versus_geometric_tree.h"
#include "versus_geometric_canvas.h"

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
