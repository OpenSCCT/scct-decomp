// polygon_corners.cpp -- a new corner in a polygon of the editor
#include "../core/containers.h"
#include "polygon.h"

// VIEW: part of TArray, to be joined with containers.h. It makes room in an array. Retail keeps it as a call here.
// FAKEMATCH: TArray::Insert, which the compiler did not put in line by itself
template<class T> class TRoomArray : public TArray<T> {
public:
    __declspec(noinline) void MakeRoom(INT Index, INT Count, INT ElementSize);          // 0x48fe0
};

template<class T> void TRoomArray<T>::MakeRoom(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = TArrayStorage<T>::Add(Count, ElementSize);
    appMemmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
               (OldNum - Index) * ElementSize);
}

// FPoly::InsertVertex: puts a corner before the one at an index. The name is from Versus.
void FPoly::InsertVertex(INT Index, FVector InVertex)
{
    TRoomArray<FVector> Corners;
    for (INT i = 0; i < NumVertices; i++)
        new(Corners) FVector(Vertex[i]);
    Corners.MakeRoom(Index, 1, sizeof(FVector));
    Corners(Index) = InVertex;
    for (i = 0; i < Corners.ArrayNum; i++)
        Vertex[i] = Corners(i);
    NumVertices++;
}
