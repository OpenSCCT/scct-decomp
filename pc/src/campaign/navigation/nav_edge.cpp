// nav_edge.cpp -- the sides of triangles that a way passes, and small helpers of the navigation mesh
// The names of the types and the functions are invented.
#include "nav_mesh_views.h"

// appMax for two words: the larger one of them. An instance that stands on its own here.
_WORD MaxWord(_WORD A, _WORD B)
{
    return A >= B ? A : B;
}

// FNavTriangle::DistanceTo: how far the centers of two triangles are apart.
FLOAT FNavTriangle::DistanceTo(const FNavTriangle &Other) const
{
    return (Other.Center - Center).Size();
}

// Four numbers and a place: 0x1c bytes. What they stand for is not known.
struct FNavRecord {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    FVector Location;       // 0x10

    FNavRecord(INT In0, INT In4, INT In8, INT InC, FVector InLocation);
    FVector GetLocation() const;
    void SetLocation(FVector InLocation);
};

// FNavRecord::FNavRecord: fills the record.
FNavRecord::FNavRecord(INT In0, INT In4, INT In8, INT InC, FVector InLocation)
    : unk_0(In0), unk_4(In4), unk_8(In8), unk_c(InC), Location(InLocation)
{
}

// FNavRecord::GetLocation: the place of the record.
FVector FNavRecord::GetLocation() const
{
    return Location;
}

// FNavRecord::SetLocation: changes the place of the record.
void FNavRecord::SetLocation(FVector InLocation)
{
    Location = InLocation;
}

// FNavEdge::Set: fills the side.
void FNavEdge::Set(INT InVertexA, INT InVertexB, bool bInBorder, INT InTriangle)
{
    VertexA = InVertexA;
    VertexB = InVertexB;
    bBorder = bInBorder;
    Triangle = InTriangle;
}

// FNavEdge::HasVertex: whether the side starts or ends at a vertex.
UBOOL FNavEdge::HasVertex(INT Vertex) const
{
    return VertexA == Vertex || VertexB == Vertex;
}

// FNavEdge::FNavEdge: a side whose triangle is not known.
FNavEdge::FNavEdge(INT InVertexA, INT InVertexB, bool bInBorder)
{
    VertexA = InVertexA;
    VertexB = InVertexB;
    bBorder = bInBorder;
    Triangle = -1;
}

// FNavEdge::FNavEdge: a side of a triangle.
FNavEdge::FNavEdge(INT InVertexA, INT InVertexB, bool bInBorder, INT InTriangle)
{
    VertexA = InVertexA;
    VertexB = InVertexB;
    bBorder = bInBorder;
    Triangle = InTriangle;
}

// FNavEdge::FNavEdge: a copy of another side.
FNavEdge::FNavEdge(const FNavEdge &Other)
{
    Set(Other.VertexA, Other.VertexB, Other.bBorder, Other.Triangle);
}
