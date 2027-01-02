// vertex_order.cpp -- puts the vertices of an index list into the order of their first use
//
// Part of the code that turns triangles into strips. Nothing in the binary names it, so all names except those of the
// compiler's library are invented.
#include <algorithm>

typedef int            INT;
typedef unsigned int   DWORD;
typedef unsigned short _WORD;

// Where a vertex is used first
struct FVertexUse {
    INT First;
    INT Vertex;

    INT operator<(const FVertexUse &Other) const;
};

// FVertexUse::operator<: whether this vertex comes first
INT FVertexUse::operator<(const FVertexUse &Other) const
{
    return First < Other.First;
}

// OrderVertices: renumbers the vertices of a list of indices in the order of their first use. OldVertices gets, for
// every new number, the old one.
void OrderVertices(DWORD NumIndices, _WORD *Indices, DWORD NumVertices, _WORD **OldVertices)
{
    FVertexUse *Uses = new FVertexUse[NumVertices];
    DWORD i;
    for (i = 0; i < NumVertices; i++) {
        Uses[i].Vertex = i;
        Uses[i].First = -1;
    }
    for (i = 0; i < NumIndices; i++) {
        INT Vertex = Indices[i];
        if (Uses[Vertex].First == -1)
            Uses[Vertex].First = i;
    }
    std::sort(Uses, Uses + NumVertices);
    *OldVertices = new _WORD[NumVertices];
    for (i = 0; i < NumVertices; i++)
        (*OldVertices)[i] = Uses[i].Vertex;
    _WORD *NewVertices = new _WORD[NumVertices];
    for (i = 0; i < NumVertices; i++)
        NewVertices[Uses[i].Vertex] = i;
    for (i = 0; i < NumIndices; i++)
        Indices[i] = NewVertices[Indices[i]];
    delete[] Uses;
    delete[] NewVertices;
}
