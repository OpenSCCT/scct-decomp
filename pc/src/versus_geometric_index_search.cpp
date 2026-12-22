// versus_geometric_index_search.cpp -- finding and drawing the elements of a level's index
//
// A search clips its box to the index's, lets the tree gather the leaves it touches, and hands
// over the elements the current kind mask lets through.

#include "versus_geometric_index.h"

template<class T> T Min(const T A, const T B);
template<class T> T Max(const T A, const T B);

// GetBoxOverlap
// The box two boxes share. Fails when they do not overlap.
UBOOL GetBoxOverlap(FVector &OutMin, FVector &OutMax, const FVector &MinA, const FVector &MaxA,
    const FVector &MinB, const FVector &MaxB)
{
    if (MinB.X >= MaxA.X || MaxB.X <= MinA.X || MinB.Y >= MaxA.Y || MaxB.Y <= MinA.Y
        || MinB.Z >= MaxA.Z || MaxB.Z <= MinA.Z)
        return 0;
    OutMax.X = Min(MaxB.X, MaxA.X);
    OutMax.Y = Min(MaxB.Y, MaxA.Y);
    OutMax.Z = Min(MaxB.Z, MaxA.Z);
    OutMin.X = Max(MinB.X, MinA.X);
    OutMin.Y = Max(MinB.Y, MinA.Y);
    OutMin.Z = Max(MinB.Z, MinA.Z);
    return 1;
}

// FGeometricIndex::Collect
// Adds the elements whose leaves a box touches.
void FGeometricIndex::Collect(const FVector &BoxMin, const FVector &BoxMax,
    TArray<FGeometricElement *> &Out)
{
    FGeometricNode *Node = Root;
    if (!Node)
        return;
    FVector OverlapMin, OverlapMax;
    Found.Last = Found.First;
    if (GetBoxOverlap(OverlapMin, OverlapMax, Min, Max, BoxMin, BoxMax))
        Node->Find((FGeometricResults *)this, OverlapMin, OverlapMax);
    for (FGeometricElement **Each = Found.First; Each != Found.Last; Each++) {
        FGeometricElement *Element = *Each;
        if (!Element->unk_10 || (*KindMask & Element->unk_10))
            Out.AddCopy(Element);
    }
}

// A colour with its opacity.
struct FGeometricColor {
    FLOAT R, G, B, A;

    FGeometricColor(FLOAT InR, FLOAT InG, FLOAT InB, FLOAT InA) : R(InR), G(InG), B(InB), A(InA) {}
};

// What the index draws itself with. Slot 1 is not used here.
class FGeometricCanvas {
public:
    virtual void DrawLine(INT unk_0, const FVector &Start, const FVector &End,
        const FGeometricColor &Color) = 0;
    virtual void VirtualSlot1() = 0;
    virtual void DrawQuad(INT unk_0, const FVector &A, const FVector &B, const FVector &C,
        const FVector &D, const FGeometricColor &Color) = 0;
};

// FGeometricIndex::Draw
// Draws the box with the tree's splits, or every element, or both.
void FGeometricIndex::Draw(FGeometricCanvas *Canvas, UBOOL bTree, UBOOL bElements)
{
    if (Root && bTree) {
        FVector Low0(Min.X, Min.Y, Min.Z);
        FVector Low1(Max.X, Min.Y, Min.Z);
        FVector Low2(Max.X, Max.Y, Min.Z);
        FVector Low3(Min.X, Max.Y, Min.Z);
        FVector High0(Min.X, Min.Y, Max.Z);
        FVector High1(Max.X, Min.Y, Max.Z);
        FVector High2(Max.X, Max.Y, Max.Z);
        FVector High3(Min.X, Max.Y, Max.Z);
        FGeometricColor Color(1.f, 1.f, 1.f, 0.5f);
        Canvas->DrawQuad(0, Low0, Low1, Low2, Low3, Color);
        Canvas->DrawQuad(0, High0, High1, High2, High3, Color);
        Canvas->DrawLine(0, Low0, High0, Color);
        Canvas->DrawLine(0, Low1, High1, Color);
        Canvas->DrawLine(0, Low2, High2, Color);
        Canvas->DrawLine(0, Low3, High3, Color);
        Root->Draw(Min, Max, Canvas);
    }
    if (bElements)
        for (INT i = 0; i < Elements.Num(); i++)
            Elements(i)->Draw(Canvas);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricIndexSearch(FGeometricIndex *Indices, const FVector *Boxes,
    TArray<FGeometricElement *> &Out, FGeometricCanvas *Canvas, UBOOL *Flags)
{
    Indices[0].Collect(Boxes[0], Boxes[1], Out);
    Indices[1].Collect(Boxes[2], Boxes[3], Out);
    Indices[0].Draw(Canvas, Flags[0], Flags[1]);
    Indices[1].Draw(Canvas, Flags[2], Flags[3]);
    Escape(&GMalloc);
}
