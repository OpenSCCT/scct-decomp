// versus_geometric_axis_profile_create.cpp -- lists where the element count changes along an axis
//
// A working node asks for a profile per axis before it splits. Every element that reaches into the
// node gives one or two edges. The sorted edges give the element count between them. Names are
// invented.
#include "versus_geometric_build_node.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));

// Where an element begins or ends along the axis.
struct FElementEdge {
    FLOAT Position;
    INT Kind; // 1 begins, 2 ends, 3 both at once

    FElementEdge(FLOAT InPosition, INT InKind) : Position(InPosition), Kind(InKind) {}
};

// FAKEMATCH: the original is FArray::Add (0x44e0), for the calls retail left out of line.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};

inline INT AddEdge(TArray<FElementEdge> &Edges)
{
    return ((FArrayCall &)Edges).AddCall(1, sizeof(FElementEdge));
}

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
                Edges(AddEdge(Edges)) = FElementEdge((&First.X)[Axis], 3);
            else {
                Edges(AddEdge(Edges)) = FElementEdge((&First.X)[Axis], 1);
                Edges(AddEdge(Edges)) = FElementEdge((&Second.X)[Axis], 2);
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

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_AxisProfileCreate(FGeometricBuildNode **Nodes)
{
    FAxisProfile First(Nodes[0], 0);
    Escape(&First);
    FAxisProfile Second(Nodes[1], 1);
    Escape(&Second);
    Escape(&GMalloc);
}
