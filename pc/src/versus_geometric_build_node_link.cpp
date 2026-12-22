// versus_geometric_build_node_link.cpp -- the functions FGeometricBuildNode::Divide is linked with
//
// Link context only: the caller's registers and stack slots depend on these bodies. Names are
// invented.
#include "versus_geometric_build_node.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
    unsigned int Count);

// Where an element begins or ends along the axis.
struct FElementEdge {
    FLOAT Position;
    INT Kind; // 1 begins, 2 ends, 3 both at once

    FElementEdge(FLOAT InPosition, INT InKind) : Position(InPosition), Kind(InKind) {}
};

// CompareElementEdges
// Orders edges by position.
int __cdecl CompareElementEdges(const void *A, const void *B)
{
    if (((const FElementEdge *)A)->Position > ((const FElementEdge *)B)->Position)
        return 1;
    if (((const FElementEdge *)A)->Position < ((const FElementEdge *)B)->Position)
        return -1;
    return 0;
}

// FAxisProfile::FAxisProfile
// FAKEMATCH: the original is the constructor at 0x17ef90. This one is linked with an FArray::Add
// that is inlined for the edges too.
// Walks the edges of the node's elements in order and notes the count between them.
FAxisProfile::FAxisProfile(FGeometricBuildNode *InNode, INT InAxis)
{
    Node = InNode;
    Axis = InAxis;
    TArray<FElementEdge> Edges;
    for (TArrayIterator<FGeometricElement *> Each(*Node->Elements); Each; ++Each) {
        FVector First, Second;
        if ((*Each)->Clip(First, Second, Node->Min, Node->Max)) {
            if ((&First.X)[Axis] == (&Second.X)[Axis])
                Edges.AddItem(FElementEdge((&First.X)[Axis], 3));
            else {
                Edges.AddItem(FElementEdge((&First.X)[Axis], 1));
                Edges.AddItem(FElementEdge((&Second.X)[Axis], 2));
            }
        }
    }
    qsort(Edges.Data, Edges.Num(), sizeof(FElementEdge), CompareElementEdges);
    INT Count = 0;
    for (TArrayIterator<FElementEdge> It(Edges); It; ++It) {
        Points.AddItem(new FSplitPoint(It->Position, Count));
        INT Ended = 0;
        INT Begun = 0;
        INT Both = 0;
        for (;;) {
            if (It->Kind == 1)
                Begun++;
            else if (It->Kind == 2)
                Ended++;
            else if (It->Kind == 3)
                Both++;
            if (It.IsLast() || It->Position != It.GetNext().Position)
                break;
            ++It;
        }
        if (Ended)
            Points.AddItem(new FSplitPoint(It->Position, Count - Ended));
        Count += Begun - Ended;
        if (Both)
            Points.AddItem(new FSplitPoint(It->Position, Count + Both));
        Points.AddItem(new FSplitPoint(It->Position, Count));
    }
}

// FAxisProfile::FindBest
// The best place to split is near the middle and crosses few elements.
UBOOL FAxisProfile::FindBest(FLOAT &Score, FLOAT &Position)
{
    INT MostCount = 0;
    for (TArrayIterator<FSplitPoint *> Each(Points); Each; ++Each)
        if ((*Each)->Count > MostCount)
            MostCount = (*Each)->Count;
    FLOAT Half = ((&Node->Max.X)[Axis] - (&Node->Min.X)[Axis]) * 0.5f;
    FLOAT Best = 0.f;
    FSplitPoint *BestPoint = 0;
    FLOAT MiddleWeight = Node->Builder->MiddleWeight;
    FLOAT CountWeight = Node->Builder->CountWeight;
    FLOAT Margin = Node->Builder->Margin;
    for (TArrayIterator<FSplitPoint *> It(Points); It; ++It) {
        FSplitPoint *Point = *It;
        FLOAT CountScore = (FLOAT)(MostCount - Point->Count) / (FLOAT)MostCount * CountWeight;
        FLOAT Distance = Point->Position - (Half + (&Node->Min.X)[Axis]);
        Distance = Distance >= 0.f ? Distance : -Distance;
        FLOAT Total = (Half - Distance) / Half * MiddleWeight + CountScore;
        if (Best < Total && Margin + (&Node->Min.X)[Axis] < Point->Position
            && (&Node->Max.X)[Axis] - Margin > Point->Position) {
            Best = Total;
            BestPoint = Point;
        }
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
    for (TArrayIterator<FSplitPoint *> It(Points); It; ++It) {
        if ((*It)->Position > (&Node->Min.X)[Axis] + Node->Builder->Margin)
            break;
        if (bRisen && (*It)->Count < MostCount) {
            bThins = 1;
            break;
        }
        if ((*It)->Count > MostCount) {
            bRisen = 1;
            MostCount = (*It)->Count;
        }
    }
    return bThins;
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

// FAxisProfile::~FAxisProfile (0x17f3f0)
// Retail calls it at every site; noinline stands for the callers this link does not have.
__declspec(noinline) FAxisProfile::~FAxisProfile()
{
    Points.DeleteAll();
}

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// Keeps FArray::Remove an ordinary __thiscall function, as retail has it.
void (FArray::*GArrayRemove)(INT, INT, INT) = &FArray::Remove;
